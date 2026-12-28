// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* GLEW */
#include <GL/glew.h>

/* GLM */
#include <glm/gtc/type_ptr.hpp>

/* Internal */
#include "ImageComparisonRenderLayer.h"

VOID_NAMESPACE_OPEN

ImageComparisonRenderLayer::ImageComparisonRenderLayer()
    : m_RenderMatrix(nullptr)
    , m_Exposure(0.f)
    , m_Gamma(1.f)
    , m_Gain(1.f)
    , m_ChannelMode(5) /* RGBA */
    , m_BlendMode(0)
    , m_ComparisonMode(0)
    , m_SwipeX(0.5f)
    , m_PeelFactor(0.5f)
    , m_VAO(0)
    , m_VBO(0)
    , m_IBO(0)
    , m_PBOIndexA(0)
    , m_PBOIndexB(0)
    , m_TextureA(0)
    , m_TextureB(0)
{
}

ImageComparisonRenderLayer::~ImageComparisonRenderLayer()
{
    glDeleteTextures(1, &m_TextureA);
    glDeleteTextures(1, &m_TextureB);
}

void ImageComparisonRenderLayer::Reset()
{
    m_BufferDesc[0].Reset();
    m_BufferDesc[1].Reset();
}

void ImageComparisonRenderLayer::Initialize(Renderer::RenderMatrix* rm)
{
    Reset();
    m_RenderMatrix = rm;

    m_Shader.Initialize();
    SetupBuffers();

    m_Uniforms.projection[0]    = m_Shader.UniformLocation(Shader::u_projection_a);
    m_Uniforms.texture[0]       = m_Shader.UniformLocation(Shader::u_texture_a);
    m_Uniforms.texture[1]       = m_Shader.UniformLocation(Shader::u_texture_b);
    m_Uniforms.exposure         = m_Shader.UniformLocation(Shader::u_exposure);
    m_Uniforms.gamma            = m_Shader.UniformLocation(Shader::u_gamma);
    m_Uniforms.gain             = m_Shader.UniformLocation(Shader::u_gain);
    m_Uniforms.channels         = m_Shader.UniformLocation(Shader::u_channel_mode);
    m_Uniforms.comparison       = m_Shader.UniformLocation(Shader::u_comparison_mode);
    m_Uniforms.blending         = m_Shader.UniformLocation(Shader::u_blend_mode);
    m_Uniforms.swiper           = m_Shader.UniformLocation(Shader::u_swipe_x);
    m_Uniforms.peel             = m_Shader.UniformLocation(Shader::u_peel_factor);
    m_Uniforms.texmode          = m_Shader.UniformLocation(Shader::u_tex_mode);

    glGenTextures(1, &m_TextureA);
    glGenTextures(1, &m_TextureB);
}

void ImageComparisonRenderLayer::InitTextureA(const FloatImage& image)
{
    glTexImage2D(GL_TEXTURE_2D, 0, image->format, image->width, image->height, 0, image->pixfmt, image->type, nullptr);
    if (m_BufferDesc[0].size != image->Size())
    {
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs_A[0]);
        glBufferData(GL_PIXEL_UNPACK_BUFFER, image->Size(), nullptr, GL_STREAM_DRAW);
    
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs_A[1]);
        glBufferData(GL_PIXEL_UNPACK_BUFFER, image->Size(), nullptr, GL_STREAM_DRAW);
    }

    m_BufferDesc[0].format     = image->format;
    m_BufferDesc[0].pixformat  = image->pixfmt;
    m_BufferDesc[0].size       = image->Size();
}

void ImageComparisonRenderLayer::InitTextureB(const FloatImage& image)
{
    glTexImage2D(GL_TEXTURE_2D, 0, image->format, image->width, image->height, 0, image->pixfmt, image->type, nullptr);
    if (m_BufferDesc[1].size != image->Size())
    {
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs_B[0]);
        glBufferData(GL_PIXEL_UNPACK_BUFFER, image->Size(), nullptr, GL_STREAM_DRAW);
    
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs_B[1]);
        glBufferData(GL_PIXEL_UNPACK_BUFFER, image->Size(), nullptr, GL_STREAM_DRAW);
    }

    m_BufferDesc[1].format     = image->format;
    m_BufferDesc[1].pixformat  = image->pixfmt;
    m_BufferDesc[1].size       = image->Size();
}

void ImageComparisonRenderLayer::SetImageA(const FloatImage& image)
{
    if (!image)
        return;

    // Bind the Generated texture for Render
    glBindTexture(GL_TEXTURE_2D, m_TextureA);
    if (!m_BufferDesc[0].IsSameAs(image))
        InitTextureA(image);

    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs_A[m_PBOIndexA]);
    m_PBOIndexA = (m_PBOIndexA + 1) % 2;

    if (void* iptr = glMapBuffer(GL_PIXEL_UNPACK_BUFFER, GL_WRITE_ONLY))
    {
        memcpy(iptr, image->Pixels(), image->Size());
        glUnmapBuffer(GL_PIXEL_UNPACK_BUFFER);
    }

    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, image->width, image->height, image->pixfmt, image->type, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
}

void ImageComparisonRenderLayer::SetImageB(const FloatImage& image)
{
    if (!image)
        return;

    // Bind the Generated texture for Render
    glBindTexture(GL_TEXTURE_2D, m_TextureB);
    if (!m_BufferDesc[1].IsSameAs(image))
        InitTextureB(image);

    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs_B[m_PBOIndexB]);
    m_PBOIndexB = (m_PBOIndexB + 1) % 2;

    if (void* iptr = glMapBuffer(GL_PIXEL_UNPACK_BUFFER, GL_WRITE_ONLY))
    {
        memcpy(iptr, image->Pixels(), image->Size());
        glUnmapBuffer(GL_PIXEL_UNPACK_BUFFER);
    }

    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, image->width, image->height, image->pixfmt, image->type, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
}

void ImageComparisonRenderLayer::Render()
{
    // std::memcpy(m_Projections, rm.projections, sizeof(glm::mat4) * 2);
    // std::memcpy(m_Inversions, rm.inversions, sizeof(glm::mat4) * 2);
    // m_Resolution = rm.viewRes;

    if (PreDraw())
        Draw();

    PostDraw();
}

void ImageComparisonRenderLayer::ReinitShaderProgram()
{
    m_Shader.Reinitialize();

    m_Uniforms.projection[0]    = m_Shader.UniformLocation(Shader::u_projection_a);
    m_Uniforms.texture[0]       = m_Shader.UniformLocation(Shader::u_texture_a);
    m_Uniforms.texture[1]       = m_Shader.UniformLocation(Shader::u_texture_b);
    m_Uniforms.exposure         = m_Shader.UniformLocation(Shader::u_exposure);
    m_Uniforms.gamma            = m_Shader.UniformLocation(Shader::u_gamma);
    m_Uniforms.gain             = m_Shader.UniformLocation(Shader::u_gain);
    m_Uniforms.channels         = m_Shader.UniformLocation(Shader::u_channel_mode);
    m_Uniforms.comparison       = m_Shader.UniformLocation(Shader::u_comparison_mode);
    m_Uniforms.blending         = m_Shader.UniformLocation(Shader::u_blend_mode);
    m_Uniforms.swiper           = m_Shader.UniformLocation(Shader::u_swipe_x);
    m_Uniforms.peel             = m_Shader.UniformLocation(Shader::u_peel_factor);
    m_Uniforms.texmode          = m_Shader.UniformLocation(Shader::u_tex_mode);
}

void ImageComparisonRenderLayer::SetupBuffers()
{
    /**
     * Quad vertices with texture coords
     * Create Vertex Attrib Object and Vertex Buffer Objects
     */
    float vertices[16] = {
        // Positions  // Texture Coords
        -1.f, -1.f,  0.f,  1.f,
         1.f, -1.f,  1.f,  1.f,
         1.f,  1.f,  1.f,  0.f,
        -1.f,  1.f,  0.f,  0.f,
    };

    /**
     * Index/Element Buffer indices
     * Tells GL how to draw the triangles
     */
    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    /**
     * Generate the vertex array object names
     * Generate 1 array
     */
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_IBO);
    glBindVertexArray(m_VAO);

    /* Bind Buffers */
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    /* Setup Vertex Attribs */
    /* Layout location 0 */
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    /* Layout location 1 */
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    /* Pixel Buffer Objects */
    glGenBuffers(2, m_PBOs_A);
    glGenBuffers(2, m_PBOs_B);

    /* Unbind */
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    glBindVertexArray(0);
}

bool ImageComparisonRenderLayer::PreDraw()
{
    m_Shader.Bind();

    // Bind the Vertex Array
    glBindVertexArray(m_VAO);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    return (bool)m_RenderMatrix;
}

void ImageComparisonRenderLayer::Draw()
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_TextureA);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_TextureB);

    m_Shader.SetUniform(m_Uniforms.texture[0], 0);
    m_Shader.SetUniform(m_Uniforms.texture[1], 1);

    // Update the viewer properties to the shader
    m_Shader.SetUniform(m_Uniforms.exposure, m_Exposure);
    m_Shader.SetUniform(m_Uniforms.gamma, m_Gamma);
    m_Shader.SetUniform(m_Uniforms.gain, m_Gain);

    m_Shader.SetUniform(m_Uniforms.channels, m_ChannelMode);

    // Comparison
    m_Shader.SetUniform(m_Uniforms.comparison, m_ComparisonMode);
    m_Shader.SetUniform(m_Uniforms.blending, m_BlendMode);

    // m_Shader.SetUniform(m_Uniforms.swiper, m_SwipeX);
    m_Shader.SetUniform(m_Uniforms.peel, m_PeelFactor);


    /// Texture A
    m_Shader.SetUniform(m_Uniforms.projection[0], 1, false, m_RenderMatrix->projections[0]);
    m_Shader.SetUniform(m_Uniforms.texmode, 0);
    m_Shader.SetUniform(m_Uniforms.swiper, NormalizedSwipex(m_RenderMatrix->inversions[0], m_RenderMatrix->viewRes.x));

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    /// Texture B
    m_Shader.SetUniform(m_Uniforms.projection[0], 1, false, m_RenderMatrix->projections[1]);
    m_Shader.SetUniform(m_Uniforms.texmode, 1);
    m_Shader.SetUniform(m_Uniforms.swiper, NormalizedSwipex(m_RenderMatrix->inversions[1], m_RenderMatrix->viewRes.x));

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void ImageComparisonRenderLayer::PostDraw()
{
    // Cleanup
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
    m_Shader.Release();
}

float ImageComparisonRenderLayer::NormalizedSwipex(const glm::mat4& inverse, float width) const
{
    const float ndx = ((m_SwipeX / float(width)) * 2.f) - 1.f;
    glm::vec4 worldCoord = inverse * glm::vec4(ndx, 0.f, 0.f, 1.f);

    // UV
    return (worldCoord.x / worldCoord.w + 1.f) * 0.5f;
}

VOID_NAMESPACE_CLOSE
