cmake_minimum_required(VERSION 3.10)
project(bitmap_processor)

# Nájdenie JNI hlavičkových súborov
find_package(JNI REQUIRED)
if (NOT JNI_FOUND)
    message(FATAL_ERROR "Could not find JNI")
endif()

# Pridanie zdieľanej knižnice
add_library(
        bitmap_processor       # Názov knižnice (System.loadLibrary to použije)
        SHARED                 # Typ knižnice
        bitmap_processor.cpp)  # Zdrojový súbor

# Pripojenie JNI hlavičkových súborov
target_include_directories(bitmap_processor PUBLIC ${JNI_INCLUDE_DIRS})
