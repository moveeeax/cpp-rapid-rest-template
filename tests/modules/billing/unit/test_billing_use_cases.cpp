/**
 * @file test_billing_use_cases.cpp
 * @brief The billing use cases against an in-memory store: no database, no
 *        network. The wallet's own idempotency and caps live in SQL and are
 *        covered by tests/integration/test_wallet.cpp; here the fake only
 *        repeats them far enough to check what the use cases do with them.
 */

#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <nlohmann/json.hpp>

#include "modules/billing/app/Checkout.hpp"
#include "modules/billing/app/Notices.hpp"
#include "modules/billing/app/PayPalWebhook.hpp"
#include "modules/billing/app/WalletAdjustments.hpp"
#include "platform/db/RepoErrors.hpp"

namespace {

using Billing::WebhookOutcome;
using json = nlohmann::json;

const std::string kPackageId = "11111111-1111-1111-1111-111111111111";

class FakeBillingStore : public Billing::BillingStore {
public:
    std::optional<Domain::BillingSettings> row = Domain::BillingSettings{};
    std::map<std::string, Domain::Package> packages;
    std::map<std::string, Domain::Payment> payments;  // by order id; id == "pay-" + order id
    std::map<std::string, std::int64_t> balances;
    std::vector<Domain::WalletEntry> entries;
    std::set<std::string> refunds;
    int credit_calls = 0;
    int refund_calls = 0;
    std::vector<std::string> adjusted_by;

    Domain::Payment& add_payment(const std::string& order_id, const std::string& user_id) {
        Domain::Payment p;
        p.id = "pay-" + order_id;
        p.user_id = user_id;
        p.provider_order_id = order_id;
        p.amount_cents = 1000;
        p.currency = "USD";
        p.credits_expected = 1000;
        p.status = Domain::PaymentStatus::kCreated;
        return payments[order_id] = p;
    }

    Domain::BillingSettings settings() override {
        if (!row)
            throw std::runtime_error("no settings row");
        return *row;
    }
    std::optional<Domain::Package> find_package(const std::string& id) override {
        const auto it = packages.find(id);
        return it == packages.end() ? std::nullopt : std::optional<Domain::Package>(it->second);
    }
    void create_payment(const Billing::NewPayment& n) override {
        auto& p = add_payment(n.provider_order_id, n.user_id);
        p.amount_cents = n.amount_cents;
        p.currency = n.currency;
        p.credits_expected = n.credits_expected;
        p.rate_snapshot = n.rate_snapshot;
        p.package_id = n.package_id;
    }
    std::optional<Domain::Payment> find_payment(const std::string& id) override {
        for (const auto& [order, p] : payments)
            if (p.id == id)
                return p;
        return std::nullopt;
    }
    std::optional<Domain::Payment> find_payment_by_order(const std::string& order_id) override {
        const auto it = payments.find(order_id);
        return it == payments.end() ? std::nullopt : std::optional<Domain::Payment>(it->second);
    }
    std::optional<Domain::Payment> find_owned_payment(const std::string& id, const std::string& user_id) override {
        auto p = find_payment(id);
        if (p && p->user_id != user_id)
            return std::nullopt;
        return p;
    }
    std::int64_t balance_of(const std::string& user_id, bool) override { return balances[user_id]; }
    std::vector<Domain::WalletEntry> latest_entries(const std::string& user_id, int) override {
        std::vector<Domain::WalletEntry> out;
        for (const auto& e : entries)
            if (e.user_id == user_id)
                out.push_back(e);
        return out;
    }
    Billing::CreditResult credit_capture(const std::string& order_id,
                                         const std::string& capture_id,
                                         std::int64_t amount_cents,
                                         const std::string& currency) override {
        ++credit_calls;
        const auto it = payments.find(order_id);
        if (it == payments.end())
            throw Repositories::NotFoundError("payment");
        auto& p = it->second;
        if (p.provider_capture_id)
            return {false, balances[p.user_id], p.id};
        p.provider_capture_id = capture_id;
        if (amount_cents != p.amount_cents || currency != p.currency) {
            p.status = Domain::PaymentStatus::kFailed;
            p.failure_reason = "amount mismatch";
            return {false, balances[p.user_id], p.id};
        }
        p.status = Domain::PaymentStatus::kCaptured;
        balances[p.user_id] += p.credits_expected;
        return {true, balances[p.user_id], p.id};
    }
    Billing::CreditResult refund_capture(const std::string& capture_id,
                                         const std::string& refund_id,
                                         std::int64_t amount_cents) override {
        ++refund_calls;
        for (auto& [order, p] : payments) {
            if (p.provider_capture_id != capture_id)
                continue;
            if (refunds.count(refund_id))
                return {false, balances[p.user_id], p.id};
            if (amount_cents <= 0 || amount_cents > p.amount_cents)
                throw Repositories::ValidationError("invalid_refund_amount", "out of range");
            refunds.insert(refund_id);
            const std::int64_t credits = p.credits_expected * amount_cents / p.amount_cents;
            if (balances[p.user_id] >= credits) {
                balances[p.user_id] -= credits;
                Domain::WalletEntry e;
                e.user_id = p.user_id;
                e.delta_credits = -credits;
                e.kind = Domain::WalletEntryKind::kRefund;
                e.reference = refund_id;
                entries.push_back(e);
            }
            return {true, balances[p.user_id], p.id};
        }
        throw Repositories::NotFoundError("payment");
    }
    Billing::CreditResult adjust(const std::string& user_id,
                                 std::int64_t delta,
                                 const std::string&,
                                 const std::string& admin_id) override {
        if (balances[user_id] + delta < 0)
            throw Repositories::ConflictError("insufficient_balance", "negative");
        adjusted_by.push_back(admin_id);
        balances[user_id] += delta;
        return {true, balances[user_id], ""};
    }
};

class BillingUseCaseTest : public ::testing::Test {
protected:
    FakeBillingStore store;

    // Outside effects.
    int receipts = 0, failures = 0, refund_mails = 0, orders = 0, captures = 0;
    std::string capture_status = "COMPLETED";
    std::optional<std::string> capture_error;
    bool signature_ok = true;
    bool verifier_down = false;

    Billing::NoticePorts notice_ports() {
        Billing::NoticePorts p;
        p.find_user = [](const std::string& id) {
            Domain::User u;
            u.id = id;
            return std::optional<Domain::User>(u);
        };
        p.send_receipt = [this](const Domain::User&,
                                const std::string&,
                                std::int64_t,
                                const std::string&,
                                std::int64_t,
                                std::int64_t,
                                const std::string&,
                                const std::string&) { ++receipts; };
        p.send_failed =
            [this](const Domain::User&, std::int64_t, const std::string&, const std::string&, const std::string&) {
                ++failures;
            };
        p.send_refund = [this](const Domain::User&,
                               const std::string&,
                               std::int64_t,
                               const std::string&,
                               std::int64_t,
                               std::int64_t,
                               const std::string&,
                               const std::string&) { ++refund_mails; };
        return p;
    }
    Billing::Notices notices{store, notice_ports()};

    Billing::Checkout checkout() {
        Billing::CheckoutPorts p;
        p.configured_limits = [] { return Billing::Limits{200, 100, 5000}; };
        p.create_order =
            [this](std::int64_t, const std::string&, const std::string&, const std::string&, const std::string&) {
                ++orders;
                return Billing::PayPalOrder{"order-new", "https://approve.example"};
            };
        p.capture_order = [this](const std::string& order_id) {
            ++captures;
            if (capture_error)
                throw std::runtime_error(*capture_error);
            return Billing::PayPalCapture{"cap-" + order_id, 1000, "USD", capture_status};
        };
        return {store, notices, std::move(p)};
    }

    WebhookOutcome deliver(const std::string& body) {
        Billing::PayPalWebhook webhook(store, notices, [this](const auto&, const std::string&) {
            if (verifier_down)
                throw std::runtime_error("PayPal unreachable");
            return signature_ok;
        });
        return webhook.receive({}, body);
    }

    static std::string completed(const std::string& order_id, const std::string& value = "10.00") {
        return json{{"id", "evt-c"},
                    {"event_type", "PAYMENT.CAPTURE.COMPLETED"},
                    {"resource",
                     {{"id", "cap-" + order_id},
                      {"amount", {{"currency_code", "USD"}, {"value", value}}},
                      {"supplementary_data", {{"related_ids", {{"order_id", order_id}}}}}}}}
            .dump();
    }

    static std::string refunded(const std::string& refund_id,
                                const std::string& href,
                                const std::string& value = "10.00",
                                const std::string& type = "PAYMENT.CAPTURE.REFUNDED") {
        return json{{"id", "evt-r"},
                    {"event_type", type},
                    {"resource",
                     {{"id", refund_id},
                      {"amount", {{"currency_code", "USD"}, {"value", value}}},
                      {"links", json::array({{{"rel", "up"}, {"href", href}}})}}}}
            .dump();
    }

    template <typename Fn>
    static std::string error_code(Fn&& fn) {
        try {
            fn();
        } catch (const Repositories::ValidationError& e) {
            return e.code();
        } catch (const Repositories::ConflictError& e) {
            return e.code();
        } catch (const Repositories::NotFoundError& e) {
            return e.resource();
        }
        return "";
    }

    std::string topup_error(const Billing::TopupRequest& request) {
        return error_code([&] { checkout().topup("u", request, {"USD", "", ""}); });
    }
};

// ── Top-up ───────────────────────────────────────────────────────────────

TEST_F(BillingUseCaseTest, AnAmountThatWouldOverflowTheRateIsRefused) {
    // 2^61 cents at 100 credits per unit: the 64-bit product wrapped negative.
    EXPECT_EQ(topup_error({std::nullopt, true, std::int64_t{1} << 61}), "amount_out_of_range");
    store.row->credits_per_unit = std::numeric_limits<std::int64_t>::max();
    EXPECT_EQ(topup_error({std::nullopt, true, 500}), "amount_out_of_range");
    EXPECT_EQ(orders, 0);
}

TEST_F(BillingUseCaseTest, ACustomAmountIsPricedByTheServer) {
    checkout().topup("u", {std::nullopt, true, 500}, {"USD", "", ""});
    const auto& p = store.payments.at("order-new");
    EXPECT_EQ(p.user_id, "u");
    EXPECT_EQ(p.amount_cents, 500);
    EXPECT_EQ(p.credits_expected, 500);
}

TEST_F(BillingUseCaseTest, ExactlyOneOfPackageAndAmount) {
    EXPECT_EQ(topup_error({}), "invalid_topup_request");
    EXPECT_EQ(topup_error({kPackageId, true, 500}), "invalid_topup_request");
    EXPECT_EQ(topup_error({std::nullopt, true, std::nullopt}), "not_integer");
}

TEST_F(BillingUseCaseTest, ARefusedAmountNeverCreatesAProviderOrder) {
    EXPECT_EQ(topup_error({std::nullopt, true, 99}), "amount_out_of_range");
    EXPECT_EQ(topup_error({std::nullopt, true, 100001}), "amount_out_of_range");
    EXPECT_EQ(topup_error({std::nullopt, true, -500}), "credits_too_small");
    store.row->credits_per_unit = 0;
    EXPECT_EQ(topup_error({std::nullopt, true, 500}), "credits_too_small");
    EXPECT_EQ(orders, 0);
    EXPECT_TRUE(store.payments.empty());
}

TEST_F(BillingUseCaseTest, AnUnknownOrInactivePackageIsNotSold) {
    EXPECT_EQ(topup_error({std::string("nonsense"), false, std::nullopt}), "invalid_uuid");
    EXPECT_EQ(topup_error({kPackageId, false, std::nullopt}), "billing_package");
    Domain::Package pkg;
    pkg.id = kPackageId;
    pkg.amount_cents = 1000;
    pkg.credits = 1500;
    pkg.active = false;
    store.packages[kPackageId] = pkg;
    EXPECT_EQ(topup_error({kPackageId, false, std::nullopt}), "billing_package");
    store.packages[kPackageId].active = true;
    checkout().topup("u", {kPackageId, false, std::nullopt}, {"USD", "", ""});
    EXPECT_EQ(store.payments.at("order-new").credits_expected, 1500);
}

TEST_F(BillingUseCaseTest, TheConfiguredLimitsStandInForAMissingSettingsRow) {
    store.row.reset();
    EXPECT_EQ(checkout().limits().credits_per_unit, 200);
    EXPECT_EQ(topup_error({std::nullopt, true, 6000}), "amount_out_of_range");
}

// ── Capture ──────────────────────────────────────────────────────────────

TEST_F(BillingUseCaseTest, SomebodyElsesOrderIsNotFoundAndUntouched) {
    store.add_payment("o1", "owner");
    EXPECT_EQ(error_code([&] { checkout().capture("thief", "o1"); }), "payment");
    EXPECT_EQ(error_code([&] { checkout().capture("thief", "no-such-order"); }), "payment");
    EXPECT_EQ(captures, 0);
    EXPECT_EQ(store.credit_calls, 0);
}

TEST_F(BillingUseCaseTest, ASecondCaptureDoesNotCallTheProviderAgain) {
    store.add_payment("o1", "u");
    const auto first = checkout().capture("u", "o1");
    ASSERT_TRUE(first.settled);
    checkout().after_capture(*first.settled);
    const auto second = checkout().capture("u", "o1");
    EXPECT_TRUE(first.credited);
    EXPECT_FALSE(second.credited);
    EXPECT_FALSE(second.settled);
    EXPECT_EQ(second.balance, 1000);
    EXPECT_EQ(captures, 1);
    EXPECT_EQ(receipts, 1);
}

TEST_F(BillingUseCaseTest, AFailedOrRefundedPaymentIsNotCapturable) {
    store.add_payment("o1", "u").status = Domain::PaymentStatus::kFailed;
    store.add_payment("o2", "u").status = Domain::PaymentStatus::kRefunded;
    EXPECT_EQ(error_code([&] { checkout().capture("u", "o1"); }), "payment_not_capturable");
    EXPECT_EQ(error_code([&] { checkout().capture("u", "o2"); }), "payment_not_capturable");
    EXPECT_EQ(captures, 0);
}

TEST_F(BillingUseCaseTest, AnUnsettledCaptureCreditsNothing) {
    store.add_payment("o1", "u");
    capture_status = "PENDING";
    const auto outcome = checkout().capture("u", "o1");
    EXPECT_TRUE(outcome.pending);
    EXPECT_EQ(outcome.status, "PENDING");
    EXPECT_EQ(store.credit_calls, 0);
}

TEST_F(BillingUseCaseTest, OnlyAnUnapprovedOrderBecomesAConflict) {
    store.add_payment("o1", "u");
    capture_error = "422 ORDER_NOT_APPROVED";
    EXPECT_EQ(error_code([&] { checkout().capture("u", "o1"); }), "order_not_approved");
    capture_error = "503";
    EXPECT_THROW(checkout().capture("u", "o1"), std::runtime_error);
    EXPECT_EQ(store.credit_calls, 0);
}

// ── Webhook ──────────────────────────────────────────────────────────────

TEST_F(BillingUseCaseTest, ABadSignatureTouchesNothing) {
    store.add_payment("o1", "u");
    signature_ok = false;
    EXPECT_EQ(deliver(completed("o1")), WebhookOutcome::InvalidSignature);
    verifier_down = true;
    EXPECT_EQ(deliver(completed("o1")), WebhookOutcome::VerifierUnavailable);
    EXPECT_EQ(store.credit_calls, 0);
}

TEST_F(BillingUseCaseTest, ARedeliveredCaptureCreditsOnce) {
    store.add_payment("o1", "u");
    EXPECT_EQ(deliver(completed("o1")), WebhookOutcome::Handled);
    EXPECT_EQ(deliver(completed("o1")), WebhookOutcome::Handled);
    EXPECT_EQ(store.balances["u"], 1000);
    EXPECT_EQ(receipts, 1);
    EXPECT_EQ(failures, 0);
}

TEST_F(BillingUseCaseTest, AnAmountMismatchSendsOneFailureNotice) {
    store.add_payment("o1", "u");
    deliver(completed("o1", "1.00"));
    deliver(completed("o1", "1.00"));
    EXPECT_EQ(store.balances["u"], 0);
    EXPECT_EQ(failures, 1);
}

TEST_F(BillingUseCaseTest, WhatARetryCannotFixIsAcknowledged) {
    EXPECT_EQ(deliver(completed("unknown-order")), WebhookOutcome::Handled);
    EXPECT_EQ(deliver(completed("o1", "ten")), WebhookOutcome::Ignored);
    EXPECT_EQ(deliver(R"({"id":"e","event_type":"CHECKOUT.ORDER.APPROVED"})"), WebhookOutcome::Ignored);
}

TEST_F(BillingUseCaseTest, AMalformedSignedBodyAsksForARetry) {
    EXPECT_EQ(deliver("not json"), WebhookOutcome::Failed);
    EXPECT_EQ(deliver(R"({"id":12345})"), WebhookOutcome::Failed);
}

TEST_F(BillingUseCaseTest, ADebitThatCannotBeAppliedYetIsNotAcknowledged) {
    // Overtook CAPTURE.COMPLETED: no payment has this capture id.
    EXPECT_EQ(deliver(refunded("r1", "https://x/v2/payments/captures/cap-o1")), WebhookOutcome::Failed);
    // No capture id to be found at all.
    EXPECT_EQ(deliver(refunded("r1", "https://x/v2/payments/refunds/r1")), WebhookOutcome::Failed);
    EXPECT_EQ(store.refund_calls, 1);
}

TEST_F(BillingUseCaseTest, ARedeliveredRefundDebitsOnce) {
    store.add_payment("o1", "u");
    deliver(completed("o1"));
    const auto body = refunded("r1", "https://x/v2/payments/captures/cap-o1/?a=b#c");
    EXPECT_EQ(deliver(body), WebhookOutcome::Handled);
    EXPECT_EQ(deliver(body), WebhookOutcome::Handled);
    EXPECT_EQ(store.balances["u"], 0);
    EXPECT_EQ(refund_mails, 1);
}

TEST_F(BillingUseCaseTest, AReversalDebitsLikeARefund) {
    store.add_payment("o1", "u");
    deliver(completed("o1"));
    EXPECT_EQ(deliver(refunded("r1", "https://x/captures/cap-o1", "4.00", "PAYMENT.CAPTURE.REVERSED")),
              WebhookOutcome::Handled);
    EXPECT_EQ(store.balances["u"], 600);
}

TEST_F(BillingUseCaseTest, ASkippedDebitSendsNoRefundNotice) {
    store.add_payment("o1", "u");
    deliver(completed("o1"));
    store.balances["u"] = 0;
    EXPECT_EQ(deliver(refunded("r1", "https://x/captures/cap-o1")), WebhookOutcome::Handled);
    EXPECT_EQ(refund_mails, 0);
}

TEST_F(BillingUseCaseTest, ARefusedRefundAmountIsAcknowledged) {
    store.add_payment("o1", "u");
    deliver(completed("o1"));
    EXPECT_EQ(deliver(refunded("r1", "https://x/captures/cap-o1", "20.00")), WebhookOutcome::Handled);
    EXPECT_EQ(store.balances["u"], 1000);
}

// ── Manual adjustment ────────────────────────────────────────────────────

TEST_F(BillingUseCaseTest, AnAdjustmentIsAuditedOnlyWhenItWasWritten) {
    std::vector<std::string> audited;
    Billing::AdjustmentPorts ports;
    ports.audit =
        [&](const std::string& actor, const std::string&, const std::string&, const std::string&, const json&) {
            audited.push_back(actor);
        };
    Billing::WalletAdjustments adjustments(store, ports);
    EXPECT_EQ(error_code([&] { adjustments.apply("admin", "u", {-1, "why", false}); }), "insufficient_balance");
    EXPECT_TRUE(audited.empty());
    EXPECT_EQ(adjustments.apply("admin", "u", {5, "why", false}).balance, 5);
    EXPECT_EQ(audited, std::vector<std::string>{"admin"});
    EXPECT_EQ(store.adjusted_by, std::vector<std::string>{"admin"});
}

}  // namespace
