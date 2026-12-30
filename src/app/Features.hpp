#pragma once

#include <vector>

#include "platform/module/Feature.hpp"

namespace Features {

/// Every feature of this build, in startup order.
const std::vector<Platform::Feature>& all();

}  // namespace Features
