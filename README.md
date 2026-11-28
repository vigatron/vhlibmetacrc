# vhlibmetacrc — PUSHK Metablock Hash Calculation Library

[![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://isocpp.org/)
[![Version](https://img.shields.io/badge/Version-0.0.3-green.svg)](https://github.com/vigatron/vhlibmetacrc)
[![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C.svg)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](./LICENSE)
[![Author](https://img.shields.io/badge/Author-V01G04A81-lightgrey.svg)](https://github.com/vigatron)
[![Date](https://img.shields.io/badge/Date-2026-orange.svg)](https://github.com/vigatron/vhlibmetacrc)

**vhlibmetacrc** is a lightweight C++ library designed for fast and efficient hash (CRC-16) calculation and validation of data metablocks. It features compile-time lookup table generation, automated disk-based caching of precomputed hash tables, and O(1) metadata validation.

---

## Library Metadata

* **Repository:** https://github.com/vigatron/vhlibmetacrc
* **Revision:** `0.0.3`
* **Main Headers:** `src/vhmetablock.hpp`, `src/vhmetablock_cache.hpp`, `src/vhmetablock_crc16.hpp`
* **Author:** Viktor Glebov (`V01G04A81`)
* **Copyright:** © 2026 Viktor Glebov
* **License:** MIT

---

## External Dependencies

**No external libraries or dependencies are used.** The project is self-contained and relies only on the C++17 Standard Library (STL).

---

## Key Features

* **Compile-Time CRC-16 Table:** The `VHMetaBlockCRC16` class generates its 256-entry lookup table at compile-time using `constexpr`, ensuring zero initialization overhead and maximum runtime performance.
* **Automated Hash Caching:** The `BlockMetaLayersTable` class automatically generates and saves precomputed CRC-16 tables for various block lengths (from 64 down to 5 bytes) to disk (`.metacrc16` files), eliminating redundant calculations on subsequent runs.
* **O(1) Validation:** The `BlockMetaCache` class provides ultra-fast validation checks using a fixed-size index array (`sidx`), allowing instant verification of whether a specific metablock segment has been processed.
* **Configurable:** Cache behavior can be completely bypassed at compile-time using the `CFG_DISABLE_CRC_CACHE` macro.

---

## Core Components

The library is divided into three main logical units:

* **VHMetaBlockCRC16:** The foundational CRC-16 engine. Provides fast, table-based calculation for arbitrary byte arrays.
* **BlockMetaLayersTable:** Manages the lifecycle of metablock metadata. It calculates the source block CRC, determines the cache file path, and handles loading/generating the multi-length CRC table.
* **BlockMetaCache:** A high-level caching facade. It wraps `BlockMetaLayersTable` and provides `check()` and `mark()` methods to track the validation state of specific block segments (defined by length, offset, and level).

---

## API Reference

### VHMetaBlockCRC16
| Method | Description |
|--------|-------------|
| `generate_table()` | `constexpr` function that generates the 256-element CRC-16 lookup table at compile time. |
| `calculate(const uint8_t* data, size_t len, uint16_t initial = 0xFFFF)` | Fast table-based CRC-16 calculation for a given data buffer. |

### BlockMetaLayersTable
| Method | Description |
|--------|-------------|
| `empty()` | Returns `true` if no metadata table has been prepared yet. |
| `Prepare(const std::vector<uint8_t>& arr, const std::string& folder)` | Initializes metadata, calculates source CRC, and either loads or generates the cache file in `folder`. |
| `crc(uint8_t ll, uint16_t pos, uint16_t blksize) const` | Retrieves the precomputed CRC-16 value for a specific level (`ll`), position, and block size. |

### BlockMetaCache
| Method | Description |
|--------|-------------|
| `empty()` | Returns `true` if the underlying metadata table is empty. |
| `init(const std::vector<uint8_t>& arr, const std::string& folderfs)` | Initializes the cache and generates/loads metadata for the source block. |
| `val(uint16_t srclen, uint16_t offs, uint8_t ll)` | Returns the precomputed CRC-16 value for the given segment. |
| `check(uint16_t srclen, uint16_t offs, uint8_t ll) const` | Returns `true` if the specific segment CRC has been previously marked as valid. |
| `mark(uint16_t srclen, uint16_t offs, uint8_t ll)` | Marks the specific segment CRC as valid in the internal `sidx` array. |
| `cleanmarks()` | Resets all validation marks in the `sidx` array. |

---

## Basic Usage Examples

### Initialization and Validation

```cpp
#include "vhmetablock_cache.hpp"
#include <iostream>
#include <vector>

int main() {
    // Sample data block (must be large enough for the chosen layer)
    std::vector<uint8_t> data(128);
    for (size_t i = 0; i < data.size(); ++i)
        data[i] = static_cast<uint8_t>(i & 0xFF);

    // Folder for the generated .metacrc16 cache file ("" = current dir)
    std::string folder = "";

    // Initialize the cache
    BlockMetaCache cache;
    if (!cache.init(data, folder)) {
        std::cerr << "Failed to initialize BlockMetaCache" << std::endl;
        return 1;
    }

    uint16_t srclen = static_cast<uint16_t>(data.size());
    uint16_t offs = 0;
    uint8_t ll = 64; // layer / block length descriptor (5..64)

    // Check if this specific metablock segment was already processed
    if (cache.check(srclen, offs, ll)) {
        std::cout << "Segment already validated (cached)." << std::endl;
    } else {
        std::cout << "Segment not cached. Processing and marking..." << std::endl;
        // ... perform actual processing ...
        cache.mark(srclen, offs, ll);
    }

    return 0;
}
```



---

## Data Format Specification

### Cache File Naming
The library automatically generates a unique filename for the precomputed hash table based on the source block's size and its overall CRC-16:
`metablock_<srcfile_size_hex>_<srcfile_crc_hex>.metacrc16`

### Cache File Structure
* **Size:** `(64 + 1) * blksize * sizeof(uint16_t)` bytes.
* **Content:** A flat binary array of `uint16_t` values. It stores precomputed CRC-16 hashes for block lengths `d` ranging from 64 down to 5, for every possible offset in the source block. This allows O(1) lookup during validation.

---

## Integration & Requirements

### Requirements
* C++17 or higher (required for `constexpr` std::array and `<filesystem>`).
* Standard C++ Library (STL) with `<filesystem>` support.
* Linking with the standard filesystem library may be required on some compilers (e.g., `-lstdc++fs` on older GCC versions).

### Configuration
* **CFG_DISABLE_CRC_CACHE:** Define this macro to `1` to bypass all cache checks and force `check()` to always return `true`. Useful for debugging or environments without filesystem access.

```cpp
#define CFG_DISABLE_CRC_CACHE 1
#include "vhmetablock_cache.hpp"
```

### License
This project is licensed under the MIT License — see the source headers or the LICENSE file for details.

Copyright (c) 2026 Viktor Glebov / V01G04A81
