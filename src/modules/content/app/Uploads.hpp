/**
 * @file Uploads.hpp
 * @brief The rules of image upload: what is accepted, how it is keyed, what can
 *        be deleted and what is served back. No HTTP here; the storage backend
 *        is passed in.
 */

#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "platform/storage/Storage.hpp"

namespace Content {

inline constexpr std::size_t kMaxUploadBytes = 5 * 1024 * 1024;  // 5 MB

/// An upload that passed every check.
struct ImageKind {
    std::string ext;  // lowercase
    std::string content_type;
};

struct StoredUpload {
    std::string key;
    std::string url;
};

struct UploadItem {
    std::string key;
    std::string name;
    std::string url;
    std::size_t size_bytes{0};
    std::string content_type;
    std::string created_at;
};

struct UploadPage {
    std::vector<UploadItem> items;
    std::size_t total{0};
};

// Cheap magic-number sniff: confirm the bytes actually match the claimed image
// type, so a .jpg that's really HTML/script can't be stored and served back.
bool image_bytes_match(const std::string& ext, std::string_view b);

// The single extension → MIME table (uploads are raster images only; SVG
// intentionally excluded: it can carry inline <script> → stored XSS when
// served same-origin). Lowercases its input; empty result = unknown ext.
std::string mime_for_ext(std::string ext);

// Extension → content type for listings/serving; unknown extensions map to
// application/octet-stream (which is not servable).
std::string content_type_for(const std::string& name);

/// Throws ValidationError: unsupported_type, bad_size or bad_content.
ImageKind check_image(std::string ext, std::string_view bytes);

/// Stores under an opaque random key (never a client-supplied filename) in the
/// posts/ prefix. Throws UnavailableError when the backend fails.
StoredUpload store_image(Storage::StorageBackend& storage, const ImageKind& kind, std::string_view bytes);

UploadPage list_uploads(Storage::StorageBackend& storage, int limit, int offset);

/// The single-segment basename of an upload key (keys are posts/<hex>.<ext>).
bool is_upload_name(const std::string& name);

/// @p name passed is_upload_name(). Throws NotFoundError when there is no such object.
void delete_upload(Storage::StorageBackend& storage, const std::string& name);

/// The content type to serve @p key with; empty for a key that must not be
/// served: unsafe, outside posts/ or without an allowed image extension.
std::optional<std::string> servable_type(const std::string& key);

/// Throws NotFoundError for an absent object, UnavailableError when the backend
/// fails.
std::string read_upload(Storage::StorageBackend& storage, const std::string& key);

}  // namespace Content
