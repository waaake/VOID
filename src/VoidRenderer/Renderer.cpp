// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QKeyEvent>
#include <QLabel>
#include <QSurfaceFormat>

/* Internal */
#include "Renderer.h"
#include "VoidCore/Logging.h"

static const float MAX_ZOOM = 12.8;
static const float MIN_ZOOM = 0.1;

VOID_NAMESPACE_OPEN

BasicRenderWidget::BasicRenderWidget(QWidget* parent)
    : QOpenGLWidget(parent)
    , m_Fullscreen(false)
{
    m_RenderStatus = new RendererStatusBar(this);
    m_DisplayLabel = new RendererDisplayLabel(this);
    m_DisplayLabel->setVisible(false);

    setMouseTracking(true);
}

BasicRenderWidget::~BasicRenderWidget()
{
    m_RenderStatus->deleteLater();
    delete m_RenderStatus;
    m_RenderStatus = nullptr;

    m_DisplayLabel->deleteLater();
    delete m_DisplayLabel;
    m_DisplayLabel = nullptr;
}

void BasicRenderWidget::initializeGL()
{
    // Setup GLEW
    Setup();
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

    // Init child classes
    Initialize();
}

void BasicRenderWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /// Invoke Draw - This is where the drawing happens from the child classes
    Draw();
}

void BasicRenderWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void BasicRenderWidget::resizeEvent(QResizeEvent* event)
{
    QOpenGLWidget::resizeEvent(event);
    m_DisplayLabel->move(10, 10);

    m_RenderStatus->move(0, height() - m_RenderStatus->height());
    m_RenderStatus->setFixedWidth(width());
}

void BasicRenderWidget::keyPressEvent(QKeyEvent* event)
{
    // The below keypresses only work when we're fullscreen
    if (m_Fullscreen)
    {
        switch (event->key())
        {
            case Qt::Key_Escape:
                emit exitFullscreen();
                break;
            case Qt::Key_Period:
                emit moveForward();
                break;
            case Qt::Key_Comma:
                emit moveBackward();
                break;
            case Qt::Key_J:
                emit playBackwards();
                break;
            case Qt::Key_K:
                emit stop();
                break;
            case Qt::Key_L:
                emit playForwards();
                break;
        }
    }

    QOpenGLWidget::keyPressEvent(event);
}

void BasicRenderWidget::ClearFrame()
{
    glClearColor(0.f, 0.f, 0.f, 1.f);
}

void BasicRenderWidget::PrepareFullscreen()
{
    setParent(nullptr);
    setWindowFlags(Qt::Window);
    // For the keyshortcuts to work
    m_Fullscreen = true;
}

bool BasicRenderWidget::Setup()
{
    unsigned int status = glewInit();
    if (status != GLEW_OK)
    {
        VOID_LOG_ERROR("GLEW init Failed: {0}", reinterpret_cast<const char*>(glewGetErrorString(status)));
        return false;
    }

    VOID_LOG_INFO("GLEW Initialized.");
    return true;
}

void BasicRenderWidget::SetProfile()
{
    QSurfaceFormat format;
    format.setVersion(4, 1);
    format.setProfile(QSurfaceFormat::CoreProfile);

    /// Enable Multi Sample support
    /// How many positions within each pixels to be checked (samples) to evaluate the color of the pixel
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);
}

/// Placeholder Renderer

VoidPlaceholderRenderer::VoidPlaceholderRenderer(QWidget* parent)
    : QWidget(parent)
{
    m_Layout = new QHBoxLayout(this);
    m_Label = new QLabel("The Renderer is currently playing in Fullscreen View.");

    QFont f = m_Label->font();
    f.setPixelSize(24);
    m_Label->setFont(f);

    m_Layout->addWidget(m_Label, 1, Qt::AlignCenter);
}

VOID_NAMESPACE_CLOSE
