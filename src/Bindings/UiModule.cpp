// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <sstream>

/* Pybind11 */
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>

/* Internal */
#include "Definition.h"
#include "VoidBridge/Globals.h"
#include "VoidColor/ColorEngine.h"
#include "VoidCore/Serialization.h"
#include "VoidEngine/Engine/Globals.h"
#include "VoidMediaPlayer/Core/ViewerBuffer.h"
#include "VoidMediaPlayer/Media/MediaBridge.h"
#include "VoidMediaPlayer/Media/MetadataViewer.h"
#include "VoidMediaPlayer/Player/PlayerBridge.h"
#include "VoidMediaPlayer/Project/Project.h"
#include "VoidObjects/Viewer/Guides.h"
#include "VoidSequencer/Sequencer.h"

VOID_NAMESPACE_OPEN

namespace py = pybind11;

namespace bindings {

void BindUi(py::module_& m)
{
    m.doc() = "Void UI Module.";

    m.def("active_player", &UIGlobals::GetActivePlayer, py::return_value_policy::reference);
    m.def("active_project", []() { return static_cast<Core::Project*>(_MediaBridge.ActiveProject()); }, py::return_value_policy::reference);
    m.def("load_project", [](const std::string& path) { _MediaBridge.Load(path); }, py::arg("path"));
    m.def("metadata_viewer", &UIGlobals::GetMetadataViewer, py::return_value_policy::reference);
    m.def("sequencer", &UIGlobals::GetSequencer, py::return_value_policy::reference);
    m.def("menu_system", &UIGlobals::InternalMenuSystem, py::return_value_policy::reference);
    m.def("player_controller", &PlayerBridge::Instance, py::return_value_policy::reference);
    m.def("create_effect", [](const SharedMediaClip& media, const std::string& type) -> void
    {
        _MediaBridge.CreateEffect(media, type); 
    }, py::arg("media"), py::arg("type"));

    auto register_action = []
    (const std::string& m, const std::string& action, std::function<void()> f, const std::string& shortcut = "") -> void
    {
        UIGlobals::InternalMenuSystem()->RegisterAction(m, action, f, shortcut);
    };

    m.def(
        "register_action",
        register_action,
        py::arg("menu"),
        py::arg("action"),
        py::arg("function"),
        py::arg("shortcut") = ""
    );

    m.def(
        "register_viewer_guide",
        [](float w, float h, float titlesafe, float actionsafe) -> void
        {
            auto* registry = EngineGlobals::GetViewerGuideRegistry();

            FrameGuide g({w, h}, titlesafe, actionsafe);
            registry->Register(g);
        },
        py::arg("aspect_width"),
        py::arg("aspect_height"),
        py::arg("title_safe"),
        py::arg("action_safe")
    );

    /* PlayerBridge -- PlayerController */
    py::class_<PlayerBridge>(m, "PlayerController")
        .def("play_forwards", &PlayerBridge::PlayForwards)
        .def("play_backwards", &PlayerBridge::PlayBackwards)
        .def("stop", &PlayerBridge::Stop)
        .def("next_frame", &PlayerBridge::NextFrame)
        .def("previous_frame", &PlayerBridge::PreviousFrame)
        .def("move_to_start", &PlayerBridge::MoveToStart)
        .def("move_to_end", &PlayerBridge::MoveToEnd)
        .def("resume_cache", &PlayerBridge::ResumeCache)
        .def("disable_cache", &PlayerBridge::DisableCache)
        .def("stop_cache", &PlayerBridge::StopCache)
        .def("recache", &PlayerBridge::Recache)
        .def("clear_cache", &PlayerBridge::ClearCache)
        .def("set_media",
            py::overload_cast<const SharedMediaClip&>(&PlayerBridge::SetMedia),
            py::arg("media_clip"))
        .def("set_media",
            py::overload_cast<const SharedMediaClip&, const PlayerViewBuffer&>(&PlayerBridge::SetMedia),
            py::arg("media_clip"), py::arg("buffer"))
        .def("set_media",
            py::overload_cast<const std::vector<SharedMediaClip>&>(&PlayerBridge::SetMedia),
            py::arg("media_list"))
        .def("set_media",
            py::overload_cast<const std::vector<SharedMediaClip>&, const PlayerViewBuffer&>(&PlayerBridge::SetMedia),
            py::arg("media_list"), py::arg("buffer"))
        .def("set_sequence", &PlayerBridge::SetSequence, py::arg("sequence"))
        .def("set_grid_rows", &PlayerBridge::SetGridRows, py::arg("rows"))
        .def("set_grid_columns", &PlayerBridge::SetGridColumns, py::arg("columns"))
        .def("active_viewer", &PlayerBridge::ActiveViewer, py::return_value_policy::reference)
        .def("set_volume", &PlayerBridge::SetVolume, py::arg("volume"))
        .def("reset_media_layer", &PlayerBridge::ResetMediaLayer, py::arg("layer"))
        .def("color_engine", &PlayerBridge::ColorController, py::return_value_policy::reference_internal);

    /* Viewer Buffer */
    py::class_<ViewerBuffer>(m, "Viewer")
        .def("__repr__", [](py::handle h)
        {   
            const ViewerBuffer& v = h.cast<ViewerBuffer&>();
            std::stringstream ss;
            ss << "Viewer <" << v.Name() << " at 0x" << std::hex << reinterpret_cast<uintptr_t>(h.ptr()) << ">";
            return ss.str();
        })
        .def("active", &ViewerBuffer::Active)
        .def("set_active", &ViewerBuffer::SetActive, py::arg("active"))
        .def("active_media", &ViewerBuffer::Media, py::arg("frame"), py::return_value_policy::reference)
        .def("media", &ViewerBuffer::GetMediaClip, py::return_value_policy::reference);

    /* PlayerViewBuffer */
    py::enum_<PlayerViewBuffer>(m, "PlayerViewBuffer")
        .value("A", PlayerViewBuffer::A)
        .value("B", PlayerViewBuffer::B)
        .export_values();

    /* Metadata Viewer */
    py::class_<MetadataViewer>(m, "MetadataViewer")
        .def("set_from_media", &MetadataViewer::SetFromMedia)
        .def("set_metadata", &MetadataViewer::SetMetadata);

    py::class_<SequencerTimeline>(m, "Sequencer")
        .def("active_sequence", &SequencerTimeline::ActiveSequence, py::return_value_policy::reference)
        .def("set_sequence", &SequencerTimeline::SetSequence, py::arg("sequence"))
        .def("razor_at", static_cast<void (SequencerTimeline::*)(v_frame_t)>(&SequencerTimeline::RazorAt), py::arg("frame"))
        .def("razor_at", static_cast<void (SequencerTimeline::*)(const SharedPlaybackSequence&, v_frame_t)>(&SequencerTimeline::RazorAt), py::arg("sequence"), py::arg("frame"))
        .def("razor_at", static_cast<void (SequencerTimeline::*)(const SharedPlaybackTrack&, v_frame_t)>(&SequencerTimeline::RazorAt), py::arg("track"), py::arg("frame"))
        .def("merge_cut", &SequencerTimeline::MergeCut, py::arg("track"), py::arg("frame"))
        .def("trim_item_head", &SequencerTimeline::TrimItemHead, py::arg("item"), py::arg("handle"))
        .def("trim_item_tail", &SequencerTimeline::TrimItemTail, py::arg("item"), py::arg("handle"))
        .def("set_reference_media",
            static_cast<bool (SequencerTimeline::*)(const SharedMediaClip&)>(&SequencerTimeline::SetReferenceMedia),
            py::arg("media")
        )
        .def("set_reference_media",
            static_cast<bool (SequencerTimeline::*)(const SharedMediaClip&, const SharedPlaybackSequence&)>(&SequencerTimeline::SetReferenceMedia),
            py::arg("media"),
            py::arg("sequence")
        );
    
    /* Menu System */
    py::class_<MenuSystem>(m, "MenuSystem")
        .def("add_menu", [](MenuSystem* self, const std::string& name) { self->AddMenu(name); }, py::arg("name"))
        .def("register_action", &MenuSystem::RegisterAction, py::arg("menu"), py::arg("action"), py::arg("function"), py::arg("shortcut") = "");
}

} // namespace bindings

VOID_NAMESPACE_CLOSE
