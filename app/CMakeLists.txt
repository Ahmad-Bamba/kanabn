add_executable(kanabn_app main.cpp)
set_target_properties(kanabn_app PROPERTIES CXX_MODULE_STD 1)
target_link_libraries(kanabn_app PRIVATE kanabn)