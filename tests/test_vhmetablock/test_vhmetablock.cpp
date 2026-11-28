// Minimal self-contained test runner for BlockMetaLayersTable.
// No external dependencies: returns non-zero exit code on any failure.

#include "vhmetablock.hpp"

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
        data[i] = static_cast<uint8_t>((i * 31 + 7) & 0xFF);
    return data;
}

} // namespace

int main() {
    const std::string tmp = std::filesystem::temp_directory_path().string();

    auto data = make_data(128);
    const uint16_t blksize = static_cast<uint16_t>(data.size());

    BlockMetaLayersTable meta;
    check(meta.empty(), "new instance is empty");

    // First Prepare: generates the cache file on disk.
    check(meta.Prepare(data, tmp), "Prepare (generate) succeeds");
    check(!meta.empty(), "instance not empty after Prepare");

    // O(1) lookup returns a value for a valid layer/position.
    uint16_t c0 = meta.crc(64, 0, blksize);
    uint16_t c1 = meta.crc(64, 1, blksize);
    check(c0 != 0 || c1 != 0, "crc() returns computed values");
    check(c0 != c1, "crc() differs between positions");

    // Second instance loads the existing file (round-trip) and matches.
    BlockMetaLayersTable meta2;
    check(meta2.Prepare(data, tmp), "Prepare (load) succeeds");
    check(meta2.crc(64, 0, blksize) == c0, "loaded crc matches generated crc");
    check(meta2.crc(64, 1, blksize) == c1, "loaded crc matches (pos 1)");

    // Empty input is rejected.
    BlockMetaLayersTable meta3;
    std::vector<uint8_t> empty;
    check(!meta3.Prepare(empty, tmp), "Prepare rejects empty input");

    // Cleanup generated cache files.
    for (auto &entry : std::filesystem::directory_iterator(tmp)) {
        if (entry.path().extension() == ".metacrc16")
            std::filesystem::remove(entry.path());
    }

    if (g_failures == 0) {
        std::cout << "test_vhmetablock: all " << g_checks
                  << " checks passed" << std::endl;
        return 0;
    }

    std::cerr << "test_vhmetablock: " << g_failures << " of " << g_checks
              << " checks failed" << std::endl;
    return 1;
}