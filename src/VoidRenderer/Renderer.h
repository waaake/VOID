// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_BASIC_RENDERER_H
#define _VOID_BASIC_RENDERER_H

/* GLEW */
#include <GL/glew.h>

/* Qt */
#include <QOpenGLWidget>
#include <QPushButton>
#include <QTimer>

/* Internal */
#include "QDefinition.h"
#include "RendererLogger.h"
#include "RendererStatus.h"

VOID_NAMESPACE_OPEN

class VOID_API BasicRenderWidget : public QOpenGLWidget
{
    Q_OBJECT
public:
    BasicRenderWidget(QWidget* parent = nullptr);
    virtual ~BasicRenderWidget();

    /// Updates necessary attributes to be ready for fullscreen
    void PrepareFullscreen();
    void ExitFullscreen() { m_Fullscreen = false; }

    /* Lets other components know whether the Renderer is fullscreen */
    [[nodiscard]] inline bool Fullscreen() const { return m_Fullscreen; }

    /*
     * Set a Message to be displayed on the Renderer
     * Mostly gets used to show error messages if anything is not working/available
     */
    void Log(const QString& message, Renderer::LogLevel&& level);
    void Log(const QString& message, Renderer::LogLevel&& level, int duration);

    /**
     * Sets Core Profile for OpenGL
     * This needs to be invoked before the context is initialized
     * That means it should get invoked before we create the instance of the VoidRenderer.
     */
    static void SetProfile();

signals:
    /**
     * Signals controlling the playback for the media
     */
    void playForwards();
    void stop();
    void playBackwards();
    void moveBackward();
    void moveForward();

    /* Exit fullscreen view and back to normal */
    void exitFullscreen();

protected: /* Members */
    RendererStatusBar* m_RenderStatus;
    RenderLog* m_RenderLogger;
    QTimer m_LogTimer;

    bool m_Fullscreen;

private: /* Methods */
    /* GL Functions */
    virtual void initializeGL() override;
    virtual void paintGL() override;
    virtual void resizeGL(int w, int h) override;

protected: /* Methods */
    void ClearFrame();

    // This is called after the context is setup
    virtual void Initialize() = 0;

    // Any render on the child class should happen Here
    virtual void Draw() = 0;
    virtual void Resized(int w, int h) {}

    virtual void resizeEvent(QResizeEvent* event) override;
    virtual void keyPressEvent(QKeyEvent* event) override;
};

/**
 * A Placeholder Renderer Widget which shows up when the renderer is fullscreen to occupy it's place
 * Holds a Label stating that the Renderer is Fullscreen
 */
class VOID_API VoidPlaceholderRenderer : public QWidget
{
    Q_OBJECT
public:
    VoidPlaceholderRenderer(QWidget* parent = nullptr);

signals:
    void exitRequested();

private:
    QVBoxLayout* m_Layout;
    QPushButton* m_ExitButton;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_BASIC_RENDERER_H
