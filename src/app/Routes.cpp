#include "app/Routes.hpp"

#include <algorithm>
#include <tuple>

#include <drogon/HttpAppFramework.h>

namespace Api {

namespace {

const char* method_name(drogon::HttpMethod method) {
    switch (method) {
        case drogon::Get:
            return "GET";
        case drogon::Post:
            return "POST";
        case drogon::Put:
            return "PUT";
        case drogon::Patch:
            return "PATCH";
        case drogon::Delete:
            return "DELETE";
        default:
            return nullptr;  // HEAD, OPTIONS
    }
}

}  // namespace

std::vector<Route> list_routes() {
    std::vector<Route> routes;
    for (const auto& [path, method, handler] : drogon::app().getHandlersInfo()) {
        if (const char* name = method_name(method))
            routes.push_back({name, path});
    }
    std::sort(routes.begin(), routes.end(), [](const Route& a, const Route& b) {
        return std::tie(a.path, a.method) < std::tie(b.path, b.method);
    });
    return routes;
}

}  // namespace Api
