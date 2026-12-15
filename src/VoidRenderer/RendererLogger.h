// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _RENDER_WIDGET_LOGGER_H
#define _RENDER_WIDGET_LOGGER_H

/* Qt */
#include <QWidget>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

namespace Renderer {

enum class VOID_API LogLevel
{
    NONE,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

} // namespace Renderer

class RenderLog : public QWidget
{
public:
    explicit RenderLog(QWidget* parent = nullptr);
    void Log(const QString& message, Renderer::LogLevel&& level);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_Message;
    Renderer::LogLevel m_Level;

private:
    QColor Foreground() const;
    QColor Background() const;
};

VOID_NAMESPACE_CLOSE

#endif // _RENDER_WIDGET_LOGGER_H
