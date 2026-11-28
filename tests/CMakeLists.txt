cmake_minimum_required(VERSION 3.16)

# Root tests aggregator: one subproject per class.
enable_testing()

add_subdirectory(test_vhmetablock_crc16)
add_subdirectory(test_vhmetablock)
add_subdirectory(test_vhmetablock_cache)