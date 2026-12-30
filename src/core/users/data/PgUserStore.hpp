#pragma once

#include "core/users/data/UserStore.hpp"

namespace Users {

class PgUserUnitOfWork : public UserUnitOfWork {
public:
    void read(const std::function<void(UserStore&)>& work) override;
    void write(const std::function<void(UserStore&)>& work) override;
};

}  // namespace Users
