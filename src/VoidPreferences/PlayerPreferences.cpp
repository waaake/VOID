// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "PlayerPreferences.h"
#include "VoidObjects/Preferences/Preferences.h"

VOID_NAMESPACE_OPEN

PlayerPreferences::PlayerPreferences(QWidget* parent)
    : BasicPreference(parent)
{
    Build();
    Setup();
}

void PlayerPreferences::Reset()
{
    VoidPreferences& pref = VoidPreferences::Instance();
    int index = pref.GetSetting(Settings::MissingFramesHandler).toInt();
    m_MissingFramesBox->setCurrentIndex(index);

    index = pref.GetSetting(Settings::Background).toInt();
    m_BackgroundBox->setCurrentIndex(index);
}

void PlayerPreferences::Save()
{
    VoidPreferences& pref = VoidPreferences::Instance();
    pref.Set(Settings::MissingFramesHandler, QVariant(m_MissingFramesBox->currentIndex()));
    pref.Set(Settings::Background, QVariant(m_BackgroundBox->currentIndex()));
}

void PlayerPreferences::Build()
{
    m_Layout = new QGridLayout(this);

    m_MissingFramesDescription = new QLabel("This setting describes the behaviour of the player on how to handle missing frames.\n\n\
 Error: Shows an error on the viewer when a missing frame is player.\n\
 Black Frame: Player shows a Black frame for the missing frame.\n\
 Nearest: Player sets the last nearest frame for a missing frame.\n");

    m_MissingFramesLabel = new QLabel("Handle Missing Frames as");
    m_MissingFramesBox = new QComboBox;

    m_BackgroundBox = new QComboBox;

    m_Layout->addWidget(m_MissingFramesDescription, 0, 0, 1, 3);
    m_Layout->addWidget(m_MissingFramesLabel, 1, 0);
    m_Layout->addWidget(m_MissingFramesBox, 1, 1);

    m_Layout->addWidget(new QLabel("Default Viewer Background"), 2, 0);
    m_Layout->addWidget(m_BackgroundBox, 2, 1);

    m_Layout->setRowStretch(3, 1);
}

void PlayerPreferences::Setup()
{
    m_MissingFramesBox->addItems({ "Error", "Black Frame", "Nearest" });
    m_BackgroundBox->addItems({ "Solid Black", "Checker" });
}

VOID_NAMESPACE_CLOSE
