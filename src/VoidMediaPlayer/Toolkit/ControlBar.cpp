// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <cmath>

/* Qt */
#include <QMouseEvent>
#include <QPainter>

/* Internal */
#include "ControlBar.h"
#include "VoidIconForge/IconForge.h"
#include "VoidQExtensions/Frame.h"
#include "VoidQExtensions/Tooltip.h"

VOID_NAMESPACE_OPEN

ControlSlider::ControlSlider(Qt::Orientation orientation, QWidget* parent)
    : QSlider(orientation, parent)
{
}

void ControlSlider::paintEvent(QPaintEvent* event)
{
    /* Painter to draw the slider */
    QPainter painter(this);

    /* Width of each unit value represented in the slider */
    // double uwidth = double(width()) / (maximum() - minimum());

    /* Groove {{{ */
    painter.setPen(QColor(20, 20, 20));
    painter.setBrush(QColor(50, 50, 50));

    painter.drawRect(0, height() * 0.5, width(), 4);
    /* }}} */

    /* Markers {{{ */
    // int step = 10;

    for (int i = minimum(); i <= maximum(); i+= 10)
    {
        painter.setPen(QPen(QColor(20, 20, 20), 2));
        int pos = width() * (i - minimum()) / (maximum() - minimum());
        /* Draw Line representing Markers */
        painter.drawLine(pos, height() * 0.5, pos, 0);
    }

    /* Position Handle */
    int hpos = width() * (value() - minimum()) / std::max((maximum() - minimum()), 1);
    painter.setPen(QColor(20, 20, 20));
    painter.setBrush(QColor(210, 210, 210));
    painter.drawRect(hpos - 2, 0, 4, height());
    /* }}} */
}

ControlBar::ControlBar(ViewerBuffer* A, ViewerBuffer* B, QWidget* parent)
    : QWidget(parent)
    , m_ViewerBufferA(A)
    , m_ViewerBufferB(B)
{
    Build();
    Setup();
    Connect();
}

ControlBar::~ControlBar()
{
    m_Layout->deleteLater();
    delete m_Layout;
    m_Layout = nullptr;
}

QFrame* ControlBar::Separator()
{
    QFrame* separator = new QFrame;
    separator->setFrameShape(QFrame::VLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setLineWidth(0);
    separator->setMidLineWidth(2);

    return separator;
}

void ControlBar::Build()
{
    /* Main Layout */
    m_Layout = new QHBoxLayout(this);

    m_ViewerGuidesController = new ViewerGuidesController(this);
    m_ViewerGuidesController->setToolTip(ToolTipString("Viewer Guides", "Toggle Frame Guide(s) for the viewer."));

    /* Viewer Buffer Controls */
    m_BufferSwitch = new BufferSwitch(m_ViewerBufferA, m_ViewerBufferB);

    m_ChannelModeController = new ControlCombo();

    /* Annotation */
    m_AnnotationButton = new HighlightToggleButton;
    m_AnnotationButton->setIcon(IconForge::GetIcon(IconType::icon_draw, _DARK_COLOR(QPalette::Text, 100)));
    m_AnnotationButton->setFixedWidth(26);
    m_AnnotationButton->setToolTip(ToolTipString("Annotations Toolkit", "Toggles Annotation tools for the Viewer."));

    /* Zoom Controls */
    m_Zoomer = new ControlSpinner();
    m_Zoomer->setToolTip(ToolTipString("Zoom Controller", "Adjust viewer image zoom."));

    m_ViewerController = new ViewerController;

    /* The Left Side Widget */
    m_LeftControls = new QWidget();
    m_LeftLayout = new QHBoxLayout(m_LeftControls);
    m_LeftLayout->setContentsMargins(0, 0, 0, 0);

    /* Right Side Widget */
    m_RightControls = new QWidget();
    m_RightLayout = new QHBoxLayout(m_RightControls);
    m_RightLayout->setContentsMargins(0, 0, 0, 0);

    /* Add to Left Controls */
    m_LeftLayout->addWidget(m_ChannelModeController);
    m_LeftLayout->addWidget(new VLine(this));
    m_LeftLayout->addWidget(m_ViewerGuidesController);

    /* And a spacer at the end */
    m_LeftLayout->addStretch(1);

    /* Add to the Right Layout */
    /* Spacer from the left side */
    m_RightLayout->addWidget(m_ViewerController);
    m_RightLayout->addStretch(1);
    // m_RightLayout->addWidget(m_ColorDisplayController);
    m_RightLayout->addWidget(m_Zoomer);
    m_RightLayout->addWidget(new VLine(this));
    m_RightLayout->addWidget(m_AnnotationButton);

    m_Layout->addWidget(m_LeftControls);
    m_Layout->addWidget(m_BufferSwitch);
    m_Layout->addWidget(m_RightControls);
}

void ControlBar::Setup()
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    /**
     * Channels controller
     */
    m_ChannelModeController->addItems({"R", "G", "B", "Alpha", "RGB", "RGBA"});
    m_ChannelModeController->setCurrentIndex(5);

    m_Zoomer->setMinimum(1);
    m_Zoomer->setMaximum(100);
    m_Zoomer->setValue(50);

    QMargins cm = m_Layout->contentsMargins();
    cm.setTop(6);
    cm.setBottom(6);
    m_Layout->setContentsMargins(cm);
}

void ControlBar::Connect()
{
    /* Zoom */
    connect(m_Zoomer, static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged), this, &ControlBar::zoomChanged);

    /* Channel Mode controller */
    connect(m_ChannelModeController, static_cast<void (QComboBox::*) (int)>(&QComboBox::currentIndexChanged), this, &ControlBar::channelModeChanged);

    /* Viewer Buffer Switch */
    connect(m_BufferSwitch, &BufferSwitch::switched, this, &ControlBar::viewerBufferSwitched);
    connect(m_BufferSwitch, &BufferSwitch::compareModeChanged, this, &ControlBar::comparisonModeChanged);
    connect(m_BufferSwitch, &BufferSwitch::blendModeChanged, this, &ControlBar::blendModeChanged);

    /* Annotations */
    connect(m_AnnotationButton, &QPushButton::toggled, this, &ControlBar::annotationsToggled);

    connect(m_ViewerGuidesController, &ViewerGuidesController::viewerGuidesChanged, this, &ControlBar::viewerGuidesChanged);
}

void ControlBar::SetZoom(float zoom)
{
    bool blocked = m_Zoomer->blockSignals(true);
    m_Zoomer->setValue(zoom);
    m_Zoomer->blockSignals(blocked);
}

void ControlBar::SetZoomLimits(float min, float max)
{
    m_Zoomer->setMinimum(min);
    m_Zoomer->setMaximum(max);
}

void ControlBar::ToggleChannels(int channel)
{
    const int max = m_ChannelModeController->count() - 1;   // RGBA

    if (channel > max)
        return;

    m_ChannelModeController->setCurrentIndex((channel == m_ChannelModeController->currentIndex()) ? max : channel);
}

VOID_NAMESPACE_CLOSE
