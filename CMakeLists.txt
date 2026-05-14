cmake_minimum_required(VERSION 3.5)
project(QuickInstallApk)

set(CMAKE_CXX_STANDARD 17)

# Force MSVC to use UTF-8 encoding
if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(QuickInstallApkCore SHARED
    src/DllMain.cpp
    src/ShellExt.cpp
    src/ClassFactory.cpp
    src/Registry.cpp
    src/AdbHelper.cpp
    src/QuickInstallApkCore.def
)

target_link_libraries(QuickInstallApkCore
    shlwapi
    ole32
    oleaut32
    uuid
)

set_target_properties(QuickInstallApkCore PROPERTIES
    OUTPUT_NAME "QuickInstallApkCore"
    SUFFIX ".dll"
)

add_definitions(-DUNICODE -D_UNICODE)
