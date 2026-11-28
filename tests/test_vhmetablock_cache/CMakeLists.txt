cmake_minimum_required(VERSION 3.16)

add_executable(test_vhmetablock_cache
    test_vhmetablock_cache.cpp
)

target_link_libraries(test_vhmetablock_cache PRIVATE vhlib_metacrc)

add_test(NAME test_vhmetablock_cache COMMAND test_vhmetablock_cache)