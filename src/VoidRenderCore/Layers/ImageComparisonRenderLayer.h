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

class VOID_API ImageComparisonRenderLayer
{
public:
    ImageComparisonRenderLayer();
    ~ImageComparisonRenderLayer();

    void Initialize(Renderer::RenderMatrix* rm);

    void Reset();

    void SetImageA(const FloatImage& image);
    void SetImageB(const FloatImage& image);

    void ReinitShaderProgram();
    void Render();

private: /* Members */
    ImageComparisonShaderProgram m_Shader;

    Shader::BufferDesc m_BufferDesc[2];
    Shader::ImageUniforms<2> m_Uniforms;
    Renderer::RenderMatrix* m_RenderMatrix;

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
    // float NormalizedSwipex(const glm::mat4& inverse, float width) const;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_IMAGE_COMPARISON_RENDER_LAYER_H
