#include <string>
#include <filesystem>

void serve_a(int sock, const Req& req, const std::string& root) {
    std::string docroot(root);
    std::string joined = docroot + req.clean_path;
    // ruleid: ouroborosast.cpp-tautological-docroot-prefix-check
    if (joined.rfind(docroot, 0) != 0) {
        return;
    }
    std::error_code ec;
    std::string p = std::filesystem::weakly_canonical(std::filesystem::path(joined), ec).string();
    serve_file(sock, p);
}

void serve_b(int sock, const Req& req, const std::string& base) {
    std::string full;
    full = base + req.path;
    // ruleid: ouroborosast.cpp-tautological-docroot-prefix-check
    if (full.find(base) != 0) {
        return;
    }
    serve_file(sock, full);
}

void serve_c(int sock, const Req& req, const std::string& docroot) {
    std::string joined = docroot + req.clean_path;
    std::error_code ec;
    std::filesystem::path canon = std::filesystem::weakly_canonical(std::filesystem::path(joined), ec);
    std::filesystem::path root = std::filesystem::canonical(docroot, ec);
    auto rel = canon.lexically_relative(root);
    // ok: ouroborosast.cpp-tautological-docroot-prefix-check
    if (rel.empty() || *rel.begin() == "..") {
        return;
    }
    serve_file(sock, canon.string());
}

void serve_d(int sock, const Req& req, const std::string& docroot) {
    std::string joined = docroot + req.clean_path;
    std::error_code ec;
    std::string canon = std::filesystem::weakly_canonical(std::filesystem::path(joined), ec).string();
    std::string root_c = std::filesystem::canonical(docroot, ec).string();
    // ok: ouroborosast.cpp-tautological-docroot-prefix-check
    if (canon.rfind(root_c + "/", 0) != 0) {
        return;
    }
    serve_file(sock, canon);
}
