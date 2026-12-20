// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "AnnotationController.h"
#include "VoidIconForge/IconForge.h"
#include "VoidQExtensions/Tooltip.h"

VOID_NAMESPACE_OPEN

AnnotationsController::AnnotationsController(QWidget* parent)
    : QWidget(parent)
{
    Build();
    Connect();
    Setup();

    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
}

AnnotationsController::~AnnotationsController()
{
    m_PointerButton->deleteLater();
    m_BrushButton->deleteLater();
    m_EraserButton->deleteLater();
    m_TextButton->deleteLater();
    m_ClearButton->deleteLater();
    m_ColorButton->deleteLater();
    m_SizeAdjuster->deleteLater();
    m_OpacityAdjuster->deleteLater();
    m_GhostButton->deleteLater();
    m_GhostAdjuster->deleteLater();

    m_SizeSlider->deleteLater();
    m_OpacitySlider->deleteLater();
    m_GhostFramesSlider->deleteLater();

    m_AnnotationGroup->deleteLater();
    m_Layout->deleteLater();
}

void AnnotationsController::Build()
{
    m_Layout = new QVBoxLayout(this);

    m_AnnotationGroup = new QButtonGroup(this);
    m_AnnotationGroup->setExclusive(true);

    m_SizeSlider = new FramelessSlider(Qt::Horizontal, this);
    m_OpacitySlider = new FramelessSlider(Qt::Horizontal, this);
    m_GhostFramesSlider = new FramelessSlider(Qt::Horizontal, this);

    m_PointerButton = new HighlightToggleButton;
    m_PointerButton->setIcon(IconForge::GetIcon(IconType::icon_arrow_selector, _DARK_COLOR(QPalette::Text, 100)));
    m_PointerButton->setToolTip("<b>Pointer</b>");

    m_BrushButton = new HighlightToggleButton;
    m_BrushButton->setIcon(IconForge::GetIcon(IconType::icon_brush, _DARK_COLOR(QPalette::Text, 100)));
    m_BrushButton->setToolTip(ToolTipString("Brush Tool", "Annotate free hand using the Brush tool."));

    m_TextButton = new HighlightToggleButton;
    m_TextButton->setIcon(IconForge::GetIcon(IconType::icon_title, _DARK_COLOR(QPalette::Text, 100)));
    m_TextButton->setToolTip(ToolTipString("Text Tool", "Annotate by typing where clicked."));

    m_EraserButton = new HighlightToggleButton;
    m_EraserButton->setIcon(IconForge::GetIcon(IconType::icon_ink_eraser, _DARK_COLOR(QPalette::Text, 100)));
    m_EraserButton->setToolTip(ToolTipString("Eraser Tool", "Erase Text Characters or Annotation Stroke by dragging over."));

    m_ClearButton = new QPushButton;
    m_ClearButton->setIcon(IconForge::GetIcon(IconType::icon_delete, _DARK_COLOR(QPalette::Text, 100)));
    m_ClearButton->setToolTip(ToolTipString("Delete Annotation", "Deletes the annotation from the current frame."));

    m_ColorButton = new ColorSelectionButton({255, 255, 255}, this);
    m_ColorButton->setToolTip(ToolTipString("Color Selector", "Selects Color for Annotation."));

    m_SizeAdjuster = new QPushButton;
    m_SizeAdjuster->setIcon(IconForge::GetIcon(IconType::icon_adjust, _DARK_COLOR(QPalette::Text, 100)));
    m_SizeAdjuster->setToolTip(ToolTipString("Adjust Size", "Adjust size of the Brush/Eraser."));

    m_OpacityAdjuster = new QPushButton;
    m_OpacityAdjuster->setIcon(IconForge::GetIcon(IconType::icon_opacity, _DARK_COLOR(QPalette::Text, 100)));
    m_OpacityAdjuster->setToolTip(ToolTipString("Adjust Opacity", "Adjust opacity of the Annotation Brush."));

    m_GhostButton = new HighlightToggleButton(/* flat = */ false);
    m_GhostButton->setIcon(IconForge::GetIcon(IconType::icon_move_sel_right, _DARK_COLOR(QPalette::Text, 100)));
    m_GhostButton->setToolTip(ToolTipString("Ghost Annotations", "Enable ghost annoations (onion skinned) from previous and next frames."));

    m_GhostAdjuster = new QPushButton;
    m_GhostAdjuster->setIcon(IconForge::GetIcon(IconType::icon_settings_motion, _DARK_COLOR(QPalette::Text, 100)));
    m_GhostAdjuster->setToolTip(ToolTipString("Adjust Ghost frames", "Adjust the amount of frames that are used to draw ghosted annotations."));

    /// Button group'd
    m_AnnotationGroup->addButton(m_PointerButton, 0);
    m_AnnotationGroup->addButton(m_BrushButton, 1);
    m_AnnotationGroup->addButton(m_TextButton, 2);
    m_AnnotationGroup->addButton(m_EraserButton, 3);

    m_Layout->addWidget(m_PointerButton);
    m_Layout->addWidget(m_BrushButton);
    m_Layout->addWidget(m_TextButton);
    m_Layout->addWidget(m_EraserButton);
    m_Layout->addWidget(m_ClearButton);
    m_Layout->addWidget(m_ColorButton);
    m_Layout->addWidget(m_SizeAdjuster);
    m_Layout->addWidget(m_OpacityAdjuster);

    m_Layout->addStretch(1);

    m_Layout->addWidget(m_GhostButton);
    m_Layout->addWidget(m_GhostAdjuster);

    m_Layout->addStretch(4);
}

void AnnotationsController::Connect()
{
    /* Connect Outward Signals */
    connect(m_ClearButton, &QPushButton::clicked, this, &AnnotationsController::cleared);
    connect(m_ColorButton, &ColorSelectionButton::colorChanged, this, &AnnotationsController::colorChanged);
    connect(m_SizeAdjuster, &QPushButton::clicked, this, &AnnotationsController::ShowSizeSlider);
    connect(m_SizeSlider, &FramelessSlider::valueChanged, this, &AnnotationsController::brushSizeChanged);
    connect(m_OpacityAdjuster, &QPushButton::clicked, this, &AnnotationsController::ShowOpacitySlider);
    connect(m_OpacitySlider, &FramelessSlider::valueChanged, this, [this](int value) -> void
    {
        emit opacityChanged(value * 0.1);
    });
    connect(m_GhostAdjuster, &QPushButton::clicked, this, &AnnotationsController::ShowGhostSettings);

    /* Control Changed */
    #if _QT6_COMPAT
    connect(m_AnnotationGroup, &QButtonGroup::idPressed, this, &AnnotationsController::controlChanged);
    #else
    connect(m_AnnotationGroup, static_cast<void(QButtonGroup::*)(int)>(&QButtonGroup::buttonPressed), this, &AnnotationsController::controlChanged);
    #endif // _QT6_COMPAT

    connect(m_GhostButton, &QPushButton::toggled, this, &AnnotationsController::ghostingToggled);
    connect(m_GhostFramesSlider, &FramelessSlider::sliderReleased, this, &AnnotationsController::ghostFramesChanged);
}

void AnnotationsController::Setup()
{
    m_SizeSlider->SetMinimum(2);
    m_SizeSlider->SetMaximum(14);
    m_SizeSlider->SetValue(2);

    m_OpacitySlider->SetMaximum(10);
    m_OpacitySlider->SetMinimum(1);
    m_OpacitySlider->SetValue(10);

    m_GhostFramesSlider->SetMaximum(10);
    m_GhostFramesSlider->SetMinimum(1);
    m_GhostFramesSlider->SetValue(5);

    m_PointerButton->setChecked(true);
}

void AnnotationsController::ShowSizeSlider()
{
    /* Show the Popup with the Slider */
    m_SizeSlider->show();
    /**
     * Move next to the Size button such that its on the left of the button 
     * (cuz the annotation controls are right most)
     * and at the center in terms of height
     */
    m_SizeSlider->move(m_SizeAdjuster->mapToGlobal(
        QPoint(-m_SizeSlider->width(), (m_SizeAdjuster->height() - m_SizeSlider->height()) * 0.5)
    ));
}

void AnnotationsController::ShowOpacitySlider()
{
    m_OpacitySlider->show();
    m_OpacitySlider->move(m_OpacityAdjuster->mapToGlobal(
        QPoint(-m_OpacitySlider->width(), (m_OpacityAdjuster->height() - m_OpacitySlider->height()) * 0.5)
    ));
}

void AnnotationsController::ShowGhostSettings()
{
    m_GhostFramesSlider->show();
    m_GhostFramesSlider->move(m_GhostAdjuster->mapToGlobal(
        QPoint(-m_GhostFramesSlider->width(), (m_GhostAdjuster->height() - m_GhostFramesSlider->height()) * 0.5)
    ));
}

VOID_NAMESPACE_CLOSE
