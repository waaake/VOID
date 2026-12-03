set(SOURCES
    # Editor Controls
    Editor/Controls/Field.cpp

    # Editors
    Editor/Color.cpp
    Editor/Editor.cpp
    Editor/Effects.cpp
    Editor/Media.cpp
    Editor/ParamEditor.cpp
    Editor/Properties.cpp
    Editor/RangedParamEditor.cpp
    Editor/Sequence.cpp
    Editor/TagEditor.cpp

    # Elements
    Elements/Framerate.cpp

    Tools/Models/SnapshotModel.cpp

    # Tools
    Tools/Delegates/LogDelegate.cpp
    Tools/SnapshotBox.cpp
    Tools/Task.cpp
    Tools/TaskView.cpp
    Tools/LogWindow.cpp
)

# Windows needs the headers to be able to link against the meta object generated for the Q_OBJECT translations
if (WIN32)
    list(APPEND SOURCES
        ../VoidColor/ColorEngine.h
        ../VoidObjects/Effects/Effects.h
        ../VoidObjects/Core/Entity.h
        ../VoidObjects/Core/Task.h
        ../VoidObjects/Media/MediaClip.h
        ../VoidObjects/Media/Tag.h
        ../VoidObjects/Models/Framerate.h
        ../VoidObjects/Models/TagModel.h
        ../VoidObjects/Models/TagMetadataModel.h
        ../VoidObjects/Sequence/Sequence.h
        ../VoidObjects/Sequence/Track.h
        ../VoidObjects/Sequence/TrackItem.h
        ../VoidQExtensions/Frame.h
        ../VoidQExtensions/LineEdit.h
        ../VoidQExtensions/PushButton.h
        ../VoidQExtensions/Slider.h
        ../VoidQExtensions/Table.h
    )
endif()

add_library(
    VoidToolbox
    SHARED
    ${SOURCES}
)

target_include_directories(
    VoidToolbox
    PRIVATE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

target_link_libraries(
    VoidToolbox
    PUBLIC
    VoidColor
    VoidCore
    VoidObjects
    VoidQExtensions
)

target_link_libraries(
    VoidToolbox
    PRIVATE
    Qt::Core
    Qt::Widgets
)

# Export symbols
target_compile_definitions(VoidToolbox PRIVATE VOID_LIB)
