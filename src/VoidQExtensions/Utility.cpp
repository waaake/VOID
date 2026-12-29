// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <algorithm>

/* Qt */
#include <QGuiApplication>
#include <QScreen>

/* Internal */
#include "Utility.h"

VOID_NAMESPACE_OPEN

namespace Qtlity {

void Move(QWidget* widget, const QPoint& position)
{
    QScreen* screen = QGuiApplication::screenAt(position);
    if (!screen) screen = QGuiApplication::primaryScreen();

    const QRect bounds = screen->availableGeometry();
    const QSize size = widget->sizeHint();

    // position based on the screen geometry bounds
    widget->move(
        std::clamp(position.x(), bounds.left(), bounds.right() - size.width()),
        std::clamp(position.y(), bounds.top(), bounds.bottom() - size.height())
    );
}

} // namespace Qtlity

VOID_NAMESPACE_CLOSE
