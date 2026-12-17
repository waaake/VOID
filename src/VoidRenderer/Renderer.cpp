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
    m_RenderLogger = new RenderLog(this);
    m_RenderLogger->setVisible(false);

    setMouseTracking(true);

    connect(&m_LogTimer, &QTimer::timeout, this, [this]() -> void { m_RenderLogger->setVisible(false); });
}

BasicRenderWidget::~BasicRenderWidget()
{
    m_RenderStatus->deleteLater();
    delete m_RenderStatus;
    m_RenderStatus = nullptr;

    m_RenderLogger->deleteLater();
    delete m_RenderLogger;
    m_RenderLogger = nullptr;
}

void BasicRenderWidget::initializeGL()
{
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

    /// child classes can subscribe to this...
    Resized(w, h);
}

void BasicRenderWidget::resizeEvent(QResizeEvent* event)
{
    QOpenGLWidget::resizeEvent(event);

    m_RenderStatus->move(0, height() - m_RenderStatus->height());
    m_RenderStatus->setFixedWidth(width());
    m_RenderLogger->setFixedWidth(width());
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

void BasicRenderWidget::Log(const QString& message, Renderer::LogLevel&& level)
{
    m_RenderLogger->setVisible(static_cast<int>(level));
    m_RenderLogger->Log(message, std::move(level));
}

void BasicRenderWidget::Log(const QString& message, Renderer::LogLevel&& level, int duration)
{
    m_RenderLogger->setVisible(static_cast<int>(level));
    m_RenderLogger->Log(message, std::move(level));

    if (m_LogTimer.isActive())
        m_LogTimer.setInterval(duration);
    else
        m_LogTimer.start(duration);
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
    m_Layout = new QVBoxLayout(this);
    QLabel* label = new QLabel("The Renderer is currently playing in Fullscreen View.");

    QFont f = label->font();
    f.setPixelSize(24);
    label->setFont(f);

    m_ExitButton = new QPushButton("Exit Fullscreen");

    connect(m_ExitButton, &QPushButton::clicked, this, &VoidPlaceholderRenderer::exitRequested);
    
    QHBoxLayout* btnlayout = new QHBoxLayout;
    btnlayout->addStretch(2);
    btnlayout->addWidget(m_ExitButton);
    btnlayout->addStretch(1);

    m_Layout->addStretch(2);
    m_Layout->addWidget(label, 0, Qt::AlignHCenter);
    m_Layout->addStretch(2);
    m_Layout->addLayout(btnlayout);
    m_Layout->addStretch(1);
}

VOID_NAMESPACE_CLOSE
