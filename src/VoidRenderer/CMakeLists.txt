# Build Render Library
set(SOURCES
    Renderer.h
    Renderer.cpp
    RendererLogger.cpp
    RendererStatus.cpp
    VoidRenderer.h
    VoidRenderer.cpp
)

# Windows needs the headers to be able to link against the meta object generated for the Q_OBJECT translations
if (WIN32)
    list(APPEND SOURCES
        ../VoidObjects/Preferences/Preferences.h
    )
endif()

add_library(
    VoidRenderer
    SHARED
    ${SOURCES}
)

target_include_directories(
    VoidRenderer
    PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    ${FREETYPE_INCLUDE_DIRS}
)

target_link_libraries(
    VoidRenderer
    PUBLIC
    VoidCore
    VoidObjects
    VoidRenderCore
)

target_link_libraries(
    VoidRenderer
    PRIVATE
    Qt::Widgets
    Qt::Core
    OpenGL::GL
    glm::glm
    GLEW::GLEW
    # Freetype::Freetype
    # OpenColorIO::OpenColorIO
)

# Qt6 needs OpenGLWidgets be included/linked separately
if (QT_MAJOR_VERSION EQUAL 6)
    target_link_libraries(VoidRenderer PRIVATE Qt::OpenGLWidgets)
endif()

# Mac for some reason needs this explicitly
# TODO: Check if we can statically link OCIO to VoidCore?
if (APPLE)
    target_link_libraries(VoidRenderer PRIVATE OpenColorIO::OpenColorIO)
endif()

# Export symbols for windows
target_compile_definitions(VoidRenderer PRIVATE VOID_LIB)
