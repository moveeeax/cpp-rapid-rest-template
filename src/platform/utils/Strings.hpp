/**
 * @file Strings.hpp
 * @brief Small string helpers used in multiple modules.
 *
 * Declarations only — the bodies live in Strings.cpp (compiled once into
 * app_core; ADR 0003 as amended 2026-08-22). The kDefault*Csv path constants
 * stay inline constexpr here: they are read directly by Auth / RateLimit /
 * BillingController and the tests, not just by the bodies below.
 */

#pragma once

#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace Utils::Strings {

/**
 * @brief The platform's own never-authenticated, never-throttled routes.
 *        Features declare theirs, see platform/security/PublicPaths.hpp.
 *        Entries match exactly, or by prefix when they end in a star.
 */
inline constexpr const char* kInfraPublicPathsCsv =
    "/,/healthz,/ready,/health,/metrics,"
    "/api/v1/docs,/api/v1/openapi.yaml,/api/v1/features";

/**
 * @brief True if @p path is covered by @p public_paths — exact match, or a
 *        prefix match for an entry ending in `*`. Shared by Auth / RateLimit /
 *        Idempotency so they can't disagree about what's public.
 */
bool path_is_public(const std::unordered_set<std::string>& public_paths, const std::string& path);

/// Canonical truthy set for boolean flags: "true" / "1" / "yes". Shared by
/// Config's env/bool parsing and the direct getenv checks so the two paths
/// can't drift on what counts as "on".
bool flag_true(std::string_view value);

/// True iff env var @p name is set to a truthy value (see flag_true).
bool env_flag_true(const char* name);

/// Join @p v with @p sep between elements ("a,b,c" for sep ",").
std::string join(const std::vector<std::string>& v, const char* sep);

/**
 * @brief Split @p csv on commas, dropping empty components.
 */
std::vector<std::string> split_csv_vec(const std::string& csv);

/// CSV → unordered_set wrapper for callers that need set semantics (auth /
/// rate-limit public paths). Built on top of split_csv_vec — single source.
std::unordered_set<std::string> split_csv_set(const std::string& csv);

/// Base CSV (full-override semantics) + extra CSV (additive semantics) → one
/// set. This is THE way `api.public_paths` and `api.public_paths_extra` are
/// combined — Auth and RateLimit both call it so the two middlewares can't
/// disagree about what the extra key means. Empty extra is a no-op.
std::unordered_set<std::string> merge_csv_sets(const std::string& base_csv, const std::string& extra_csv);

/// Partially redact an email for logs: keep the first local char and the full
/// domain, mask the rest ("john.doe@example.com" -> "j***@example.com"). A
/// single-char (or empty) local part is fully masked so it can't be recovered.
/// Inputs without '@' are treated as the local part (defensive — not a real
/// address). Use everywhere an address would otherwise land in a log line; raw
/// PII in logs is inherited by every fork by default.
std::string mask_email(const std::string& email);

}  // namespace Utils::Strings
