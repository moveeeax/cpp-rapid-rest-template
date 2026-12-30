/**
 * @file test_self_service.cpp
 * @brief The account use cases against an in-memory store: no database.
 */

#include <chrono>
#include <set>
#include <stdexcept>

#include <gtest/gtest.h>

#include "core/account/app/SelfService.hpp"
#include "fake_user_store.hpp"
#include "platform/db/RepoErrors.hpp"
#include "platform/security/Password.hpp"
#include "platform/security/Tokens.hpp"

namespace {

using Security::Tokens::Purpose;

constexpr const char* kSecret = "self-service-test-secret";

class SelfServiceTest : public ::testing::Test {
protected:
    TestFakes::FakeUserStore store;
    std::set<std::string> claimed;
    std::vector<std::string> signed_out;
    int mails = 0;

    Account::Ports ports() {
        Account::Ports p;
        p.claim_token = [this](const std::string& hash, int) { return claimed.insert(hash).second; };
        p.revoke_sessions = [this](const std::string& id) { signed_out.push_back(id); };
        p.send_confirm = [this](const Domain::User&) { ++mails; };
        p.send_reset = [this](const Domain::User&) { ++mails; };
        p.send_change_email = [this](const Domain::User&, const std::string&) { ++mails; };
        return p;
    }
    Account::SelfService service() { return {store, ports(), kSecret}; }

    void add(const std::string& id, const std::string& password = "") {
        Domain::User u;
        u.id = id;
        u.email = id + "@example.com";
        if (!password.empty())
            u.password_hash = Security::Password::hash(password);
        store.users[id] = u;
    }

    static std::string token(const std::string& sub, Purpose purpose, const nlohmann::json& extra = {}) {
        return Security::Tokens::issue(kSecret, sub, purpose, std::chrono::hours(1), extra);
    }

    template <typename Fn>
    static std::string error_code(Fn&& fn) {
        try {
            fn();
        } catch (const Repositories::ValidationError& e) {
            return e.code();
        } catch (const Repositories::ConflictError& e) {
            return e.code();
        } catch (const Repositories::UnauthorizedError& e) {
            return e.code();
        }
        return "";
    }
};

TEST_F(SelfServiceTest, AConfirmationLinkWorksOnce) {
    add("a");
    const auto link = token("a", Purpose::Confirm);
    service().confirm(link);
    EXPECT_TRUE(store.users["a"].confirmed);
    EXPECT_EQ(error_code([&] { service().confirm(link); }), "invalid_token");
}

TEST_F(SelfServiceTest, ATokenThatCannotBeRecordedChangesNothing) {
    add("a");
    auto broken = ports();
    broken.claim_token = [](const std::string&, int) -> bool { throw std::runtime_error("database down"); };
    Account::SelfService service(store, broken, kSecret);
    EXPECT_EQ(error_code([&] { service.confirm(token("a", Purpose::Confirm)); }), "invalid_token");
    EXPECT_FALSE(store.users["a"].confirmed);
}

TEST_F(SelfServiceTest, AResetSignsTheUserOutEverywhere) {
    add("a", "old-password");
    service().reset_password(token("a", Purpose::ResetPassword), "new-password");
    EXPECT_TRUE(Security::Password::verify("new-password", *store.users["a"].password_hash));
    EXPECT_EQ(signed_out, std::vector<std::string>{"a"});
}

TEST_F(SelfServiceTest, AResetRequestForAnUnknownAddressSendsNothing) {
    service().request_password_reset("nobody@example.com");
    EXPECT_EQ(mails, 0);
}

TEST_F(SelfServiceTest, ATakenAddressDoesNotBurnTheLink) {
    add("a");
    add("b");
    const auto link = token("a", Purpose::ChangeEmail, {{"new_email", "b@example.com"}});
    EXPECT_EQ(error_code([&] { service().change_email(link); }), "email_taken");
    EXPECT_TRUE(claimed.empty());
}

TEST_F(SelfServiceTest, AnInviteCannotResetALiveAccount) {
    add("a", "old-password");
    EXPECT_EQ(error_code([&] { service().accept_invite(token("a", Purpose::Invite), "new-password"); }),
              "invalid_token");
    EXPECT_TRUE(Security::Password::verify("old-password", *store.users["a"].password_hash));
    EXPECT_TRUE(signed_out.empty());
}

TEST_F(SelfServiceTest, ATokenForOnePurposeDoesNotServeAnother) {
    add("a");
    EXPECT_EQ(error_code([&] { service().accept_invite(token("a", Purpose::Confirm), "new-password"); }),
              "invalid_token");
}

TEST_F(SelfServiceTest, AWrongOldPasswordChangesNothing) {
    add("a", "old-password");
    EXPECT_EQ(error_code([&] { service().change_password("a", "guess", "new-password"); }), "invalid_credentials");
    EXPECT_TRUE(Security::Password::verify("old-password", *store.users["a"].password_hash));
    EXPECT_TRUE(signed_out.empty());
}

}  // namespace
