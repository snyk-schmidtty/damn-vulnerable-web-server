#include <cstdio>
#include <cstring>

void extract_a(mz_zip_archive& zip, int i, const char* deploy_dir) {
    char filename[512];
    // ruleid: ouroborosast.zip-slip-archive-entry-name-in-path
    mz_uint filename_len = mz_zip_reader_get_filename(&zip, i, filename, sizeof(filename));
    if (filename_len == 0) {
        return;
    }
    char output_path[1024];
    snprintf(output_path, sizeof(output_path), "%s/%s", deploy_dir, filename);
    write_file(output_path, nullptr, 0);
}

void extract_b(struct archive_entry* entry, const char* dest) {
    // ruleid: ouroborosast.zip-slip-archive-entry-name-in-path
    const char* name = archive_entry_pathname(entry);
    char full[1024];
    sprintf(full, "%s/%s", dest, name);
    FILE* f = fopen(full, "wb");
    if (f) fclose(f);
}

void fixed_names(const char* dest) {
    char full[1024];
    snprintf(full, sizeof(full), "%s/%s", dest, "index.html");
    FILE* f = fopen(full, "wb");
    if (f) fclose(f);
}

void extract_safe(mz_zip_archive& zip, int i, const char* deploy_dir) {
    char entry[512];
    // ok: ouroborosast.zip-slip-archive-entry-name-in-path
    mz_uint n = mz_zip_reader_get_filename(&zip, i, entry, sizeof(entry));
    if (n == 0 || entry[0] == '/' || strstr(entry, "..") != NULL) {
        return;
    }
    char out[1024];
    snprintf(out, sizeof(out), "%s/%s", deploy_dir, entry);
    write_file(out, nullptr, 0);
}
