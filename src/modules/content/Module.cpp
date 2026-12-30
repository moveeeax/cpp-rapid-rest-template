#include "modules/content/Module.hpp"

namespace Features {

Platform::Feature content() {
    return {.name = "content",
            .public_paths = "/api/v1/public/posts,/api/v1/public/posts/*,/posts/*,/sitemap.xml,/uploads/*"};
}

}  // namespace Features
