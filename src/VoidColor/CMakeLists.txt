set(SOURCES

    ColorEngine.cpp
)

# Windows needs the headers to be able to link against the meta object generated for the Q_OBJECT translations
if (WIN32)
    list(APPEND SOURCES
        ../VoidObjects/Preferences/Preferences.h
    )
endif()

add_library(
    VoidColor
    SHARED
    ${SOURCES}
)

target_include_directories(
    VoidColor
    PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(
    VoidColor
    PUBLIC
    VoidCore
    VoidObjects
)

target_link_libraries(
    VoidColor
    PRIVATE
    Qt::Core
    OpenColorIO::OpenColorIO
)

# export
target_compile_definitions(VoidColor PRIVATE VOID_LIB)
