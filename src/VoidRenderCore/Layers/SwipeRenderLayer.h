// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _SWIPE_RENDER_LAYER_H
#define _SWIPE_RENDER_LAYER_H

/* Internal */
#include "Definition.h"
#include "Types.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Programs/SwiperShaderProgram.h"

VOID_NAMESPACE_OPEN

class SwipeRenderLayer
{
public:
    SwipeRenderLayer();

    void Initialize();

    inline float SwipeX() const { return m_SwipeX; }
    void SetSwipeX(const float x);

    inline float SwipeOffset() const { return m_Offset; }
    inline void SetSwipeOffset(const float x) { m_Offset = x; }

    void ReinitShaderProgram();
    void Render();

private: /* Members */    
    glm::mat4 m_Projection;
    glm::vec3 m_Color;

    SwiperShaderProgram m_Shader;

    float m_SwipeX;
    float m_Offset;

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
