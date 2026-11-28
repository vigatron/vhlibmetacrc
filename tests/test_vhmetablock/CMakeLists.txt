cmake_minimum_required(VERSION 3.16)

add_executable(test_vhmetablock
    test_vhmetablock.cpp
)

target_link_libraries(test_vhmetablock PRIVATE vhlib_metacrc)

add_test(NAME test_vhmetablock COMMAND test_vhmetablock)