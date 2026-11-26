cmake_minimum_required(VERSION 3.16)
project(auxlib C)

set(UNIVERSAL_COLLAPSE "$ENV{USERPROFILE}/dev/bin")

foreach(CONFIG_TYPE Debug Release RelWithDebInfo MiniSizeRel)
    string(TOUPPER "${CONFIG_TYPE}" CONFIG_UPPER)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${UNIVERSAL_COLLAPSE}")
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${UNIVERSAL_COLLAPSE}/lib")
endforeach()

add_library(auxlib SHARED auxlib.c)

target_include_directories(auxlib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

# target_compile_options(auxlib PRIVATE AUXLIB_EXPORTS)

if(MSVC)
    target_compile_options(auxlib PRIVATE /O2 /W4)
else()
    target_compile_options(auxlib PRIVATE -O2 -Wall -Wextra)
endif()
