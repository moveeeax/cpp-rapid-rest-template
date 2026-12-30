#include "app/FeaturesController.hpp"

#include <nlohmann/json.hpp>

#include "app/Features.hpp"
#include "platform/http/FeatureSwitch.hpp"
#include "platform/utils/ErrorResponse.hpp"

namespace Api {

void FeaturesController::list(const HttpRequestPtr&, std::function<void(const HttpResponsePtr&)>&& callback) {
    const auto disabled = middleware::disabled_features(Features::all());
    callback(Response::ok({{"data", {{"disabled", disabled}}}}));
}

}  // namespace Api
