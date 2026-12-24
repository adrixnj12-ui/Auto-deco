cmake_minimum_required(VERSION 3.15)
project(AutoDecoAIMod VERSION 1.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

set(SOURCES
    Main.cpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    AUTODECO_BUILD_SHARED
    EXPORT_MOD_API
)

message(STATUS "Configurado exitosamente: ${PROJECT_NAME} v${PROJECT_VERSION}")
