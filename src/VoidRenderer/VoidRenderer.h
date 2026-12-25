// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_RENDERER_H
#define _VOID_RENDERER_H

/* This includes glew which needs to be included before gl.h and hence this gets included first */
#include "Renderer.h"

/* glm */
#include <glm/glm.hpp>
#include <glm/vec4.hpp>
#include <glm/vec2.hpp>

/* Internal */
#include "PixReader.h"
#include "RendererStatus.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Renderer/Core.h"

VOID_NAMESPACE_OPEN

class VOID_API VoidRenderer : public BasicRenderWidget, public CoreRenderer
{
    Q_OBJECT

    using ChannelMode               = Renderer::ChannelMode;
    using ComparisonMode            = Renderer::ComparisonMode;
    using BlendMode                 = Renderer::BlendMode;
    using DrawType                  = Renderer::DrawType;
    using SharedAnnotation          = Renderer::SharedAnnotation;
    using SharedAnnotationGhosts    = Renderer::SharedAnnotationGhosts;

public:
    explicit VoidRenderer(QWidget* parent = nullptr);

    void Render(const FloatImage& image);
    void Render(const FloatImage& image, const SharedAnnotation& annotation);
    void Render(const FloatImage& image, const SharedAnnotation& annotation, const Renderer::SharedAnnotationGhosts& ghosts);
    void Compare(const FloatImage& a, const FloatImage& b, const ComparisonMode& comparison, const BlendMode& blend);
    void RenderGrid(const std::vector<FloatImage>& grid);
    // Clears current Frame and rids of any textures that were loaded
    void Clear();

    Renderer::RenderData<unsigned char> FrameBuffer();

    void SetZoom(float zoom);
    void ZoomToFit();
    float MinZoom() const;
    float MaxZoom() const;
    float Zoom() const { return m_ImageA ? (float)width() / m_ImageA->width * m_ZoomFactor * 100 : 0.f; }

    void SetRows(int rows);
    void SetColumns(int columns);

    void ToggleAnnotation(bool t);
    void ToggleGhosting(bool t) { m_Ghosting = t; }
    inline bool Annotating() const { return m_Annotating; }
    inline bool Ghosting() const { return m_Ghosting; }

    void ClearAnnotations();

    void SetStrokeOpacity(float opacity);
    void SetAnnotationColor(const glm::vec3& color);
    void SetAnnotationColor(const QColor& color);
    void SetAnnotationSize(const float size);
    void SetAnnotationDrawType(const int type);

    void SetExposure(const float exposure);
    void SetGamma(const float gamma);
    void SetGain(const float gain);

    void SetChannelMode(int mode);

    // float PeelFactor() const { return CoreRenderer::PeelFactor(); }
    void SetPeelFactor(float factor);
    void SetViewerGuides(Renderer::ViewerGuides* guides);

    void Reinit();

signals:
    /* Emitted when a new annotation is just created */
    void annotationCreated(const SharedAnnotation&);
    /* Emitted when annotation on a frame has been cleared/deleted */
    void annotationDeleted();
    void zoomChanged(float zoom);

protected: /* Methods */
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseReleaseEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    virtual void keyPressEvent(QKeyEvent* event) override;
    virtual void wheelEvent(QWheelEvent* event) override;
    virtual bool eventFilter(QObject* object, QEvent* event) override;

    virtual void Initialize() override;
    virtual void Draw() override;
    void Resized(int w, int h) override;

private: /* Members */
    FloatImage m_ImageA;
    FloatImage m_ImageB;

    SharedAnnotation m_Annotation;

    Renderer::RenderMatrix m_RenderMatrix;
    glm::mat4 m_InverseProjection;

    ComparisonMode m_CompareMode;
    BlendMode m_BlendMode;
    DrawType m_DrawType;

    float m_SwipeX;
    float m_SwipeOffet;

    bool m_Swiping;

    float m_ZoomFactor;
    float m_TranslateX, m_TranslateY;

    bool m_Pressed;
    bool m_Annotating;
    bool m_Ghosting;
    bool m_Fullscreen;

    glm::vec2 m_Pan;
    _QPoint m_LastMouse;

private: /* Methods */
    /**
     * Based on the Comparison Mode this returns the factor with which the width of the view is divided
     * to get the correct aspect for the Rendering of the texture
     * This is needed for Horizontal and Vertical Comparisons to retain the aspect when two (or more) textures
     * are simultaneously played
     */
    inline float WidthDivisor() const
    {
        return (m_CompareMode == ComparisonMode::HORIZONTAL) ? 0.5f : 1.f;
    }
    inline float HeightDivisor() const
    {
        return (m_CompareMode == ComparisonMode::VERTICAL) ? 0.5f : 1.f;
    }

    /**
     * Calculates the ModelViewProjection Matrix for the Image Texture
     */
    // void CalculateModelViewProjection();

    /**
     * @brief Applies inverse Projection tranformation to the Normalized x, y position
     * for the mouse to represent a point accurately in 2D world irrespective of the zoom
     * 
     * The inverse of the world transform (model view projection) when going back from 
     * screen space to logical coordinate space (annotation position)
     * Takes in the Normalized Device Converted Coordinates from the Mouse.x Mouse.y -> Normalized to [-1, 1] Gl Viewport
     * Applies the inverse of the projection matrix to the 4 vec of (x, y, z, w)
     * where w is 1 (homogeneous Coordinate) cannot be 0 else the value gets treated as a direction vector 
     * z can be 0 as for 2D the depth doesn't matter
     * 
     * @param normalized Normalized Device Converted Coordinates from the Mouse.x Mouse.y.
     */
    inline glm::vec2 InverseWorldPoint(const glm::vec2& normalized) const
    {
        glm::vec4 worldCoord = m_InverseProjection * glm::vec4(normalized.x, normalized.y, 0.f, 1.f);
        return glm::vec2(worldCoord.x, worldCoord.y);
    }

    void ReloadTextures();
    void ResetAnnotationCursor();
    void HandleAnnotationTyping(QKeyEvent* event);
    void EnsureHasAnnotation();
    void EnsureCanType(const glm::vec2& p);
    void SetAnnotation(const Renderer::SharedAnnotation& annotation);
    void RemoveAnnotation();
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_RENDERER_H
