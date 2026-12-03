// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_PLAYER_WIDGET_H
#define _VOID_PLAYER_WIDGET_H

/* Qt */
#include <QLayout>
#include <QWidget>
#include <QShortcut>

/* Internal */
#include "QDefinition.h"
#include "OverlayWidget.h"
#include "VoidRenderer/Core/RenderTypes.h"

#include "VoidMediaPlayer/Core/Player.h"
// #include "VoidObjects/Media/MediaClip.h"
// #include "VoidObjects/Sequence/Sequence.h"
// #include "VoidMediaPlayer/Core/ViewerBuffer.h"

VOID_NAMESPACE_OPEN

class AnnotationsController;
class ControlBar;
class ImageToolbar;
class TimelineController;
class VoidRenderer;
class VoidPlaceholderRenderer;

class VOID_API PlayerWidget : public QWidget, public PlayerCore
{
//     Q_OBJECT

// public:
//     /* Reprents how to handle missing frame */
//     enum class MissingFrameHandler : short
//     {
//         /* An error is displayed on the Viewport */
//         ERROR_FRAME,
//         /* Nothing is displayed on the viewport */
//         BLACK_FRAME,
//         /* Continue to display the last frame on the viewport */
//         NEAREST
//     };

public:
    PlayerWidget(TimelineController* tcon, ColorEngine* ceng, QWidget* parent = nullptr);
    virtual ~PlayerWidget();

    void SetRendererFullscreen();
    void ExitFullscreenRenderer();

    [[nodiscard]] inline bool Comparing() { return m_ComparisonMode != Renderer::ComparisonMode::NONE; }
    [[nodiscard]] inline bool ActiveGrid() { return m_ComparisonMode == Renderer::ComparisonMode::GRID; }

    // Zoom on the Viewport
    void ZoomIn();
    void ZoomOut();
    void ZoomToFit();

    int GridRows() const;
    int GridColumns() const;
    void SetGridRows(int rows);
    void SetGridColumns(int columns);

    // /**
    //  * Removes the MediaClip from the player buffer, if found
    //  */
    // void RemoveMedia(const SharedMediaClip& media);
    void Clear();

private:
    void Build();
    void Connect();
    
    void ToggleAnnotations(const bool state);
    // void AddAnnotation(const Renderer::SharedAnnotation& annotation);
    // void RemoveAnnotation();

    // void ResetMediaLayers();
    // void SetMediaLayers(const std::vector<std::string>& layers, const std::string& current);
    // void SetMediaLayers(const std::vector<std::string>& layers);
    // void SetFromPreferences();
    
protected:  /* Members */
    QVBoxLayout* m_RendererLayout;

    QShortcut* m_FitShortcut;
    QShortcut* m_EditFramerateShortcut;

    PlayerOverlay* m_Overlay;
    VoidRenderer* m_Renderer;
    VoidPlaceholderRenderer* m_PlaceholderRenderer;

    ControlBar* m_ControlBar;
    AnnotationsController* m_AnnotationsController;
    ImageToolbar* m_ImageToolbar;

    Renderer::ComparisonMode m_ComparisonMode;
    Renderer::BlendMode m_BlendMode;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_PLAYER_WIDGET_H
