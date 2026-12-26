// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* GLEW */
#include <GL/glew.h>

/* GLM */
#include <glm/gtc/type_ptr.hpp>

/* Internal */
#include "ImageRenderLayer.h"

VOID_NAMESPACE_OPEN

ImageRenderLayer::ImageRenderLayer()
    : m_Exposure(0.f)
    , m_Gamma(1.f)
    , m_Gain(1.f)
    , m_ChannelMode(5) /* RGBA */
    , m_VAO(0)
    , m_VBO(0)
    , m_IBO(0)
    , m_PBOIndex(0)
    , m_Texture(0)
{
}

ImageRenderLayer::~ImageRenderLayer()
{
    glDeleteTextures(1, &m_Texture);
}

void ImageRenderLayer::Reset()
{
    m_BufferDesc.Reset();
}

void ImageRenderLayer::Initialize()
{
    Reset();

    m_Shader.Initialize();
    SetupBuffers();

    m_Uniforms.projection[0]    = m_Shader.UniformLocation(Shader::u_mvp);
    m_Uniforms.texture[0]       = m_Shader.UniformLocation(Shader::u_texture_a);
    m_Uniforms.exposure         = m_Shader.UniformLocation(Shader::u_exposure);
    m_Uniforms.gamma            = m_Shader.UniformLocation(Shader::u_gamma);
    m_Uniforms.gain             = m_Shader.UniformLocation(Shader::u_gain);
    m_Uniforms.channels         = m_Shader.UniformLocation(Shader::u_channel_mode);

    glGenTextures(1, &m_Texture);
}

void ImageRenderLayer::ReinitBuffer(const FloatImage& image)
{
    // Init with no image
    glTexImage2D(GL_TEXTURE_2D, 0, image->format, image->width, image->height, 0, image->pixfmt, image->type, nullptr);

    if (m_BufferDesc.size != image->Size())
    {
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs[0]);
        glBufferData(GL_PIXEL_UNPACK_BUFFER, image->Size(), nullptr, GL_STREAM_DRAW);
    
        glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs[1]);
        glBufferData(GL_PIXEL_UNPACK_BUFFER, image->Size(), nullptr, GL_STREAM_DRAW);
    }

    m_BufferDesc.format     = image->format;
    m_BufferDesc.pixformat  = image->pixfmt;
    m_BufferDesc.size       = image->Size();
}

void ImageRenderLayer::SetImage(const FloatImage& image)
{
    if (!image) return;

    glBindTexture(GL_TEXTURE_2D, m_Texture);
    if (!m_BufferDesc.IsSameAs(image))
        ReinitBuffer(image);

    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, m_PBOs[m_PBOIndex]);
    m_PBOIndex = (m_PBOIndex + 1) % 2;

    if (void* iptr = glMapBuffer(GL_PIXEL_UNPACK_BUFFER, GL_WRITE_ONLY))
    {
        memcpy(iptr, image->Pixels(), image->Size());
        glUnmapBuffer(GL_PIXEL_UNPACK_BUFFER);
    }

    // int size = 0;
    // glGetBufferParameteriv(GL_PIXEL_UNPACK_BUFFER, GL_BUFFER_SIZE, &size);
    // VOID_LOG_INFO("Size: {0}, FrameSize: {1}", size, image->FrameSize());
    // assert(size >= image->FrameSize());

    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, image->width, image->height, image->pixfmt, image->type, 0);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
}

void ImageRenderLayer::Render(const Renderer::RenderMatrix& rm)
{
    m_Projection = rm.projections[0];
    if (PreDraw())
        Draw();
    PostDraw();
}

void ImageRenderLayer::ReinitShaderProgram()
{
    m_Shader.Reinitialize();

    m_Uniforms.projection[0]    = m_Shader.UniformLocation(Shader::u_mvp);
    m_Uniforms.texture[0]       = m_Shader.UniformLocation(Shader::u_texture_a);
    m_Uniforms.exposure         = m_Shader.UniformLocation(Shader::u_exposure);
    m_Uniforms.gamma            = m_Shader.UniformLocation(Shader::u_gamma);
    m_Uniforms.gain             = m_Shader.UniformLocation(Shader::u_gain);
    m_Uniforms.channels         = m_Shader.UniformLocation(Shader::u_channel_mode);
}

void ImageRenderLayer::SetupBuffers()
{
    float vertices[16] = {
        // Positions  // Texture Coords
        -1.f, -1.f,  0.f,  1.f,
         1.f, -1.f,  1.f,  1.f,
         1.f,  1.f,  1.f,  0.f,
        -1.f,  1.f,  0.f,  0.f,
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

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

    /* PBOs */
    glGenBuffers(2, m_PBOs);

    /* Unbind */
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
    glBindVertexArray(0);
}

bool ImageRenderLayer::PreDraw()
{
    m_Shader.Bind();

    glBindVertexArray(m_VAO);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    return true;
}

void ImageRenderLayer::Draw()
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_Texture);
    m_Shader.SetUniform(m_Uniforms.texture[0], 0);

    m_Shader.SetUniform(m_Uniforms.projection[0], 1, false, m_Projection);

    // Viewer properties
    m_Shader.SetUniform(m_Uniforms.exposure, m_Exposure);
    m_Shader.SetUniform(m_Uniforms.gamma, m_Gamma);
    m_Shader.SetUniform(m_Uniforms.gain, m_Gain);
    m_Shader.SetUniform(m_Uniforms.channels, m_ChannelMode);

    /**
     * Draw triangles as bound in the Index buffer as defined earlier
     *  3 ___ 2
     *   |  /|
     *   | / |
     *   |/__|
     *  0     1
     *
     * 0 - 1 - 2
     * 2 - 3 - 0
     */
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void ImageRenderLayer::PostDraw()
{
    /* Cleanup */
    /* Unbind texture */
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindVertexArray(0);
    m_Shader.Release();
}

VOID_NAMESPACE_CLOSE
