cmake_minimum_required(VERSION 3.20)

project(AuroraSimulator
    VERSION 1.0
    LANGUAGES C
)

#C standard
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(SOURCES
main.c
src/core/image_io.c
src/core/images.c
src/core/random.c
src/core/auroraAnalysis.c
src/core/imageFilters.c
src/core/auroraFeatures.c

)

set(HEADERS
src/core/image_io.h
src/core/images.h
src/core/random.h
src/core/auroraAnalysis.h
src/core/imageFilters.h
src/core/auroraFeatures.h


)

#Executable
add_executable(AuroraSimulator
    ${SOURCES}
    ${HEADERS}
   
    
)

#Include directories
target_include_directories(AuroraSimulator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/external
)

target_compile_definitions(AuroraSimulator PRIVATE
    ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"
    SRC_DIR="${CMAKE_SOURCE_DIR}/src/"
    DATA_DIR="${CMAKE_SOURCE_DIR}/data/"
)

#MSVC-specific compiler options
if(MSVC)
    target_compile_options(AuroraSimulator PRIVATE
        /W4
        /WX
    )
endif()