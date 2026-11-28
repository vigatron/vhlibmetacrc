// Minimal self-contained test runner for BlockMetaCache.
// No external dependencies: returns non-zero exit code on any failure.

#include "vhmetablock_cache.hpp"

#include <cstdint>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

void check(bool cond, const std::string &name) {
    ++g_checks;
    if (!cond) {
        ++g_failures;
        std::cerr << "FAIL: " << name << std::endl;
    }
}

std::vector<uint8_t> make_data(size_t n) {
    std::vector<uint8_t> data(n);
    for (size_t i = 0; i < n; ++i)
        data[i] = static_cast<uint8_t>((i * 17 + 3) & 0xFF);
    return data;
}

} // namespace

int main() {
    const std::string tmp = std::filesystem::temp_directory_path().string();

    auto data = make_data(128);
    const uint16_t srclen = static_cast<uint16_t>(data.size());
    const uint16_t offs = 0;
    const uint8_t ll = 64;

    BlockMetaCache cache;
    check(cache.empty(), "new cache is empty");

    check(cache.init(data, tmp), "init succeeds");
    check(!cache.empty(), "cache not empty after init");

    // val() exposes the underlying precomputed CRC value.
    uint16_t v = cache.val(srclen, offs, ll);
    (void)v;

    // A fresh segment is not marked yet.
    check(!cache.check(srclen, offs, ll), "segment not valid before mark");

    // After mark, the segment validates.
    cache.mark(srclen, offs, ll);
    check(cache.check(srclen, offs, ll), "segment valid after mark");

    // cleanmarks resets all validation state.
    cache.cleanmarks();
    check(!cache.check(srclen, offs, ll), "segment invalid after cleanmarks");

    // Cleanup generated cache files.
    for (auto &entry : std::filesystem::directory_iterator(tmp)) {
        if (entry.path().extension() == ".metacrc16")
            std::filesystem::remove(entry.path());
    }

    if (g_failures == 0) {
        std::cout << "test_vhmetablock_cache: all " << g_checks
                  << " checks passed" << std::endl;
        return 0;
    }

    std::cerr << "test_vhmetablock_cache: " << g_failures << " of " << g_checks
              << " checks failed" << std::endl;
    return 1;
}