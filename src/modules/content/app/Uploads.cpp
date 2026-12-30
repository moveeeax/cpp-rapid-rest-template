#include "modules/content/app/Uploads.hpp"

#include <algorithm>
#include <cctype>
#include <exception>
#include <initializer_list>
#include <utility>

#include <spdlog/spdlog.h>

#include "platform/db/RepoErrors.hpp"
#include "platform/utils/Crypto.hpp"

namespace Content {

bool image_bytes_match(const std::string& ext, std::string_view b) {
    const auto starts = [&](std::initializer_list<unsigned char> sig) {
        if (b.size() < sig.size())
            return false;
        std::size_t i = 0;
        for (unsigned char c : sig)
            if (static_cast<unsigned char>(b[i++]) != c)
                return false;
        return true;
    };
    if (ext == "jpg" || ext == "jpeg")
        return starts({0xFF, 0xD8, 0xFF});
    if (ext == "png")
        return starts({0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A});
    if (ext == "gif")
        return b.size() >= 6 && (b.compare(0, 6, "GIF87a") == 0 || b.compare(0, 6, "GIF89a") == 0);
    if (ext == "webp")
        return b.size() >= 12 && b.compare(0, 4, "RIFF") == 0 && b.compare(8, 4, "WEBP") == 0;
    return false;
}

std::string mime_for_ext(std::string ext) {
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return std::tolower(c); });
    if (ext == "jpg" || ext == "jpeg")
        return "image/jpeg";
    if (ext == "png")
        return "image/png";
    if (ext == "gif")
        return "image/gif";
    if (ext == "webp")
        return "image/webp";
    return {};
}

std::string content_type_for(const std::string& name) {
    const auto dot = name.rfind('.');
    const std::string mime = mime_for_ext(dot == std::string::npos ? std::string{} : name.substr(dot + 1));
    return mime.empty() ? "application/octet-stream" : mime;
}

ImageKind check_image(std::string ext, std::string_view bytes) {
    // Lowercased here (not only inside mime_for_ext) because the extension
    // also feeds the stored key and the magic-number sniff below.
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return std::tolower(c); });
    std::string type = mime_for_ext(ext);
    if (type.empty())
        throw Repositories::ValidationError("unsupported_type", "Allowed: jpg, jpeg, png, gif, webp");
    if (bytes.empty() || bytes.size() > kMaxUploadBytes)
        throw Repositories::ValidationError("bad_size", "File must be 1 byte – 5 MB");
    if (!image_bytes_match(ext, bytes))
        throw Repositories::ValidationError("bad_content", "File content does not match its image type");
    return {std::move(ext), std::move(type)};
}

StoredUpload store_image(Storage::StorageBackend& storage, const ImageKind& kind, std::string_view bytes) {
    const std::string key = "posts/" + Utils::Crypto::random_hex(16) + "." + kind.ext;
    try {
        // The only copy of the body: made once every check has passed.
        storage.put(key, std::string(bytes), kind.content_type);
    } catch (const std::exception& e) {
        spdlog::error("upload: storage put failed for {}: {}", key, e.what());
        throw Repositories::UnavailableError("storage_error", "Could not store the file");
    }
    return {key, storage.url(key)};
}

UploadPage list_uploads(Storage::StorageBackend& storage, int limit, int offset) {
    const auto all = storage.list("posts/");
    UploadPage page;
    page.total = all.size();
    const std::size_t from = std::min<std::size_t>(static_cast<std::size_t>(offset), all.size());
    const std::size_t to = std::min<std::size_t>(from + static_cast<std::size_t>(limit), all.size());
    for (std::size_t i = from; i < to; ++i) {
        const auto& o = all[i];
        const std::string name = o.key.substr(o.key.rfind('/') + 1);
        page.items.push_back({o.key, name, storage.url(o.key), o.size_bytes, content_type_for(name), o.last_modified});
    }
    return page;
}

bool is_upload_name(const std::string& name) {
    return !(name.empty() || name.find('/') != std::string::npos || name.find("..") != std::string::npos ||
             name.find('\\') != std::string::npos);
}

void delete_upload(Storage::StorageBackend& storage, const std::string& name) {
    const std::string key = "posts/" + name;
    if (!storage.exists(key))
        throw Repositories::NotFoundError("upload");
    storage.remove(key);
}

std::optional<std::string> servable_type(const std::string& key) {
    // Traversal guard: keys are opaque ids under posts/. key_is_safe covers
    // "..", a leading '/' or '\', empty and NUL; the backslash can also sit
    // mid-key on a Windows-style path, so reject it anywhere. Every key
    // store_image ever writes is "posts/" + a random hex name + extension —
    // defense-in-depth pins reads to that same prefix so the public route can
    // never be used to fetch an object stored under some other prefix a future
    // writer might introduce.
    if (!Storage::key_is_safe(key) || key.find('\\') != std::string::npos || key.rfind("posts/", 0) != 0)
        return std::nullopt;
    // Content type comes from the extension allowlist — never from the
    // request — and anything outside it (no extension, .svg, .html) is a
    // 404 rather than an octet-stream download.
    std::string type = content_type_for(key.substr(key.rfind('/') + 1));
    if (type == "application/octet-stream")
        return std::nullopt;
    return type;
}

std::string read_upload(Storage::StorageBackend& storage, const std::string& key) {
    std::optional<std::string> bytes;
    try {
        bytes = storage.get(key);
    } catch (const std::exception& e) {
        spdlog::error("serveUpload: storage get failed for {}: {}", key, e.what());
        throw Repositories::UnavailableError("storage_error", "Could not read the file");
    }
    if (!bytes)
        throw Repositories::NotFoundError("upload");
    return std::move(*bytes);
}

}  // namespace Content
