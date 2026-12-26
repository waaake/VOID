// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* GLEW */
#include <GL/glew.h>

/* GLM */
#include <glm/gtc/matrix_transform.hpp>     // for ortho/scale

/* Internal */
#include "Core.h"
#include "VoidCore/Logging.h"

VOID_NAMESPACE_OPEN

void CoreRenderer::Init()
{
    InitEngine();
    m_BgRenderer.Initialize();
    m_ImRenderer.Initialize();
    m_CmpRenderer.Initialize();
    m_SwipeRenderer.Initialize();
    m_StrokeRenderer.Initialize();
    m_GhostRenderer.Initialize();
    m_TextRenderer.Initialize();
    m_GridRenderer.Initialize();
    m_GuidesRenderer.Initialize();
}

void CoreRenderer::ReinitShaders()
{
    m_ImRenderer.ReinitShaderProgram();
    m_CmpRenderer.ReinitShaderProgram();
    m_GridRenderer.ReinitShaderProgram();
}

void CoreRenderer::RenderComparison(const Renderer::RenderMatrix& rm, const Renderer::ComparisonMode& cmp)
{
    m_CmpRenderer.Render(rm);
    if (cmp == Renderer::ComparisonMode::WIPE)
        m_SwipeRenderer.Render();
}

void CoreRenderer::RenderAnnotations(const Renderer::RenderMatrix& rm)
{
    m_StrokeRenderer.Render(rm);
    m_TextRenderer.Render(rm);
}

void CoreRenderer::RenderOrnaments(const Renderer::RenderMatrix&)
{
    m_SwipeRenderer.Render();
}

glm::mat4 CoreRenderer::ModelViewProjectionMat(FloatImage& image, float w, float h, float zoom, const glm::vec2& pan) const
{
    const float aspect = w / h;
    const float imgaspect = image->Aspect();

    const glm::vec2 scale = (imgaspect > aspect) ? glm::vec2(1.f, aspect / imgaspect) : glm::vec2(imgaspect / aspect, 1.f);
    glm::mat4 model = glm::translate(glm::mat4(1.f), glm::vec3(pan, 0.f));

    model = glm::scale(model, glm::vec3(scale.x * zoom, scale.y * zoom, 1.f));
    const glm::mat4 projection = glm::ortho(-1.f, 1.f, -1.f, 1.f);

    return model * projection; // * unity view i.e. glm::mat4(1.f)
}

glm::mat4 CoreRenderer::ModelViewProjectionMat(FloatImage& image, const glm::vec2& resolution, const glm::vec2& pan, float zoom) const
{
    const float aspect = resolution.x / resolution.y;
    const float imgaspect = image->Aspect();

    const glm::vec2 scale = (imgaspect > aspect) ? glm::vec2(1.f, aspect / imgaspect) : glm::vec2(imgaspect / aspect, 1.f);
    glm::mat4 model = glm::translate(glm::mat4(1.f), glm::vec3(pan, 0.f));

    model = glm::scale(model, glm::vec3(scale.x * zoom, scale.y * zoom, 1.f));
    const glm::mat4 projection = glm::ortho(-1.f, 1.f, -1.f, 1.f);

    return model * projection; // * unity view i.e. glm::mat4(1.f)
}

void CoreRenderer::Push(const Renderer::SharedAnnotation& annotation)
{
    m_StrokeRenderer.SetAnnotation(annotation);
    m_TextRenderer.SetAnnotation(annotation);
}

// void CoreRenderer::Push(const FloatImage& a)
// {
//     m_ImRenderer.SetImage(a);
// }

void CoreRenderer::Push(const FloatImage& a, const FloatImage& b)
{
    m_CmpRenderer.SetImageA(a);
    m_CmpRenderer.SetImageB(b);
}

void CoreRenderer::Push(const FloatImage& a, const FloatImage& b, const Renderer::ComparisonMode& cmp, const Renderer::BlendMode& blend)
{
    m_CmpRenderer.SetComparisonMode(cmp);
    m_CmpRenderer.SetBlendMode(blend);
    m_CmpRenderer.SetImageA(a);
    m_CmpRenderer.SetImageB(b);
}

void CoreRenderer::DeleteAnnotation()
{
    m_StrokeRenderer.DeleteAnnotation();
    m_TextRenderer.DeleteAnnotation();
}

void CoreRenderer::Reset()
{
    m_ImRenderer.Reset();
    m_CmpRenderer.Reset();
}

void CoreRenderer::SetSwipeX(float x)
{
    m_SwipeRenderer.SetSwipeX(x);
    m_CmpRenderer.SetSwipeX(x);
}

void CoreRenderer::ResetAnnotationColor(const glm::vec3& color)
{
    m_StrokeRenderer.SetColor(color);
    m_TextRenderer.SetColor(color);
}

void CoreRenderer::ResetAnnotationSize(float size)
{
    m_StrokeRenderer.SetBrushSize(size);
    m_TextRenderer.SetFontSize(static_cast<size_t>(size));
}

void CoreRenderer::ResetExposure(float exposure)
{
    m_ImRenderer.SetExposure(exposure);
    m_CmpRenderer.SetExposure(exposure);
    m_GridRenderer.SetExposure(exposure);
}

void CoreRenderer::ResetGamma(float gamma)
{
    m_ImRenderer.SetGamma(gamma);
    m_CmpRenderer.SetGamma(gamma);
    m_GridRenderer.SetGamma(gamma);
}

void CoreRenderer::ResetGain(float gain)
{
    m_ImRenderer.SetGain(gain);
    m_CmpRenderer.SetGain(gain);
    m_GridRenderer.SetGain(gain);
}

void CoreRenderer::ResetChannels(int mode)
{
    m_ImRenderer.SetChannelMode(mode);
    m_CmpRenderer.SetChannelMode(mode);
    m_GridRenderer.SetChannelMode(mode);
}

bool CoreRenderer::InitEngine()
{
    unsigned int status = glewInit();
    if (status != GLEW_OK)
    {
        VOID_LOG_ERROR("GLEW init Failed: {0}", reinterpret_cast<const char*>(glewGetErrorString(status)));
        return false;
    }

    VOID_LOG_INFO("GLEW Initialized.");

    glEnable(GL_BLEND);

    /**
     * Maths for blending
     *  r x source alpha + rdest x (1 - source alpha) = R
     *  g x source alpha + gdest x (1 - source alpha) = G
     *  b x source alpha + bdest x (1 - source alpha) = B
     *  a x source alpha + adest x (1 - source alpha) = A
     *
     * RGBA is the final value which will be rendered
     */
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    return true;
}

VOID_NAMESPACE_CLOSE
