file(GLOB_RECURSE serial_srcs CONFIGURE_DEPENDS include/*.hpp sources/*.cpp)

add_library(serial STATIC ${serial_srcs})

# 查找并链接 pthread 库
find_package(Threads REQUIRED)
target_link_libraries(serial Threads::Threads)


target_include_directories(serial PUBLIC include)
