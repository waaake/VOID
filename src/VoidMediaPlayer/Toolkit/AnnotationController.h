// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_ANNOTATION_CONTROLLER_H
#define _VOID_ANNOTATION_CONTROLLER_H

/* Qt */
#include <QLayout>
#include <QPushButton>
#include <QButtonGroup>
#include <QWidget>

/* Internal */
#include "QDefinition.h"
#include "VoidQExtensions/PushButton.h"
#include "VoidQExtensions/Slider.h"

VOID_NAMESPACE_OPEN

class AnnotationsController : public QWidget
{
    Q_OBJECT
public:
    AnnotationsController(QWidget* parent = nullptr);
    ~AnnotationsController();

signals:
    void cleared();
    /**
     * Gets emitted when a control has been selected
     * this indicates the Renderer to change the DrawType
     * e.g. when brush is selected and drawn with
     * later eraser was selected to update the DrawType on the Renderer
     */
    void controlChanged(const int);

    void colorChanged(const QColor&);
    void brushSizeChanged(const int);
    void opacityChanged(float opacity);
    void ghostingToggled(bool);
    void ghostFramesChanged(int);

private: /* Members */
    QVBoxLayout* m_Layout;

    // Group actions for annotations
    QButtonGroup* m_AnnotationGroup;
   
    FramelessSlider* m_SizeSlider;
    FramelessSlider* m_OpacitySlider;
    FramelessSlider* m_GhostFramesSlider;
    
    HighlightToggleButton* m_PointerButton;
    HighlightToggleButton* m_BrushButton;
    HighlightToggleButton* m_TextButton;
    HighlightToggleButton* m_EraserButton;
    QPushButton* m_ClearButton;
    ColorSelectionButton* m_ColorButton;
    QPushButton* m_SizeAdjuster;
    QPushButton* m_OpacityAdjuster;

    HighlightToggleButton* m_GhostButton;
    QPushButton* m_GhostAdjuster;

private: /* Methods */
    void Build();
    void Connect();
    void Setup();
    void ShowSizeSlider();
    void ShowOpacitySlider();
    void ShowGhostSettings();
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_ANNOTATION_CONTROLLER_H
