#include "modules/content/Module.hpp"

#include "modules/content/Enabled.hpp"

namespace Features {

Platform::Feature content() {
    return {.name = "content",
            .public_paths = "/api/v1/public/posts,/api/v1/public/posts/*,/posts/*,/sitemap.xml,/uploads/*",
            // /sitemap.xml is not here: it stays up and lists only the site root.
            .routes =
                "/api/v1/posts,/api/v1/posts/*,/api/v1/public/posts,/api/v1/public/posts/*,"
                "/api/v1/admin/uploads,/api/v1/admin/uploads/*,/posts/*,/uploads/*",
            .enabled = &Core::content_enabled};
}

}  // namespace Features
