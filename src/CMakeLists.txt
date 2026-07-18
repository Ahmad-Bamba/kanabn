add_library(kanabn)

target_sources(kanabn PRIVATE model/model.cpp
    shared/data.cpp)

target_sources(kanabn PRIVATE
    FILE_SET kanabn_lib_modules
    TYPE CXX_MODULES
    FILES
        kanabn.cppm
        model/model.cppm
        shared/data.cppm)

set_target_properties(kanabn PROPERTIES CXX_MODULE_STD 1)
