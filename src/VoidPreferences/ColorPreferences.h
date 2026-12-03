// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_COLOR_PREFERENCES_H
#define _VOID_COLOR_PREFERENCES_H

/* Qt */
#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QLayout>
#include <QPushButton>

/* Internal */
#include "Definition.h"
#include "Preference.h"

VOID_NAMESPACE_OPEN

class ColorPreferences : public BasicPreference
{
public:
    ColorPreferences(QWidget* parent = nullptr);

    void Reset() override;
    void Save() override;

private: /* Members */
    QGridLayout* m_Layout;

    QComboBox* m_ConfigCombo;
    QLineEdit* m_FileEdit;
    QPushButton* m_ChooseButton;

private: /* Methods */
    void Build();
    void Setup();
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_COLOR_PREFERENCES_H
