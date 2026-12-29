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

class VOID_API ViewerGuideRenderLayer
{
public:
    ViewerGuideRenderLayer();

    void Initialize(Renderer::RenderMatrix* rm);
    void Reset(Renderer::ViewerGuides* guides) { m_Guides = guides; }
    void Render();

private:
    ViewerGuideShaderProgram m_Shader;
    Shader::ViewerGuideUniforms m_Uniforms;
    Renderer::ViewerGuides* m_Guides;
    Renderer::RenderMatrix* m_RenderMatrix;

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
