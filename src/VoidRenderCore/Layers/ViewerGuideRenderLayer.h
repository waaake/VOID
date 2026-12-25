// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VIEWER_GUIDE_RENDER_LAYER_H
#define _VIEWER_GUIDE_RENDER_LAYER_H

/* Internal */
#include "Definition.h"
#include "Types.h"
#include "FrameGuide.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Programs/ViewerGuideShaderProgram.h"
#include "VoidRenderCore/Renderer/Types.h"

VOID_NAMESPACE_OPEN

class ViewerGuideRenderLayer
{
public:
    ViewerGuideRenderLayer();

    void Initialize();
    void Reset(Renderer::ViewerGuides* guides) { m_Guides = guides; }
    void Render(const Renderer::RenderMatrix& rm);

private:
    ViewerGuideShaderProgram m_Shader;
    Shader::ViewerGuideUniforms m_Uniforms;
    Renderer::ViewerGuides* m_Guides;

    glm::vec4 m_Color;
    glm::vec2 m_Resolution;
    float m_Aspect;

    unsigned int m_VAO;
    unsigned int m_VBO;

private:
    void SetupBuffers();
    bool PreDraw();
    void Draw();
    void PostDraw();
};

VOID_NAMESPACE_CLOSE

#endif // _VIEWER_GUIDE_RENDER_LAYER_H
