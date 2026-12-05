set(SOURCES

    # Internal
    Internal/Error.cpp
    Internal/FontAtlas.cpp
    Internal/FontEngine.cpp
    Internal/RenderTypes.cpp

    # Render Layers
    Layers/GridRenderLayer.cpp
    Layers/ImageRenderLayer.cpp
    Layers/ImageComparisonRenderLayer.cpp
    Layers/StrokeRenderLayer.cpp
    Layers/SwipeRenderLayer.cpp
    Layers/TextRenderLayer.cpp

    # Shader Programs
    Programs/ShaderProgram.cpp
    Programs/ImageShaderProgram.cpp
    Programs/ImageComparisonShaderProgram.cpp
    Programs/StrokeShaderProgram.cpp
    Programs/SwiperShaderProgram.cpp
    Programs/TextShaderProgram.cpp
    Programs/TextboxShaderProgram.cpp
)

add_library(
    VoidRenderCore
    SHARED
    ${SOURCES}
)

target_include_directories(
    VoidRenderCore
    PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    ${FREETYPE_INCLUDE_DIRS}
)

target_link_libraries(
    VoidRenderCore
    PUBLIC
    VoidCore
)

target_link_libraries(
    VoidRenderCore
    PRIVATE
    Qt::Core
    Qt::Widgets
    OpenGL::GL
    glm::glm
    GLEW::GLEW
    Freetype::Freetype
)

# Qt6 needs OpenGLWidgets be included/linked separately
if (QT_MAJOR_VERSION EQUAL 6)
    target_link_libraries(VoidRenderCore PRIVATE Qt::OpenGLWidgets)
endif()

target_compile_definitions(VoidRenderCore PRIVATE VOID_LIB)
