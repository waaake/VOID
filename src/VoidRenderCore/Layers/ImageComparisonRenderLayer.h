// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_IMAGE_COMPARISON_RENDER_LAYER_H
#define _VOID_IMAGE_COMPARISON_RENDER_LAYER_H

/* Internal */
#include "Definition.h"
#include "PixReader.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Programs/ImageComparisonShaderProgram.h"
#include "VoidRenderCore/Programs/SwiperShaderProgram.h"
#include "VoidRenderCore/Renderer/Types.h"
#include "VoidRenderCore/Layers/Types.h"

VOID_NAMESPACE_OPEN

class ImageComparisonRenderLayer
{
public:
    ImageComparisonRenderLayer();
    ~ImageComparisonRenderLayer();

    void Initialize(Renderer::RenderMatrix* rm);

    void Reset();

    void SetImageA(const FloatImage& image);
    void SetImageB(const FloatImage& image);

    /* Set Attributes for Render */
    inline void SetExposure(const float exposure) { m_Exposure = exposure; }
    inline void SetGamma(const float gamma) { m_Gamma = gamma; }
    inline void SetGain(const float gain) { m_Gain = gain; }

    inline void SetChannelMode(const int mode) { m_ChannelMode = mode; }
    inline void SetChannelMode(const Renderer::ChannelMode& mode) { m_ChannelMode = static_cast<int>(mode); }

    inline void SetComparisonMode(const int mode) { m_ComparisonMode = mode; }
    inline void SetComparisonMode(const Renderer::ComparisonMode& mode) { m_ComparisonMode = static_cast<int>(mode); }

    inline void SetBlendMode(const int mode) { m_BlendMode = mode; }
    inline void SetBlendMode(const Renderer::BlendMode& mode) { m_BlendMode = static_cast<int>(mode); }

    inline float SwipeX() const { return m_SwipeX; }
    inline void SetSwipeX(const float x) { m_SwipeX = x; }

    float PeelFactor() const { return m_PeelFactor; }
    void SetPeelFactor(float factor) { m_PeelFactor = factor; }

    void ReinitShaderProgram();
    void Render();

private: /* Members */
    ImageComparisonShaderProgram m_Shader;

    Shader::BufferDesc m_BufferDesc[2];
    // glm::mat4 m_Projections[2];
    // glm::mat4 m_Inversions[2];
    // glm::vec2 m_Resolution;
    Shader::ImageUniforms<2> m_Uniforms;
    Renderer::RenderMatrix* m_RenderMatrix;

    /* Render Attributes affecting how the image is displayed */
    float m_Exposure;
    float m_Gamma;
    float m_Gain;
    int m_ChannelMode;
    int m_ComparisonMode;
    int m_BlendMode;

    float m_SwipeX;
    float m_PeelFactor;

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
    unsigned int m_PBOs_A[2];
    unsigned int m_PBOs_B[2];
    int m_PBOIndexA;
    int m_PBOIndexB;

    /* Render Texture */
    unsigned int m_TextureA;
    unsigned int m_TextureB;

private: /* Members */
    void InitTextureA(const FloatImage& image);
    void InitTextureB(const FloatImage& image);
    void SetupBuffers();
    bool PreDraw();
    void Draw();
    void PostDraw();
    float NormalizedSwipex(const glm::mat4& inverse, float width) const;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_IMAGE_COMPARISON_RENDER_LAYER_H
