/* ======================================================================================
 * Library       : vhlibmetacrc
 * Description   : PUSHK metablock hash calculation library
 * Revision      : 0.0.3
 * Source        : https://github.com/vigatron/vhlibmetacrc
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/vhmetablock.hpp
 * Content size  : 1078
 * Date / Time   : 28-11-2026 20:02:06
 * MD5           : 9429caf6c0ad6c10fe89191a2ab818d1
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <array>
#include <cstdint>
#include <string>

#include "vhmetablock_crc16.hpp"

class BlockMetaLayersTable {

  public:
    //
    BlockMetaLayersTable();

    //
    ~BlockMetaLayersTable();

    //
    bool empty();

    //
    bool Prepare(const std::vector<uint8_t> & arr, const std::string & folder);

    //
    uint16_t crc(uint8_t ll, uint16_t pos, uint16_t blksize) const;

private:
    //
    uint16_t src_size;

    //
    uint16_t src_crcs;

    //
    std::vector<uint16_t> arrtbl;

    //
    int tbl_crc_size;

    //
    std::string getfname();

    //
    int CalcFullTableSize(uint16_t blksize);

    //
    bool isfileexist(std::string filename);

    //
    bool InternalLoad(std::string fname, const std::vector<uint8_t> &arr);

    //
    bool GenerateFile(std::string fname, const std::vector<uint8_t> & arr);

    //
    bool SaveResults(std::string fname);

    //
    void GenerateDim(int d, const std::vector<uint8_t> & arr, uint16_t *pdst);

    //
    static const char *_szhex;

    //
    std::string strhex16(size_t v);

};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhlibmetacrc
 * File             : src/vhmetablock.hpp
 * Revision         : 0.0.3
 * Content size     : 1078
 * Date / Time      : 28-11-2026 20:02:06
 * MD5              : 9429caf6c0ad6c10fe89191a2ab818d1
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */