// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_IMAGE_RENDER_LAYER_H
#define _VOID_IMAGE_RENDER_LAYER_H

/* Internal */
#include "Definition.h"
#include "PixReader.h"
#include "Types.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Programs/ImageShaderProgram.h"
#include "VoidRenderCore/Renderer/Types.h"

VOID_NAMESPACE_OPEN

class ImageRenderLayer
{
public:
    ImageRenderLayer();
    ~ImageRenderLayer();

    /* Sets up the Render Components (Gears) */
    void Initialize();

    void Reset();
    void SetImage(const FloatImage& image);

    /* Set Attributes for Render */
    inline void SetExposure(const float exposure) { m_Exposure = exposure; }
    inline void SetGamma(const float gamma) { m_Gamma = gamma; }
    inline void SetGain(const float gain) { m_Gain = gain; }

    inline void SetChannelMode(const int mode) { m_ChannelMode = mode; }
    inline void SetChannelMode(const Renderer::ChannelMode& mode) { m_ChannelMode = static_cast<int>(mode); }
    void ReinitShaderProgram();

    void Render(const Renderer::RenderMatrix& rm);

private: /* Members */
    /* Projection for the Texture for the viewport */
    glm::mat4 m_Projection;
    Shader::ImageUniforms<1> m_Uniforms;
    Shader::BufferDesc m_BufferDesc;

    /* Render Attributes affecting how the image is displayed */
    float m_Exposure;
    float m_Gamma;
    float m_Gain;
    int m_ChannelMode;

    /* Render Components */
    ImageShaderProgram m_Shader;

    /**
     * Array and Buffer objects
     *
     * Vertex array Object
     * Vertex Buffer Object
     * Element or the index buffer object
     */
    unsigned int m_VAO;
    unsigned int m_VBO;
    unsigned int m_IBO;
    unsigned int m_PBOs[2];
    int m_PBOIndex;

    /* Render Texture */
    unsigned int m_Texture;

private: /* Methods */
    void ReinitBuffer(const FloatImage& image);
    void SetupBuffers();
    bool PreDraw();
    void Draw();
    void PostDraw();
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_IMAGE_RENDER_LAYER_H
