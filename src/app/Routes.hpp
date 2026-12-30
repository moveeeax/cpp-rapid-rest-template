#pragma once

#include <string>
#include <vector>

namespace Api {

struct Route {
    std::string method;
    std::string path;
};

/// The routes Drogon has registered, without CORS preflights, sorted by path.
std::vector<Route> list_routes();

}  // namespace Api
