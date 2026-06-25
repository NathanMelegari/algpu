cmake_minimum_required(VERSION 3.10)
project(ALGpu VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ============================================
# 1. MAIN LIBRARY
# ============================================
add_library(algpu STATIC src/algpu.c)
target_include_directories(algpu PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# ============================================
# 2. INSTALATION
# ============================================
install(TARGETS algpu
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)
install(DIRECTORY include/ DESTINATION include)

# ============================================
# 3. EXAMPLES
# ============================================
option(BUILD_EXAMPLES "Build example programs" ON)

if(BUILD_EXAMPLES)
    add_executable(arithmetic examples/arithmetic.c)
    target_link_libraries(arithmetic algpu)
    install(TARGETS arithmetic DESTINATION examples)
endif()
