cmake_minimum_required(VERSION 3.28)

project(FisheyeCalib VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)

set(SOURCE_DIR ${PROJECT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)

file(GLOB SRC_FILES CONFIGURE_DEPENDS
    "${SOURCE_DIR}/*.cpp"
)

file(GLOB HDR_FILES CONFIGURE_DEPENDS
    "${INCLUDE_DIR}/*.hpp"
)

add_executable(FisheyeCalib
    ${SRC_FILES}
    ${HDR_FILES}
)

target_include_directories(FisheyeCalib
    PRIVATE
        ${INCLUDE_DIR}
        ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(FisheyeCalib
    PRIVATE
        ${OpenCV_LIBS}
)