/* ======================================================================================
 * Library       : vhlibmetacrc
 * Description   : PUSHK metablock hash calculation library
 * Revision      : 0.0.3
 * Source        : https://github.com/vigatron/vhlibmetacrc
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/vhmetablock_cache.cpp
 * Content size  : 969
 * Date / Time   : 28-11-2026 20:02:06
 * MD5           : ef25cdf91ff52bb7a3df07d23ac85631
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "vhmetablock_cache.hpp"


/**
 * 
 */
BlockMetaCache::BlockMetaCache() {
}

/**
 * 
 */
BlockMetaCache::~BlockMetaCache() {
}

/**
 * 
 */
bool BlockMetaCache::empty() {
    return blkmeta.empty();
}

/**
 * 
 */
void BlockMetaCache::cleanmarks() {
    sidx.fill(0);
}

/**
 * 
 */
uint16_t BlockMetaCache::val(uint16_t srclen, uint16_t offs, uint8_t ll) {
    return blkmeta.crc(ll, offs, srclen);
}

/**
 * 
 */
bool BlockMetaCache::init(const std::vector<uint8_t> &arr, const std::string & folderfs) {
    cleanmarks();
    return blkmeta.Prepare(arr, folderfs);
}

/**
 * 
 */
bool BlockMetaCache::check(uint16_t srclen, uint16_t offs, uint8_t ll) const {

#if CFG_DISABLE_CRC_CACHE != 0
    return 1;
#else
    uint16_t crcval = blkmeta.crc(ll, offs, srclen);
    return sidx[crcval];
#endif
}

/**
 * 
 */
void BlockMetaCache::mark(uint16_t srclen, uint16_t offs, uint8_t ll) {
    uint16_t crcval = blkmeta.crc(ll, offs, srclen);
    sidx[crcval] = 1;
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhlibmetacrc
 * File             : src/vhmetablock_cache.cpp
 * Revision         : 0.0.3
 * Content size     : 969
 * Date / Time      : 28-11-2026 20:02:06
 * MD5              : ef25cdf91ff52bb7a3df07d23ac85631
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */