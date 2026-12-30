/**
 * @file test_sign_in.cpp
 * @brief Registration and sessions against an in-memory store: no database, no
 *        Redis.
 */

#include <set>

#include <gtest/gtest.h>

#include "core/auth/app/SignIn.hpp"
#include "fake_user_store.hpp"
#include "platform/db/RepoErrors.hpp"
#include "platform/security/Password.hpp"

namespace {

class SignInTest : public ::testing::Test {
protected:
    TestFakes::FakeUserStore store;
    Security::Auth::AuthConfig config;
    std::set<std::string> live;
    std::vector<std::string> failures;
    bool can_record = true;

    void SetUp() override {
        config.jwt_secret = "sign-in-test-secret";
        Domain::User u;
        u.id = "a";
        u.email = "a@example.com";
        u.password_hash = Security::Password::hash("right-password");
        store.users["a"] = u;
    }

    Identity::SignIn sign_in() {
        Identity::Ports p;
        p.record_session = [this](const std::string&, const std::string& jti, int) {
            if (can_record)
                live.insert(jti);
            return can_record;
        };
        p.session_is_live = [this](const std::string& jti) { return live.count(jti) > 0; };
        p.revoke_session = [this](const std::string& jti) { live.erase(jti); };
        p.send_confirm = [](const Domain::User&) {};
        p.login_failed = [this](const std::string& user_id, const std::string&) { failures.push_back(user_id); };
        return {store, config, std::move(p)};
    }

    template <typename Fn>
    static std::string error_code(Fn&& fn) {
        try {
            fn();
        } catch (const Repositories::UnauthorizedError& e) {
            return e.code();
        } catch (const Repositories::UnavailableError& e) {
            return e.code();
        }
        return "";
    }
};

TEST_F(SignInTest, UnknownAddressAndWrongPasswordLookTheSame) {
    EXPECT_EQ(error_code([&] { sign_in().login("nobody@example.com", "x"); }), "invalid_credentials");
    EXPECT_EQ(error_code([&] { sign_in().login("a@example.com", "x"); }), "invalid_credentials");
    EXPECT_EQ(failures, (std::vector<std::string>{"", "a"}));
    EXPECT_TRUE(live.empty());
}

TEST_F(SignInTest, NoSessionIsIssuedWhenItCannotBeRecorded) {
    can_record = false;
    EXPECT_EQ(error_code([&] { sign_in().login("a@example.com", "right-password"); }), "session_unavailable");
}

TEST_F(SignInTest, ARefreshTokenWorksOnce) {
    const auto first = sign_in().login("a@example.com", "right-password");
    const auto second = sign_in().refresh(first.tokens.refresh);
    EXPECT_EQ(live.size(), 1U);
    EXPECT_EQ(error_code([&] { sign_in().refresh(first.tokens.refresh); }), "revoked");
    EXPECT_EQ(error_code([&] { sign_in().refresh(second.tokens.refresh); }), "");
}

TEST_F(SignInTest, AnAccessTokenIsNotARefreshToken) {
    const auto session = sign_in().login("a@example.com", "right-password");
    EXPECT_EQ(error_code([&] { sign_in().refresh(session.tokens.access); }), "not_a_refresh");
}

TEST_F(SignInTest, LogoutEndsTheSession) {
    const auto session = sign_in().login("a@example.com", "right-password");
    sign_in().logout(session.tokens.refresh);
    EXPECT_TRUE(live.empty());
}

TEST_F(SignInTest, ADeletedUserCannotRefresh) {
    const auto session = sign_in().login("a@example.com", "right-password");
    store.users.clear();
    EXPECT_EQ(error_code([&] { sign_in().refresh(session.tokens.refresh); }), "user_gone");
    EXPECT_TRUE(live.empty());
}

TEST_F(SignInTest, RegistrationStoresAHashAndAnUnconfirmedUser) {
    const auto user = sign_in().register_user({"b@example.com", "password1", std::nullopt, std::nullopt});
    EXPECT_FALSE(user.confirmed);
    EXPECT_TRUE(Security::Password::looks_hashed(*store.users[user.id].password_hash));
}

}  // namespace
