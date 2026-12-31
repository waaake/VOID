// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _SWIPE_RENDER_LAYER_H
#define _SWIPE_RENDER_LAYER_H

/* Internal */
#include "Definition.h"
#include "Types.h"
#include "VoidRenderCore/Renderer/Types.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Programs/SwiperShaderProgram.h"

VOID_NAMESPACE_OPEN

class VOID_API SwipeRenderLayer
{
public:
    SwipeRenderLayer();
    void Initialize(Renderer::RenderMatrix* rm);

    void ReinitShaderProgram();
    void Render();

private: /* Members */
    glm::mat4 m_Projection;
    glm::vec3 m_Color;
    Renderer::RenderMatrix* m_RenderMatrix;

    SwiperShaderProgram m_Shader;

    unsigned int m_VAO;
    unsigned int m_VBO;

    int m_UProjection;
    int m_UColor;

private: /* Members */
    void UpdateProjectionMatrix();
    void SetupBuffers();
    bool PreDraw();
    void Draw();
    void PostDraw();
};

VOID_NAMESPACE_CLOSE

#endif // _SWIPE_RENDER_LAYER_H
