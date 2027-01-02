// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QWidget>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

namespace Qtlity {

/// @brief Moves a widget to the position. Considers the widget's sizeHint and the screen
///     bounds when doing so. Ensures that the widget is moved within the bounds of the screen.
/// @param widget Widget to move.
/// @param position Where to move.
void VOID_API Move(QWidget* widget, const QPoint& position);

} // namespace Qtlity

VOID_NAMESPACE_CLOSE
