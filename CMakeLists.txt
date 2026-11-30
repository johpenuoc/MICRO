cmake_minimum_required(VERSION 3.26)
project(main C CXX)

add_executable(main)

#option(ENABLE_SANITIZERS "Enable ASan and UBSAN" ON)
#if(ENABLE_SANITIZERS)
#    if(MSVC)
#        target_compile_options(main PRIVATE 
#        /W4          # High warning level (catches many uninitialized vars)
#        /RTC1        # Runtime checks for uninitialized stack variables & stack corruption
#        /analyze     # Microsoft's deep static code analyzer
#    )
#    endif()
#endif()

target_sources(main
PRIVATE
    src/main.c
    coms/common.c
    src/syntax/scan.c
    src/syntax/parser.c
    src/syntax/compiler.c
    vpu/vpu.c
    src/err/rerr.c
    src/vm/driver.c
    src/vm/core/arena.c
    src/vm/core/register.c
    src/vm/vmcoms/vmcommon.c
)

target_include_directories(main PRIVATE
    .
    src
    coms
    vpu
    src/syntax
    src/err
    src/vm
    src/vm/core
    src/vm/vmcoms
)
