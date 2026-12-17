#include <string>

std::string html_escape(const std::string& s);

std::string bad1(const std::string& detail) {
    // ruleid: ouroborosast.html-string-concat-unescaped-xss
    return "<p class=\"detail\">" + detail + "</p>\n";
}

std::string bad2(const std::string& reason) {
    std::string body;
    // ruleid: ouroborosast.html-string-concat-unescaped-xss
    body = "<p>" + reason + "</p>";
    return body;
}

std::string bad3(Request& req) {
    // ruleid: ouroborosast.html-string-concat-unescaped-xss
    return "<div>" + req.path + "</div>";
}

std::string good1(const std::string& detail) {
    // ok: ouroborosast.html-string-concat-unescaped-xss
    return "<p class=\"detail\">" + html_escape(detail) + "</p>\n";
}

std::string good2(const std::string& detail) {
    // ok: ouroborosast.html-string-concat-unescaped-xss
    return "Error: " + detail;
}

std::string good3(int code) {
    // ok: ouroborosast.html-string-concat-unescaped-xss
    return "<h1>" + std::to_string(code) + "</h1>";
}
