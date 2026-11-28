// Minimal self-contained test runner for VHMetaBlockCRC16.
// No external dependencies: returns non-zero exit code on any failure.

#include "vhmetablock_crc16.hpp"

#include <cstdint>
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

} // namespace

int main() {
    // Reference value: CRC-16/CCITT-FALSE of "123456789" == 0x29B1.
    const std::string ref = "123456789";
    uint16_t crc = VHMetaBlockCRC16::calculate(
        reinterpret_cast<const uint8_t *>(ref.data()), ref.size());
    check(crc == 0x29B1, "CRC-16/CCITT-FALSE of \"123456789\" == 0x29B1");

    // Empty buffer with default initial value returns the initial value.
    check(VHMetaBlockCRC16::calculate(nullptr, 0) == 0xFFFF,
          "empty buffer returns initial 0xFFFF");

    // Explicit initial value is honored on an empty buffer.
    check(VHMetaBlockCRC16::calculate(nullptr, 0, 0x1234) == 0x1234,
          "empty buffer honors explicit initial value");

    // Single byte 0x00 over initial 0x0000 stays 0x0000.
    const uint8_t zero = 0x00;
    check(VHMetaBlockCRC16::calculate(&zero, 1, 0x0000) == 0x0000,
          "single 0x00 byte over 0x0000 == 0x0000");

    if (g_failures == 0) {
        std::cout << "test_vhmetablock_crc16: all " << g_checks
                  << " checks passed" << std::endl;
        return 0;
    }

    std::cerr << "test_vhmetablock_crc16: " << g_failures << " of " << g_checks
              << " checks failed" << std::endl;
    return 1;
}