// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _BACKGROUND_RENDER_LAYER_H
#define _BACKGROUND_RENDER_LAYER_H

/* Internal */
#include "Definition.h"
#include "Types.h"
#include "VoidRenderCore/Programs/BackgroundShaderProgram.h"
#include "VoidRenderCore/Renderer/Types.h"

VOID_NAMESPACE_OPEN

class VOID_API BackgroundRenderLayer
{
public:
    BackgroundRenderLayer();

    void Initialize(Renderer::RenderMatrix* rm);
    void Reset(const Renderer::RenderBackground& bg);
    void Render();

private:
    BackgroundShaderProgram m_Shader;

    glm::vec3 m_Color1;
    glm::vec3 m_Color2;
    int m_Type;
    float m_Size;

    unsigned int m_VAO;
    unsigned int m_VBO;
    
    int m_UBGType;
    int m_UBGColor1;
    int m_UBGColor2;
    int m_UCheckerSize;

private:
    void SetupBuffers();
    bool PreDraw();
    void Draw();
    void PostDraw();
};

VOID_NAMESPACE_CLOSE

#endif // _BACKGROUND_RENDER_LAYER_H
