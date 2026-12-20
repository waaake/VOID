// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_MEDIA_CLIP_H
#define _VOID_MEDIA_CLIP_H

/* STD */
#include <atomic>
#include <memory>
#include <unordered_map>
#include <vector>

/* Qt */
#include <QColor>
#include <QPixmap>
#include <QRunnable>

/* Internal */
#include "Definition.h"
#include "VoidCore/Media/Media.h"
#include "VoidObjects/VoidObject.h"
#include "VoidObjects/Core/Entity.h"
#include "VoidObjects/Models/TagModel.h"
#include "VoidRenderCore/Internal/RenderTypes.h"

VOID_NAMESPACE_OPEN

/* Forward Declaration for typedef */
class MediaClip;
typedef std::shared_ptr<MediaClip> SharedMediaClip;
class Effect;

class VOID_API MediaClip : public ProjectEntity, public Media
{
    Q_OBJECT
public:
    MediaClip(Core::Project* project = nullptr);
    MediaClip(const MediaStruct& mstruct, Core::Project* project = nullptr);
    MediaClip(MediaStruct& mstruct, Core::Project* project = nullptr);
    MediaClip(const std::string& basepath,
            const std::string& name,
            const std::string& extension,
            Core::Project* project = nullptr
    );
    MediaClip(const std::string& basepath,
            const std::string& name,
            const std::string& extension,
            v_frame_t start,
            v_frame_t end,
            unsigned int padding,
            Core::Project* project = nullptr
    );
    MediaClip(const std::string& basepath,
            const std::string& name,
            const std::string& extension,
            v_frame_t start,
            v_frame_t end,
            unsigned int padding,
            const std::vector<v_frame_t>& missing,
            Core::Project* project = nullptr
    );
    virtual ~MediaClip();

    std::string Name() const override { return Media::Name(); }
    std::string Extension() const override { return Media::Extension(); }
    MFrameRange FrameRange() const override { return MFrameRange(m_FirstFrame, m_LastFrame, m_Framerate); }
    double Framerate() const override { return Media::Framerate(); }
    int Channels() const override { return Media::Channels(); };

    void Cache(v_frame_t frame);
    void Clear(v_frame_t frame);
    void Clear();

    /* Add Annotation for a Frame */
    void SetAnnotation(const v_frame_t frame, const Renderer::SharedAnnotation& annotation);
    /* Remove Anotation for the frame */
    void RemoveAnnotation(const v_frame_t frame);

    bool AddTag(const std::string& name);
    bool AddTag(const std::string& name, const TagMetaStruct& metadata);
    bool InsertTag(const std::string& name, int index);
    bool InsertTag(const std::string& name, int index, const TagMetaStruct& metadata);
    void InsertTag(Tag* tag, int index);
    void RemoveTag(const QModelIndex& index);
    void RemoveTag(int row);

    Tag* TagAt(int row) const { return m_TagModel->TagAt(row); }
    Tag* TagAt(const QModelIndex& index) const { return m_TagModel->TagAt(index); }

    void ClearTags();

    Effect* CreateEffect(const std::string& type);
    bool RemoveEffect(const std::string& name);
    void ClearEffects();
    inline bool HasEffects() const { return !m_Effects.empty(); }

    inline const std::vector<Tag*>& Tags() const { return m_TagModel->Tags(); }
    bool HasTags() const override { return m_TagModel->HasTags(); }
    inline TagModel* TagsModel() const { return m_TagModel; }

    bool HasAudio() const override { return Media::HasAudio(); }

    void SetInputColorspace(const std::string& colorspace);
    
    /**
     * Returns the Annotation for the frame 
     * nullptr if the annotation isn't found
     */
    Renderer::SharedAnnotation Annotation(const v_frame_t frame) const;
    void GhostAnnotations(v_frame_t frame, unsigned int count, Renderer::SharedAnnotationGhosts& ghosts) const;
    std::vector<int> AnnotatedFrames() const;
    const std::vector<Effect*>& Effects() const { return m_Effects; }
    const std::unordered_map<v_frame_t, Renderer::SharedAnnotation>& Annotations() const { return m_Annotations; }

    QPixmap Thumbnail() override;

    void Serialize(rapidjson::Value& out, rapidjson::Document::AllocatorType& allocator) const override;
    void Serialize(std::ostream& out) const override;

    void Deserialize(const rapidjson::Value& in) override;
    void Deserialize(std::istream& in) override;

    const char* TypeName() const override { return "Media"; }

    /**
     * @brief Evaluates any effects added onto the Media, and updates the
     * image buffer with effect applied on the original image data.
     * 
     * @param frame Frame number.
     */
    const FloatImage Evaluate(v_frame_t frame);

signals: /* Signals defining any change that has happened */
    // /*
    //  * Emitted when a frame is cached
    //  * The cache could happen when the media cache operation is run continuously on a thread
    //  * Or if the frame is queried by the viewport
    //  */
    // void frameCached(v_frame_t frame);
    // void frameUncached(v_frame_t frame);

    // Emitted before an effect gets deleted
    void effectAboutToBeRemoved(const std::string&);

private: /* Members */
    /**
     * This struct saves the Annotations for the frames
     * Each Shared Annotation Pointer is mapped to a frame (as simple as it can be :D)
     */
    std::unordered_map<v_frame_t, Renderer::SharedAnnotation> m_Annotations;
    std::vector<Effect*> m_Effects;

    QColor m_Color;
    QPixmap m_Thumbnail;
    TagModel* m_TagModel;
    std::atomic_bool m_Working;

private: /* Methods */
    void ReadThumbnail();
    // QPixmap DefaultThumbnail();
    QPixmap FetchThumbnail();

private: /* Classes */
    class MediaThumbnailCacheRunner : public QRunnable
    {
    public:
        MediaThumbnailCacheRunner(MediaClip* clip) : m_Clip(clip) {}
        inline void run() override
        {
            if (m_Clip)
                m_Clip->ReadThumbnail();
        }

    private:
        MediaClip* m_Clip;
    };
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_MEDIA_CLIP_H
