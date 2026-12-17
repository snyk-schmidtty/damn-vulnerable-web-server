#include <cstdio>
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>

void vuln_chmod_popen(const char* helper) {
    char temp_file_path[64] = "/tmp/helper_123";
    FILE* f = fopen(temp_file_path, "w");
    fclose(f);
    usleep(100000);
    // ruleid: ouroborosast.toctou-path-check-then-execute
    chmod(temp_file_path, 0755);
    FILE* out = popen(temp_file_path, "r");
    pclose(out);
}

void vuln_access_exec(const char* path, char* const argv[]) {
    // ruleid: ouroborosast.toctou-path-check-then-execute
    access(path, X_OK);
    sleep(1);
    execv(path, argv);
}

void vuln_chmod_system(const char* p) {
    // ruleid: ouroborosast.toctou-path-check-then-execute
    chmod(p, 0700);
    system(p);
}

void ok_fd_based(const char* tmpl) {
    char name[] = "/tmp/helperXXXXXX";
    int fd = mkstemp(name);
    // ok: ouroborosast.toctou-path-check-then-execute
    fchmod(fd, 0700);
    char* const args[] = {nullptr};
    char* const env[] = {nullptr};
    fexecve(fd, args, env);
}

void ok_different_paths(const char* a, const char* b) {
    // ok: ouroborosast.toctou-path-check-then-execute
    chmod(a, 0644);
    FILE* out = popen(b, "r");
    pclose(out);
}

void ok_no_check(const char* path) {
    // ok: ouroborosast.toctou-path-check-then-execute
    system("/usr/bin/true");
}
