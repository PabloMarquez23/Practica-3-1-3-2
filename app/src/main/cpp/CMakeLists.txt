cmake_minimum_required(VERSION 3.10)
project(practica3)

# Ruta a los encabezados de OpenCV
set(OPENCV_PATH "/home/pablomar/AndroidStudioProjects/Practica3/opencv")
include_directories(${OPENCV_PATH}/native/jni/include)

add_library(practica3 SHARED native-lib.cpp)

# OpenCV .so por ABI
add_library(opencv_java4 SHARED IMPORTED)
set_target_properties(opencv_java4 PROPERTIES
        IMPORTED_LOCATION
        "${CMAKE_SOURCE_DIR}/../jniLibs/${ANDROID_ABI}/libopencv_java4.so"
)

target_link_libraries(practica3
        opencv_java4
        android
        log
)