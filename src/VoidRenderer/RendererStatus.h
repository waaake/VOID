// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_RENDERER_STATUS_BAR_H
#define _VOID_RENDERER_STATUS_BAR_H

/* Qt */
#include <QHBoxLayout>
#include <QLabel>
#include <QWidget>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

class ColorWidget : public QWidget
{
public:
    ColorWidget(QWidget* parent = nullptr);
    void SetColor(const QColor& color);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QColor m_CurrentColor;
};

class RendererStatusBar : public QWidget
{
public:
    RendererStatusBar(QWidget* parent = nullptr);
    virtual ~RendererStatusBar();

    void SetRenderResolution(const int width, const int height);
    void SetMouseCoordinates(const int x, const int y);
    void SetColorValues(const float r, const float g, const float b, const float a);

    float* Color() { return m_Color; }
    void ResetColor() { SetColorValues(m_Color[0], m_Color[1], m_Color[2], m_Color[3]); }

private: /* Members */
    QHBoxLayout* m_Layout;

    /* Layout needs to be grouped so that size changes don't affect the center elements */
    QHBoxLayout* m_LeftLayout;
    QHBoxLayout* m_RightLayout;

    /* Input Details */
    QLabel* m_ResolutionLabel;
    QLabel* m_ResolutionValue;

    /* X-Y Mouse Coords */
    QLabel* m_XLabel;
    QLabel* m_XValue;
    
    QLabel* m_YLabel;
    QLabel* m_YValue;

    /* Color Values */
    ColorWidget* m_ColorPreview;

    QLabel* m_RValue;
    QLabel* m_GValue;
    QLabel* m_BValue;
    QLabel* m_AValue;

    float m_Color[4];

private: /* Methods */
    void Build();
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_RENDERER_STATUS_BAR_H
