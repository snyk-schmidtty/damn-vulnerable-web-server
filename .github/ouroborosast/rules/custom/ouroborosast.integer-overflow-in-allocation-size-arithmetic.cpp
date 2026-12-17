#include <cstdlib>
#include <cstdint>
#include <cstring>

struct Hdr { uint32_t a; uint32_t b; };

void vuln_decl(const char* s1, const char* s2) {
    unsigned int content_len = (unsigned int)strtoul(s1, nullptr, 10);
    unsigned int filename_len = (unsigned int)strtoul(s2, nullptr, 10);
    // ruleid: ouroborosast.integer-overflow-in-allocation-size-arithmetic
    uint32_t allocation = (uint32_t)sizeof(Hdr) + content_len + filename_len;
    char* buf = (char*)malloc(allocation);
    free(buf);
}

void vuln_direct(const char* s) {
    unsigned int len = (unsigned int)strtoul(s, nullptr, 10);
    // ruleid: ouroborosast.integer-overflow-in-allocation-size-arithmetic
    char* p = (char*)malloc(sizeof(Hdr) + len + 1);
    free(p);
}

void vuln_mul(const char* s) {
    unsigned int count = atoi(s);
    unsigned int elem = 16;
    // ruleid: ouroborosast.integer-overflow-in-allocation-size-arithmetic
    char* p = (char*)malloc(count * elem);
    free(p);
}

void ok_no_arith(const char* s) {
    unsigned int len = (unsigned int)strtoul(s, nullptr, 10);
    // ok: ouroborosast.integer-overflow-in-allocation-size-arithmetic
    char* p = (char*)malloc(len);
    free(p);
}

void ok_constants() {
    // ok: ouroborosast.integer-overflow-in-allocation-size-arithmetic
    char* p = (char*)malloc(sizeof(Hdr) + 16);
    free(p);
}

void ok_const_decl() {
    uint32_t a = 10;
    // ok: ouroborosast.integer-overflow-in-allocation-size-arithmetic
    uint32_t total = (uint32_t)sizeof(Hdr) + 128;
    char* p = (char*)malloc(total);
    free(p);
}
