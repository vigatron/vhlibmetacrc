/* ======================================================================================
 * Library       : vhlibmetacrc
 * Description   : PUSHK metablock hash calculation library
 * Revision      : 0.0.3
 * Source        : https://github.com/vigatron/vhlibmetacrc
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/vhmetablock.cpp
 * Content size  : 3491
 * Date / Time   : 28-11-2026 20:02:06
 * MD5           : cf9ccae19e6fb1cf0188c35e93e43250
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "vhmetablock.hpp"

#include <filesystem>
#include <iostream>
#include <fstream>

/**
 *
 */
BlockMetaLayersTable::BlockMetaLayersTable() : src_size(0), src_crcs(0)
{
}

/**
 *
 */
BlockMetaLayersTable::~BlockMetaLayersTable()
{
}

/**
 *
 */
bool BlockMetaLayersTable::empty()
{
    return arrtbl.empty();
}

/**
 *
 */
bool BlockMetaLayersTable::Prepare(const std::vector<uint8_t> &arr, const std::string & folder)
{

    if (arr.empty())
        return false;

    arrtbl.clear();

    // Source props
    src_size = arr.size();
    src_crcs = VHMetaBlockCRC16::calculate(arr.data(), arr.size());

    //
    std::string fname;
    
    if(folder.size()) {
        fname += folder + "/";
    }
    
    fname += getfname();

    // First start ? Generate
    if (!isfileexist(fname))
        return GenerateFile(fname, arr);

    // Load MetaBlock
    return InternalLoad(fname, arr);
}

/**
 *
 */
uint16_t BlockMetaLayersTable::crc(uint8_t ll, uint16_t pos, uint16_t blksize) const
{
    int offs = ll * blksize + pos;
    return arrtbl[offs];
}

/**
 *
 */
std::string BlockMetaLayersTable::getfname()
{
    return "metablock_" + strhex16(src_size) + "_" + strhex16(src_crcs) + ".metacrc16";
}

/**
 *
 */
int BlockMetaLayersTable::CalcFullTableSize(uint16_t blksize)
{
    return (64 + 1) * blksize * sizeof(uint16_t);
}

/**
 *
 */
bool BlockMetaLayersTable::isfileexist(std::string filename)
{
    if (!std::filesystem::exists(filename))
        return false;

    if (!std::filesystem::is_regular_file(filename))
        return false;

    return true;
}

/**
 *
 */
bool BlockMetaLayersTable::InternalLoad(std::string fname, const std::vector<uint8_t> &arr)
{
    tbl_crc_size = CalcFullTableSize(arr.size());

    // Check File Size
    if (std::filesystem::file_size(fname) != tbl_crc_size)
        return false;

    // TODO: Check CRC

    arrtbl.resize(tbl_crc_size);

    std::ifstream inFile(fname, std::ios::in | std::ios::binary);
    inFile.read((char *)arrtbl.data(), tbl_crc_size);
    bool status = inFile.good();
    inFile.close();
    return status;
}

/**
 *
 */
bool BlockMetaLayersTable::GenerateFile(std::string fname, const std::vector<uint8_t> &arr)
{

    tbl_crc_size = CalcFullTableSize(arr.size());
    arrtbl.resize(tbl_crc_size);
    arrtbl.assign(tbl_crc_size, 0);

    // Generate layers
    for (int d = 64; d > 4; d--)
    {
        size_t offs = d * arr.size();
        GenerateDim(d, arr, arrtbl.data() + offs);
    }

    return SaveResults(fname);
}

/**
 *
 */
bool BlockMetaLayersTable::SaveResults(std::string fname)
{
    std::ofstream outFile(fname, std::ios::out | std::ios::binary);
    if (!outFile.is_open())
        return false;

    outFile.write(reinterpret_cast<const char *>(arrtbl.data()), tbl_crc_size);
    outFile.close();

    std::cout << "File : " + fname + " created" << std::endl;

    return true;
}

/**
 *
 */
void BlockMetaLayersTable::GenerateDim(
    int d,
    const std::vector<uint8_t> &arr,
    uint16_t *pdst)
{
    for (int i = 0; i <= (src_size - d); i++)
    {
        pdst[i] = VHMetaBlockCRC16::calculate(arr.data() + i, d);
    }
}

/**
 *
 */
std::string BlockMetaLayersTable::strhex16(size_t v)
{
    char result[6] = {
        _szhex[(v >> 16) & 0xF],
        _szhex[(v >> 12) & 0xF],
        _szhex[(v >> 8) & 0xF],
        _szhex[(v >> 4) & 0xF],
        _szhex[(v >> 0) & 0xF],
        0};

    return std::string(result);
}

const char *BlockMetaLayersTable::_szhex = "0123456789ABCDEF";

/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhlibmetacrc
 * File             : src/vhmetablock.cpp
 * Revision         : 0.0.3
 * Content size     : 3491
 * Date / Time      : 28-11-2026 20:02:06
 * MD5              : cf9ccae19e6fb1cf0188c35e93e43250
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */