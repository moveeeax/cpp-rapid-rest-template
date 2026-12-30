/**
 * @file FeaturesController.hpp
 * @brief Tells a client which modules are switched off, so that it can hide
 *        their pages. Public: the answer is what the 404s already show.
 */

#pragma once

#include <functional>

#include <drogon/HttpController.h>

namespace Api {

using namespace drogon;

class FeaturesController : public HttpController<FeaturesController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(FeaturesController::list, "/api/v1/features", Get);
    METHOD_LIST_END

    void list(const HttpRequestPtr&, std::function<void(const HttpResponsePtr&)>&& callback);
};

}  // namespace Api
