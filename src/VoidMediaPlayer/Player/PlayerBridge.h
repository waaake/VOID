// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _PLAYER_BRIDGE_H
#define _PLAYER_BRIDGE_H

/* Qt */
#include <QObject>

/* Internal */
#include "Definition.h"
#include "Player.h"
#include "VoidMenuSystem/MenuSystem.h"
#include "VoidTimeline/TimelineController.h"

VOID_NAMESPACE_OPEN

class ColorEngine;

class VOID_API PlayerBridge : public QObject
{
    Q_OBJECT

    PlayerBridge();
public:
    ~PlayerBridge();

    PlayerBridge(const PlayerBridge&) = delete;
    PlayerBridge(PlayerBridge&&) = delete;

    PlayerBridge& operator=(const PlayerBridge&) = delete;
    PlayerBridge& operator=(PlayerBridge&&) = delete;

    static PlayerBridge& Instance();
    Player* NewPlayer();
    inline Player* ActivePlayer() const { return m_Player; }
    inline ViewerBuffer* ActiveViewer() const { return m_Player->ActiveViewer(); }
    TimelineController* TimeController() { return m_TimelineController; }

    /// Temp
    void SetDisplay(const std::string& display);
    ColorEngine* ColorController() { return m_ColorEngine; }

    void InitMenu(MenuSystem* menuSystem);
    inline void Clear() { m_Player->Clear(); }
    inline void Refresh() { m_Player->Refresh(); }

    void SetMedia(const SharedMediaClip& media);
    void SetMedia(const SharedMediaClip& media, const PlayerViewBuffer& buffer);
    void SetMedia(const std::vector<SharedMediaClip>& media);
    void SetMedia(const std::vector<SharedMediaClip>& media, const PlayerViewBuffer& buffer);
    void SetSequence(const SharedPlaybackSequence& sequence);

    inline void SetPlaylist(Playlist* playlist) { m_Player->SetPlaylist(playlist); }
    inline void ClearQueue() { m_Playlist->Clear(); }
    void AddToQueue(const SharedMediaClip& media, bool refresh = true);
    void AddToQueue(const std::vector<SharedMediaClip>& media, bool refresh = true);
    void SetGrid(const std::vector<SharedMediaClip>& media);
    
    inline void SetGrid(Playlist* playlist) { m_Player->SetGrid(playlist); }
    void SetGridColumns(int columns) { m_Player->SetGridColumns(columns); }
    void SetGridRows(int rows) { m_Player->SetGridRows(rows); }
    int GridRows() const { return m_Player->GridRows(); }
    int GridColumns() const { return m_Player->GridColumns(); }

    float PeelFactor() const { return m_Player->PeelFactor(); }
    void SetPeelFactor(float factor) { m_Player->SetPeelFactor(factor); }

    void SetVolume(int volume) { m_Player->SetVolume(volume); }

    inline void ResetPlaylistMedia() { m_Player->ResetPlaylistMedia(); }
    inline void ResetMediaLayer(const std::string& layer) { m_Player->ResetLayer(layer); }
    inline void RefreshMedia(const SharedMediaClip& media, bool recache = false) { m_Player->MediaUpdated(media, recache); }

    inline void ResumeCache() { m_Player->ResumeCache(); }
    inline void DisableCache() { m_Player->DisableCache(); }
    inline void StopCache() { m_Player->StopCache(); }
    inline void Recache() { m_Player->Recache(); }
    inline void ClearCache() { m_Player->ClearCache(); }

    inline void PlayForwards() { m_TimelineController->PlayForwards(); }
    inline void PlayBackwards() { m_TimelineController->PlayBackwards(); }
    inline void Stop() { m_TimelineController->Stop(); }

    inline void NextFrame() { m_TimelineController->NextFrame(); }
    inline void PreviousFrame() { m_TimelineController->PreviousFrame(); }
    inline void MoveToStart() { m_TimelineController->MoveToStart(); }
    inline void MoveToEnd() { m_TimelineController->MoveToEnd(); }
    inline void ResetInFrame() { m_TimelineController->ResetInFrame(); }
    inline void ResetOutFrame() { m_TimelineController->ResetOutFrame(); }
    inline void ResetRange() { m_TimelineController->ResetRange(); }
    inline void EditFramerate() { m_TimelineController->EditFramerate(); }

    inline void InspectCurrentMetadata() { m_Player->InspectCurrentMetadata(); }
    inline void ToggleChannels(int channel) { m_Player->ToggleChannels(channel); }

    inline void ZoomIn() { m_Player->ZoomIn(); }
    inline void ZoomOut() { m_Player->ZoomOut(); }
    inline void ZoomToFit() { m_Player->ZoomToFit(); }
    inline void SetFullscreen() { m_Player->SetRendererFullscreen(); }
    inline void ExitFullscreen() { m_Player->ExitFullscreenRenderer(); }

    inline void RenderCurrentFrame() { m_Player->RenderCurrentFrame(); }
    inline void RenderAnnotatedFrames() { m_Player->RenderAnnotatedFrames(); }
    inline void TranscodeMedia() { m_Player->TranscodeMedia(); }

signals:
    void playComponentUpdated(const PlayableComponent&);

private: /* Members */
    Player* m_Player;
    Playlist* m_Playlist;
    TimelineController* m_TimelineController;
    ColorEngine* m_ColorEngine;
};

#define _PlayerBridge PlayerBridge::Instance()

VOID_NAMESPACE_CLOSE

#endif // _PLAYER_BRIDGE_H
