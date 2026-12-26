// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _CORE_RENDERER_H
#define _CORE_RENDERER_H

/* STD */
#include <vector>

/* GLM */
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>

/* Internal */
#include "Definition.h"
#include "Image.h"
#include "FrameGuide.h"
#include "Types.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Layers/BackgroundRenderLayer.h"
#include "VoidRenderCore/Layers/ImageRenderLayer.h"
#include "VoidRenderCore/Layers/ImageComparisonRenderLayer.h"
#include "VoidRenderCore/Layers/SwipeRenderLayer.h"
#include "VoidRenderCore/Layers/StrokeRenderLayer.h"
#include "VoidRenderCore/Layers/TextRenderLayer.h"
#include "VoidRenderCore/Layers/GridRenderLayer.h"
#include "VoidRenderCore/Layers/GhostStrokeRenderLayer.h"
#include "VoidRenderCore/Layers/ViewerGuideRenderLayer.h"

VOID_NAMESPACE_OPEN

class VOID_API CoreRenderer
{
public:
    CoreRenderer() = default;

    void Init();
    void ReinitShaders();

    float PeelFactor() const { return m_CmpRenderer.PeelFactor(); }
    int GridRows() const { return m_GridRenderer.Rows(); }
    int GridColumns() const { return m_GridRenderer.Columns(); }

    // void RenderImage();
    void RenderBg() { m_BgRenderer.Render(); }
    void RenderImage(const Renderer::RenderMatrix& rm) { m_ImRenderer.Render(rm); }
    void RenderComparison(const Renderer::RenderMatrix&, const Renderer::ComparisonMode& cmp);
    void RenderGrid(const Renderer::RenderMatrix& rm) { m_GridRenderer.Render(rm); }
    void RenderAnnotations(const Renderer::RenderMatrix&);
    void RenderGhosts(const Renderer::RenderMatrix& rm) { m_GhostRenderer.Render(rm); }
    void RenderOrnaments(const Renderer::RenderMatrix&);
    void RenderGuide(const Renderer::RenderMatrix& rm) { m_GuidesRenderer.Render(rm); }

protected:
    glm::mat4 ModelViewProjectionMat(FloatImage& image, float w, float h, float zoom, const glm::vec2& pan) const;
    glm::mat4 ModelViewProjectionMat(FloatImage& image, const glm::vec2& resolution, const glm::vec2& pan, float zoom) const;
    void Push(const std::vector<FloatImage>& images) { m_GridRenderer.SetImages(images); }
    void Push(const Renderer::SharedAnnotation& annotation);
    void Push(const Renderer::SharedAnnotationGhosts& ghosts) { m_GhostRenderer.Set(ghosts); }
    void Push(const FloatImage& a) { m_ImRenderer.SetImage(a); }
    void Push(const FloatImage& a, const FloatImage& b);
    void Push(const FloatImage& a, const FloatImage& b, const Renderer::ComparisonMode& cmp, const Renderer::BlendMode& blend);
    void DeleteAnnotation();
    void Reset();
    void ResetGrid() { m_GridRenderer.Reset(); }
    void ResetBackground(const Renderer::RenderBackground& bg) { m_BgRenderer.Reset(bg); }

    bool Typing() const { return m_TextRenderer.Typing(); }
    float SwipeX() const { return m_SwipeRenderer.SwipeX(); }
    void SetSwipeX(float x);

    float BrushSize() const { return m_StrokeRenderer.BrushSize(); }
    glm::vec3 BrushColor() const { return m_StrokeRenderer.Color(); }

    float BrushOpacity() const { return m_StrokeRenderer.Opacity(); }
    void SetBrushOpacity(float opacity) { m_StrokeRenderer.SetOpacity(opacity); }

    /// Text Renderer

    void BeginTyping(const glm::vec2& point) { m_TextRenderer.Begin(point); }
    void Type(const std::string& text) { m_TextRenderer.Type(text); }
    void CommitText() { m_TextRenderer.Commit(); }
    void DiscardText() { m_TextRenderer.Discard(); }
    void DeleteChar() { m_TextRenderer.Delete(); }
    void BackspaceChar() { m_TextRenderer.Backspace(); }
    void MoveCaretHome() { m_TextRenderer.MoveCaretHome(); }
    void MoveCaretEnd() { m_TextRenderer.MoveCaretEnd(); }
    void MoveCaretLeft() { m_TextRenderer.MoveCaretLeft(); }
    void MoveCaretRight() { m_TextRenderer.MoveCaretRight(); }

    void DrawPoint(const glm::vec2& point) { m_StrokeRenderer.DrawPoint(point); }
    void EraseStroke(const glm::vec2& point) { m_StrokeRenderer.EraseStroke(point); }
    void CommitStroke() { m_StrokeRenderer.CommitStroke(); }

    void ResetAnnotationColor(const glm::vec3& color);
    void ResetAnnotationSize(float size);

    bool HasAnnotation() const { return m_StrokeRenderer.HasAnnotation(); }
    bool HasGhosts() const { return m_GhostRenderer.HasGhosts(); }

    void ResetExposure(float exposure);
    void ResetGamma(float gamma);
    void ResetGain(float gain);
    void ResetChannels(int mode);
    void ResetPeelFactor(float f) { m_CmpRenderer.SetPeelFactor(f); }
    void ResetGridRows(int rows) { m_GridRenderer.SetRows(rows); }
    void ResetGridColumns(int cols) { m_GridRenderer.SetColumns(cols); }
    void ResetGuides(Renderer::ViewerGuides* guides) { m_GuidesRenderer.Reset(guides); }

private:
    BackgroundRenderLayer m_BgRenderer;
    ImageRenderLayer m_ImRenderer;
    ImageComparisonRenderLayer m_CmpRenderer;
    SwipeRenderLayer m_SwipeRenderer;
    StrokeRenderLayer m_StrokeRenderer;
    GhostStrokeRenderLayer m_GhostRenderer;
    TextAnnotationsRenderLayer m_TextRenderer;
    GridRenderLayer m_GridRenderer;
    ViewerGuideRenderLayer m_GuidesRenderer;

private:
    bool InitEngine();
};

VOID_NAMESPACE_CLOSE

#endif // _CORE_RENDERER_H
