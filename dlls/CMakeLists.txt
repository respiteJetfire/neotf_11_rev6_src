set(NTF_SOURCES
    dll.cpp
    engine.cpp
    h_export.cpp
    hlsdk_compat.cpp
    meta_api.cpp
    linkfunc.cpp
    neotf.cpp
    util.cpp
)

add_library(ntf SHARED ${NTF_SOURCES})

set_target_properties(ntf PROPERTIES
    OUTPUT_NAME "ntf"
    WINDOWS_EXPORT_ALL_SYMBOLS OFF
    MSVC_RUNTIME_LIBRARY "MultiThreaded"
)

target_include_directories(ntf
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/..
        ${CMAKE_CURRENT_SOURCE_DIR}/../engine
        ${CMAKE_CURRENT_SOURCE_DIR}/../common
        ${CMAKE_CURRENT_SOURCE_DIR}/../pm_shared
)

target_compile_definitions(ntf
    PRIVATE
        WIN32
        _WINDOWS
        WINVER=0x0400
    _WIN32_WINNT=0x0400
    NOMINMAX
    _CRT_SECURE_NO_WARNINGS
)

target_compile_features(ntf PRIVATE cxx_std_14)

if(MSVC)
    target_compile_options(ntf PRIVATE /W3 /O2)
    set(NTF_DEF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/ntf.def")
    string(REPLACE "/" "\\" NTF_DEF_PATH_NATIVE "${NTF_DEF_PATH}")
    target_link_options(ntf PRIVATE "/DEF:${NTF_DEF_PATH_NATIVE}")
endif()

target_link_libraries(ntf
    PRIVATE
        kernel32
        user32
        gdi32
        winspool
        comdlg32
        advapi32
        shell32
        ole32
        oleaut32
        uuid
        odbc32
        odbccp32
)
