// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QPainter>

/* Internal */
#include "RendererLogger.h"

VOID_NAMESPACE_OPEN

RenderLog::RenderLog(QWidget* parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
}

void RenderLog::Log(const QString& message, Renderer::LogLevel&& level)
{
    if (message == m_Message && level == m_Level)
        return;
    
    m_Message = message;
    m_Level = level;

    update();
}

void RenderLog::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::TextAntialiasing);

    painter.fillRect(rect(), Background());

    painter.setPen(Foreground());
    QRect texrect = rect().adjusted(10, 0, -10, 0);

    painter.drawText(texrect, Qt::AlignVCenter | Qt::AlignLeft, m_Message);
}

QColor RenderLog::Foreground() const
{
    switch (m_Level)
    {
        case Renderer::LogLevel::L_INFO:      return QColor(10, 70, 160);
        case Renderer::LogLevel::L_WARNING:   return QColor(130, 100, 0);
        case Renderer::LogLevel::L_ERROR:     return QColor(245, 210, 210);
        case Renderer::LogLevel::L_CRITICAL:  return Qt::white;
    }

    return Qt::black;
}

QColor RenderLog::Background() const
{
    switch (m_Level)
    {
        case Renderer::LogLevel::L_INFO:      return QColor(227, 242, 253);
        case Renderer::LogLevel::L_WARNING:   return QColor(250, 210, 100);
        case Renderer::LogLevel::L_ERROR:     return QColor(185, 20, 20);
        case Renderer::LogLevel::L_CRITICAL:  return QColor(155, 40, 40);
    }

    return Qt::white;
}

VOID_NAMESPACE_CLOSE
