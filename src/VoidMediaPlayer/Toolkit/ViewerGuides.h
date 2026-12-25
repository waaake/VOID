// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VIEWER_GUIDES_CONTROLLER_H
#define _VIEWER_GUIDES_CONTROLLER_H

/* Qt */
#include <QCheckBox>
#include <QLayout>
#include <QSlider>
#include <QWidget>
#include <QToolButton>

/* Internal */
#include "Definition.h"
#include "FrameGuide.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidQExtensions/Dialog.h"
#include "VoidQExtensions/PushButton.h"

VOID_NAMESPACE_OPEN

class ViewerGuidesSelector;

class ViewerGuidesController : public QWidget
{
    Q_OBJECT
public:
    explicit ViewerGuidesController(QWidget* parent = nullptr);
    ~ViewerGuidesController();

signals:
    void viewerGuidesChanged(Renderer::ViewerGuides*);

private:
    Renderer::ViewerGuides m_Guides;

    QVBoxLayout* m_Layout;
    QToolButton* m_GuidesButton;

    ViewerGuidesSelector* m_GuidesSelector;

private:
    void Setup();
};

class GuideSwitch : public QToolButton
{
    Q_OBJECT
public:
    explicit GuideSwitch(FrameGuide& guide, QWidget* parent = nullptr);
    FrameGuide Guide() const { return m_Guide; }
private:
    FrameGuide m_Guide;

private:
    void Setup();
};

class ViewerGuidesSelector : public TranslucentDialog
{
    Q_OBJECT
public:
    explicit ViewerGuidesSelector(Renderer::ViewerGuides& guides, QWidget* parent = nullptr);
    ~ViewerGuidesSelector();

signals:
    void updated();

private:
    QVBoxLayout* m_Layout;
    QGridLayout* m_GuideGrid;

    Renderer::ViewerGuides& m_Guides;
    QCheckBox* m_TitleSafe;
    QCheckBox* m_ActionSafe;
    QSlider* m_OpacitySlider;
    QSlider* m_GridOpacitySlider;
    ColorSelectionButton* m_GuideColorButton;
    ColorSelectionButton* m_TitleSafeColorButton;
    ColorSelectionButton* m_ActionSafeColorButton;

private:
    void Build();
    void Setup();
    void SetupGuides();
    void ResetGuides();
    QColor ToQColor(const glm::vec3& color) const;
    glm::vec3 ToVec3Color(const QColor& color) const;
};

VOID_NAMESPACE_CLOSE

#endif // _VIEWER_GUIDES_CONTROLLER_H
