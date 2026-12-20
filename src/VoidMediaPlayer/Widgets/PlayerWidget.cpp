// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "PlayerWidget.h"
#include "VoidMediaPlayer/Toolkit/AnnotationController.h"
#include "VoidMediaPlayer/Toolkit/ControlBar.h"
#include "VoidMediaPlayer/Toolkit/ImageToolbar.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderer/VoidRenderer.h"
#include "VoidTimeline/TimelineController.h"

VOID_NAMESPACE_OPEN

PlayerWidget::PlayerWidget(TimelineController* tcon, ColorEngine* ceng, QWidget* parent)
    : QWidget(parent)
    , PlayerCore(tcon, ceng)
    , m_ComparisonMode(Renderer::ComparisonMode::NONE)
    , m_BlendMode(Renderer::BlendMode::UNDER)
{
    // Needs to be always before we initialize Renderer
    VoidRenderer::SetProfile();

    Build();
    Connect();
    setAcceptDrops(true);
}

PlayerWidget::~PlayerWidget()
{
    m_Renderer->deleteLater();
    delete m_Renderer;
    m_Renderer = nullptr;
}

void PlayerWidget::Connect()
{
    /// Shortcuts
    connect(m_FitShortcut, &QShortcut::activated, this, &PlayerWidget::ZoomToFit);
    connect(m_EditFramerateShortcut, &QShortcut::activated, m_TimelineController, &TimelineController::EditFramerate);

    // TimelineController
    connect(m_TimelineController, &TimelineController::fullscreenRequested, this, &PlayerWidget::SetRendererFullscreen);

    // ControlBar
    connect(m_ControlBar, &ControlBar::zoomChanged, m_Renderer, &VoidRenderer::SetZoom);
    connect(m_ControlBar, &ControlBar::channelModeChanged, m_Renderer, &VoidRenderer::SetChannelMode);
    connect(m_ControlBar, &ControlBar::annotationsToggled, this, &PlayerWidget::ToggleAnnotations);

    connect(m_ImageToolbar, &ImageToolbar::exposureChanged, m_Renderer, &VoidRenderer::SetExposure);
    connect(m_ImageToolbar, &ImageToolbar::gammaChanged, m_Renderer, &VoidRenderer::SetGamma);
    connect(m_ImageToolbar, &ImageToolbar::gainChanged, m_Renderer, &VoidRenderer::SetGain);

    // AnnotationsController
    connect(m_AnnotationsController, &AnnotationsController::cleared, m_Renderer, &VoidRenderer::ClearAnnotations);
    connect(m_AnnotationsController, &AnnotationsController::colorChanged, m_Renderer, static_cast<void (VoidRenderer::*)(const QColor&)>(&VoidRenderer::SetAnnotationColor));
    connect(m_AnnotationsController, &AnnotationsController::brushSizeChanged, m_Renderer, &VoidRenderer::SetAnnotationSize);
    connect(m_AnnotationsController, &AnnotationsController::opacityChanged, m_Renderer, &VoidRenderer::SetStrokeOpacity);
    connect(m_AnnotationsController, &AnnotationsController::controlChanged, m_Renderer, &VoidRenderer::SetAnnotationDrawType);
    connect(m_AnnotationsController, &AnnotationsController::ghostingToggled, this, [this](bool state) -> void
    {
        m_Renderer->ToggleGhosting(state);
        m_TimelineController->RequestRefresh();
    });
    connect(m_AnnotationsController, &AnnotationsController::ghostFramesChanged, this, [this](int frames) -> void
    {
        if (frames > 0)
        {
            m_ViewBufferA->SetGhostFrames(frames);
            m_ViewBufferB->SetGhostFrames(frames);

            m_TimelineController->RequestRefresh();
        }
    });

    // Renderer
    connect(m_PlaceholderRenderer, &VoidPlaceholderRenderer::exitRequested, this, &PlayerWidget::ExitFullscreenRenderer);
    connect(m_Renderer, &VoidRenderer::exitFullscreen, this, &PlayerWidget::ExitFullscreenRenderer);
    connect(m_Renderer, &VoidRenderer::playForwards, m_TimelineController, &TimelineController::PlayForwards);
    connect(m_Renderer, &VoidRenderer::playBackwards, m_TimelineController, &TimelineController::PlayBackwards);
    connect(m_Renderer, &VoidRenderer::stop, m_TimelineController, &TimelineController::Stop);
    connect(m_Renderer, &VoidRenderer::moveForward, m_TimelineController, &TimelineController::NextFrame);
    connect(m_Renderer, &VoidRenderer::moveBackward, m_TimelineController, &TimelineController::PreviousFrame);
    connect(m_Renderer, &VoidRenderer::annotationCreated, this, [this](const Renderer::SharedAnnotation& annotation) -> void
    {
        AddAnnotation(m_TimelineController->Frame(), annotation);
    });
    connect(m_Renderer, &VoidRenderer::annotationDeleted, this, [this]() -> void
    {
        RemoveAnnotation(m_TimelineController->Frame());
    });
    connect(m_Renderer, &VoidRenderer::zoomChanged, m_ControlBar, &ControlBar::SetZoom);
}

void PlayerWidget::ZoomIn()
{
    m_ControlBar->ZoomIn();
}

void PlayerWidget::ZoomOut()
{
    m_ControlBar->ZoomOut();
}

void PlayerWidget::ZoomToFit()
{
    m_Renderer->ZoomToFit();
}

int PlayerWidget::GridRows() const
{
    return m_ComparisonMode == Renderer::ComparisonMode::GRID ? m_Renderer->GridRows() : 1;
}

int PlayerWidget::GridColumns() const
{
    return m_ComparisonMode == Renderer::ComparisonMode::GRID ? m_Renderer->GridColumns() : 1;
}

void PlayerWidget::SetGridRows(int rows)
{
    m_Renderer->SetRows(rows);
}

void PlayerWidget::SetGridColumns(int columns)
{
    m_Renderer->SetColumns(columns);
}

// void PlayerWidget::SetFromPreferences()
// {
//     VOID_LOG_INFO("Player Preferences Updated.");
//     SetMissingFrameHandler(VoidPreferences::Instance().GetMissingFrameHandler());
// }

void PlayerWidget::Build()
{
    /// TODO: These need to be part of the context menu for the player/viewer
    /// Till we have that in place, adding these as shortcuts instead
    m_FitShortcut = new QShortcut(Qt::Key_F, this);
    m_FitShortcut->setContext(Qt::WidgetWithChildrenShortcut);

    m_EditFramerateShortcut = new QShortcut(QKeySequence("Shift+F"), this);
    m_EditFramerateShortcut->setContext(Qt::WidgetWithChildrenShortcut);

    QVBoxLayout* layout = new QVBoxLayout(this);
    QHBoxLayout* horizontalInternal = new QHBoxLayout;
    horizontalInternal->setContentsMargins(0, 0, 0, 0);

    m_AnnotationsController = new AnnotationsController(this);
    // Is Hidden by default and controlled by Annotations Toggle Controller
    m_AnnotationsController->setVisible(false);

    m_RendererLayout = new QVBoxLayout;
    m_RendererLayout->setContentsMargins(0, 0, 0, 0);

    m_ControlBar = new ControlBar(m_ViewBufferA, m_ViewBufferB, this);
    m_ImageToolbar = new ImageToolbar(this);
    m_Renderer = new VoidRenderer(this);

    // The placeholder renderer for when the actual renderer is fullscreen
    m_PlaceholderRenderer = new VoidPlaceholderRenderer(this);
    m_PlaceholderRenderer->setVisible(false);

    m_Overlay = new PlayerOverlay(m_Renderer);
    m_Overlay->setVisible(false);

    layout->addWidget(m_ControlBar);
    m_RendererLayout->addWidget(m_Renderer);
    m_RendererLayout->addWidget(m_PlaceholderRenderer);

    horizontalInternal->addLayout(m_RendererLayout);
    horizontalInternal->addWidget(m_AnnotationsController);

    layout->addLayout(horizontalInternal);
    layout->addWidget(m_ImageToolbar);
    layout->addWidget(m_TimelineController->TimelineWidget());

    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 2);
}

void PlayerWidget::Clear()
{
    m_TimelineController->Clear();
    m_Renderer->Clear();
}

void PlayerWidget::Log(const QString& message, Renderer::LogLevel&& level)
{
    m_Renderer->Log(message, std::move(level));
}

void PlayerWidget::Log(const QString& message, Renderer::LogLevel&& level, int duration)
{
    m_Renderer->Log(message, std::move(level), duration);
}

void PlayerWidget::SetRendererFullscreen()
{
    m_Renderer->PrepareFullscreen();
    m_Renderer->showFullScreen();

    /// When we detach our renderer to now be fullscreen, showing a placeholder in it's place
    m_PlaceholderRenderer->setVisible(true);
}

void PlayerWidget::ExitFullscreenRenderer()
{
    if (m_Renderer->Fullscreen())
    {
        m_Renderer->setParent(this);
        m_RendererLayout->addWidget(m_Renderer);
        m_PlaceholderRenderer->setVisible(false);
        m_Renderer->ExitFullscreen();
    }
}

void PlayerWidget::ToggleAnnotations(const bool state)
{
    m_AnnotationsController->setVisible(state);
    m_Renderer->ToggleAnnotation(state);

    /**
     * Also Make the Render view as default to allow annotating correctly
     * TODO: At a later stage we can enable panning with Annotations
     * allowing to pan with ALT + Click Drag
     */
    m_Renderer->ZoomToFit();
    if (Comparing())
        m_ControlBar->SetCompareMode(Renderer::ComparisonMode::NONE);
}

VOID_NAMESPACE_CLOSE
