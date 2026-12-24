set(SOURCES

    # Internal
    Internal/Error.cpp
    Internal/FontAtlas.cpp
    Internal/FontEngine.cpp
    Internal/RenderTypes.cpp

    # Core Renderer
    Renderer/Core.cpp

    # Render Layers
    Layers/BackgroundRenderLayer.cpp
    Layers/GhostStrokeRenderLayer.cpp
    Layers/GridRenderLayer.cpp
    Layers/ImageRenderLayer.cpp
    Layers/ImageComparisonRenderLayer.cpp
    Layers/StrokeRenderLayer.cpp
    Layers/SwipeRenderLayer.cpp
    Layers/TextRenderLayer.cpp
    Layers/ViewerGuideRenderLayer.cpp

    # Shader Programs
    Programs/BackgroundShaderProgram.cpp
    Programs/ImageShaderProgram.cpp
    Programs/ImageComparisonShaderProgram.cpp
    Programs/ShaderProgram.cpp
    Programs/StrokeShaderProgram.cpp
    Programs/SwiperShaderProgram.cpp
    Programs/TextShaderProgram.cpp
    Programs/TextboxShaderProgram.cpp
    Programs/ViewerGuideShaderProgram.cpp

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
    OpenGL::GL
    glm::glm
    GLEW::GLEW
    Freetype::Freetype
)

target_compile_definitions(VoidRenderCore PRIVATE VOID_LIB)
