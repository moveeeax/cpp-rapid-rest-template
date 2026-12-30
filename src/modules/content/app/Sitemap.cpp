#include "modules/content/app/Sitemap.hpp"

namespace Content {

namespace {

// XML-escape of the five significant characters.
std::string esc(const std::string& s) {
    std::string o;
    o.reserve(s.size() + 16);
    for (char c : s) {
        switch (c) {
            case '&':
                o += "&amp;";
                break;
            case '<':
                o += "&lt;";
                break;
            case '>':
                o += "&gt;";
                break;
            case '"':
                o += "&quot;";
                break;
            case '\'':
                o += "&#39;";
                break;
            default:
                o += c;
        }
    }
    return o;
}

}  // namespace

std::string render_sitemap(const std::string& base_url,
                           const std::vector<Repositories::PostStore::SitemapEntry>& entries) {
    // Escaped once: the base URL is loop-invariant, only slugs vary.
    const std::string base = esc(base_url);

    std::string xml;
    xml.reserve(entries.size() * 128 + 256);
    xml += "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    xml += "<urlset xmlns=\"http://www.sitemaps.org/schemas/sitemap/0.9\">\n";
    xml += "  <url><loc>" + base + "/</loc><changefreq>monthly</changefreq><priority>1.0</priority></url>\n";
    for (const auto& e : entries) {
        xml += "  <url><loc>" + base + "/posts/" + esc(e.slug) + "</loc>";
        if (!e.lastmod.empty())
            xml += "<lastmod>" + e.lastmod + "</lastmod>";
        xml += "<changefreq>monthly</changefreq><priority>0.6</priority></url>\n";
    }
    xml += "</urlset>\n";
    return xml;
}

}  // namespace Content
