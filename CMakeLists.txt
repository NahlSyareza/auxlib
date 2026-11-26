cmake_minimum_required(VERSION 3.16)
project(le_fishe C)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(main main.c)

if(MSVC)
   target_compile_options(main PRIVATE
      /fsanitize=address
      /Oy-   
      /Zi    
   )

   target_link_options(main PRIVATE
      /DEBUG           
      /INCREMENTAL:NO  
   )
   
    set(UNIVERSAL_COLLAPSE "$ENV{USERPROFILE}/dev/bin")
    target_link_directories(main PRIVATE "${UNIVERSAL_COLLAPSE}/lib")
else()
    target_compile_options(main PRIVATE
        -fsanitize=address
        -fno-omit-frame-pointer
        -g
    )
    
    target_link_options(main PRIVATE
        -fsanitize=address
    )
    
    # MISSING LINKING FOR LINUX
endif()

target_link_libraries(main PRIVATE auxlib)
