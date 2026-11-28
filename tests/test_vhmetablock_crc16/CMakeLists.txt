cmake_minimum_required(VERSION 3.16)

add_executable(test_vhmetablock_crc16
    test_vhmetablock_crc16.cpp
)

target_link_libraries(test_vhmetablock_crc16 PRIVATE vhlib_metacrc)

add_test(NAME test_vhmetablock_crc16 COMMAND test_vhmetablock_crc16)