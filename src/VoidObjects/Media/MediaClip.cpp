// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QPixmap>

/* Internal */
#include "MediaClip.h"
#include "VoidCore/Logging.h"
#include "VoidCore/Processors/ImageProcessor.h"
#include "VoidObjects/Core/Threads.h"
#include "VoidObjects/Effects/Bridge.h"
#include "VoidObjects/Project/Project.h"

VOID_NAMESPACE_OPEN

MediaClip::MediaClip(Core::Project* project)
    : ProjectEntity({93, 150, 163}, project)
    , Media()
    , m_Thumbnail()
    , m_Working(false)
{
    VOID_LOG_INFO("Clip Created: {0}", Vuid());
    m_TagModel = new TagModel(this);
}

MediaClip::MediaClip(const MediaStruct& mstruct, Core::Project* project)
    : ProjectEntity({93, 150, 163}, project)
    , Media(mstruct)
    , m_Thumbnail()
    , m_Working(false)
{
    VOID_LOG_INFO("Clip Created: {0}", Vuid());
    m_TagModel = new TagModel(this);
}

MediaClip::MediaClip(MediaStruct& mstruct, Core::Project* project)
    : ProjectEntity({93, 150, 163}, project)
    , Media(mstruct)
    , m_Thumbnail()
    , m_Working(false)
{
    VOID_LOG_INFO("Clip Created: {0}", Vuid());
    m_TagModel = new TagModel(this);
}

MediaClip::MediaClip(const std::string& basepath,
        const std::string& name,
        const std::string& extension,
        Core::Project* project
    )
    : ProjectEntity({93, 150, 163}, project)
    , Media(basepath, name, extension)
    , m_Thumbnail()
    , m_Working(false)
{
    VOID_LOG_INFO("Clip Created: {0}", Vuid());
    m_TagModel = new TagModel(this);
}

MediaClip::MediaClip(const std::string& basepath,
        const std::string& name,
        const std::string& extension,
        v_frame_t start,
        v_frame_t end,
        unsigned int padding,
        Core::Project* project
    )
    : ProjectEntity({93, 150, 163}, project)
    , Media(basepath, name, extension, start, end, padding)
    , m_Thumbnail()
    , m_Working(false)
{
    VOID_LOG_INFO("Clip Created: {0}", Vuid());
    m_TagModel = new TagModel(this);
}

MediaClip::MediaClip(const std::string& basepath,
        const std::string& name,
        const std::string& extension,
        v_frame_t start,
        v_frame_t end,
        unsigned int padding,
        const std::vector<v_frame_t>& missing,
        Core::Project* project
    )
    : ProjectEntity({93, 150, 163}, project)
    , Media(basepath, name, extension, start, end, padding, missing)
    , m_Thumbnail()
    , m_Working(false)
{
    VOID_LOG_INFO("Clip Created: {0}", Vuid());
    m_TagModel = new TagModel(this);
}

MediaClip::~MediaClip()
{
    m_TagModel->deleteLater();
    delete m_TagModel;
    m_TagModel = nullptr;

    ClearEffects();
}

QPixmap MediaClip::Thumbnail()
{
    /**
     * Since the thumbnail caching is on another thread, we don't know when it might be available
     * in case it's not yet read, use the default thumbnail, once the thumbnail is updated the updated
     * signal will force the model to requery the thumbnail and that's when the actual thumbnail is returned
     */
    return m_Thumbnail.isNull() ? FetchThumbnail() : m_Thumbnail;
}

void MediaClip::ReadThumbnail()
{
    if (!Valid())
        return;

    /// Fetch internal details about the media
    m_Reader->FetchInfo();

    UInt8Image image = VOID_NAMESPACE::Image<unsigned char>::Create();
    Media::Thumbnail(image);

    QPixmap frame;
    frame = std::move(QPixmap::fromImage(QImage(
        image->Pixels(),
        image->width,
        image->height,
        (image->channels == 3) ? QImage::Format_RGB888 : QImage::Format_RGBA8888
    )));

    // Fallback to default thumbnail if we can't read the frame from the Media
    if (frame.isNull())
    {
        frame = DefaultThumbnail();
        VOID_LOG_WARN("Unable to fetch image from the Media, using default");
    }

    m_Thumbnail = std::move(frame.scaledToWidth(400, Qt::SmoothTransformation));
    // Clear the data for when required
    // im->Clear();

    m_Working.store(false);
    emit updated();
}

QPixmap MediaClip::FetchThumbnail()
{
    if (m_Thumbnail.isNull() && !m_Working.load())
    {
        ThreadPool::Instance().start(new MediaThumbnailCacheRunner(this));
        m_Working.store(true);
    }

    return DefaultThumbnail();
}

void MediaClip::SetInputColorspace(const std::string& colorspace)
{
    MediaColor* color = m_Reader->ColorInfo();
    color->colorspace = Colorspace::Custom;
    color->custom = colorspace;
}

Renderer::SharedAnnotation MediaClip::Annotation(const v_frame_t frame) const
{
    if (m_Annotations.contains(frame))
        return m_Annotations.at(frame);

    return nullptr;
}

Renderer::GhostedAnnotations MediaClip::GhostAnnotations(v_frame_t frame, int delta) const
{
    Renderer::GhostedAnnotations ret;
    ret.Reserve(delta);

    for (int f = frame - delta; f < frame; ++f)
    {
        if (m_Annotations.contains(frame))
            ret.AddPrevious(m_Annotations.at(frame));
    }

    for (int f = frame + 1; f <= frame + delta; ++f)
    {
        if (m_Annotations.contains(frame))
            ret.AddNext(m_Annotations.at(frame));
    }

    return ret;
}

/* Add Annotation for a Frame */
void MediaClip::SetAnnotation(const v_frame_t frame, const Renderer::SharedAnnotation& annotation)
{
    m_Annotations[frame] = annotation;
    emit updated();

    VOID_LOG_INFO("Annotation Added. Frame {0}", frame);
}

void MediaClip::RemoveAnnotation(const v_frame_t frame)
{
    /**
     * Remove Annotation at frame
     * Since the map holds a shared pointer to the Annotation, which should get
     * deleted as there are no more references to it
     */
    m_Annotations.erase(frame);
    emit updated();

    VOID_LOG_INFO("Annotation Removed. Frame {0}", frame);
}

bool MediaClip::AddTag(const std::string& name)
{
    if (m_TagModel->AddTag(name))
    {
        emit updated();
        return true;
    }

    return false;
}

bool MediaClip::AddTag(const std::string& name, const TagMetaStruct& metadata)
{
    if (m_TagModel->AddTag(name, metadata))
    {
        emit updated();
        return true;
    }

    return false;
}

bool MediaClip::InsertTag(const std::string& name, int index)
{
    if (m_TagModel->InsertTag(name, index))
    {
        emit updated();
        return true;
    }

    return false;
}

bool MediaClip::InsertTag(const std::string& name, int index, const TagMetaStruct& metadata)
{
    if (m_TagModel->InsertTag(name, index, metadata))
    {
        emit updated();
        return true;
    }

    return false;
}

void MediaClip::InsertTag(Tag* tag, int index)
{
    m_TagModel->InsertTag(tag, index);
    emit updated();
}

void MediaClip::RemoveTag(const QModelIndex& index)
{
    m_TagModel->RemoveTag(index);
    emit updated();
}

void MediaClip::RemoveTag(int row)
{
    m_TagModel->RemoveTag(row);
    emit updated();
}

void MediaClip::ClearTags()
{
    m_TagModel->ClearAll();
    emit updated();
}

Effect* MediaClip::CreateEffect(const std::string& type)
{
    if (Effect* effect = _EffectsBridge.CreateEffect(type))
    {
        VOID_LOG_INFO("Effect Created -> {}", effect->Name());
        m_Effects.push_back(effect);

        // For every effect that gets updated, the media will be set dirty
        connect(effect, &Effect::updated, this, [this]() -> void { SetDirty(true); });
        SetDirty(true);
        return effect;
    }

    return nullptr;
}

bool MediaClip::RemoveEffect(const std::string& name)
{
    for (int i = static_cast<int>(m_Effects.size()) - 1; i >= 0; --i)
    {
        Effect* effect = m_Effects[i];
        if (effect->Name() == name)
        {
            emit effectAboutToBeRemoved(effect->Name());

            effect->deleteLater();
            delete effect;
            effect = nullptr;

            m_Effects.erase(m_Effects.begin() + i);
            return true;
        }
    }

    return false;
}

void MediaClip::ClearEffects()
{
    for (auto& effect : m_Effects)
    {
        effect->deleteLater();
        delete effect;
        effect = nullptr;
    }

    m_Effects.clear();
}

std::vector<int> MediaClip::AnnotatedFrames() const
{
    std::vector<int> frames;
    frames.reserve(m_Annotations.size());

    for (const auto& [key, _] : m_Annotations)
        frames.emplace_back(key);

    return frames;
}

void MediaClip::Cache(v_frame_t frame)
{
    /**
     * Same logic as mentioned before, the frames in the underlying vector are always sorted
     * and point to the index same as the distance between the frames
     * 
     * e.g. if we need frame 1010 and the start frame is 1001, we know that the index to look at
     * will be 1010 - 1001 = 9
     */
    m_Frames.at(frame - m_FirstFrame).Cache();
    // emit frameCached(frame);
}

void MediaClip::Clear(v_frame_t frame)
{
    /**
     * Same logic as mentioned before, the frames in the underlying vector are always sorted
     * and point to the index same as the distance between the frames
     * 
     * e.g. if we need frame 1010 and the start frame is 1001, we know that the index to look at
     * will be 1010 - 1001 = 9
     */
    m_Frames.at(frame - m_FirstFrame).Clear(HasEffects());
    // emit frameUncached(frame);
}

void MediaClip::Clear()
{
    // Mark the underlying frames as dirty only if this has effects added to it
    // This obviously is temporary till we have the actual workflow where effects are applied
    // only on the track item and not on the media
    Media::ClearCache(HasEffects());
}

void MediaClip::Serialize(rapidjson::Value& out, rapidjson::Document::AllocatorType& allocator) const
{
    out.SetObject();

    out.AddMember("type", rapidjson::Value(TypeName(), allocator), allocator);
    out.AddMember("basepath", rapidjson::Value(m_MediaStruct.Basepath().c_str(), allocator), allocator);
    out.AddMember("name", rapidjson::Value(m_MediaStruct.Name().c_str(), allocator), allocator);
    out.AddMember("extension", rapidjson::Value(m_MediaStruct.Extension().c_str(), allocator), allocator);
    out.AddMember("start", static_cast<int64_t>(m_FirstFrame), allocator);
    out.AddMember("end", static_cast<int64_t>(m_LastFrame), allocator);
    out.AddMember("singlefile", static_cast<int>(m_MediaStruct.SingleFile()), allocator);
    out.AddMember("framePadding", static_cast<unsigned int>(m_MediaStruct.Framepadding()), allocator);

    // Save any missing frames from the media
    rapidjson::Value missingFrames(rapidjson::kArrayType);
    for (v_frame_t i = 0; i < m_LastFrame - m_FirstFrame; ++i)
    {
        if (m_Frames.at(i).Invalid())
            missingFrames.PushBack(static_cast<int64_t>(i + 1), allocator);
    }

    out.AddMember("missingFrames", missingFrames, allocator);

    rapidjson::Value annotations(rapidjson::kArrayType);
    for (const auto& data: m_Annotations)
    {
        rapidjson::Value entry(rapidjson::kObjectType);
        entry.AddMember("frame", static_cast<int64_t>(data.first), allocator);

        /* Serialize Annotation Data */
        rapidjson::Value annotation;
        data.second->Serialize(annotation, allocator);
        entry.AddMember("data", annotation, allocator);

        annotations.PushBack(entry, allocator);
    }

    out.AddMember("annotations", annotations, allocator);

    rapidjson::Value tags(rapidjson::kArrayType);
    for (const Tag* tag : m_TagModel->Tags())
    {
        rapidjson::Value data;
        tag->Serialize(data, allocator);
        tags.PushBack(data, allocator);
    }

    out.AddMember("tags", tags, allocator);
}

void MediaClip::Serialize(std::ostream& out) const
{
    WriteString(out, m_MediaStruct.Basepath());
    WriteString(out, m_MediaStruct.Name());
    WriteString(out, m_MediaStruct.Extension());

    bool singlefile = m_MediaStruct.SingleFile();
    unsigned int padding = m_MediaStruct.Framepadding();

    out.write(reinterpret_cast<const char*>(&m_FirstFrame), sizeof(v_frame_t));
    out.write(reinterpret_cast<const char*>(&m_LastFrame), sizeof(v_frame_t));
    out.write(reinterpret_cast<const char*>(&singlefile), sizeof(singlefile));
    out.write(reinterpret_cast<const char*>(&padding), sizeof(padding));

    /**
     * We do not know at this point about how many frames are missing,
     * so reserve the space to hold the count of how many frames are missing
     * once we know the count after the loop -> come back at this position and write back at this
     */
    std::streampos countPos = out.tellp();
    uint32_t count = 0;
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (v_frame_t i = 0; i < m_LastFrame - m_FirstFrame; ++i)
    {
        if (m_Frames.at(i).Invalid())
        {
            int frame = i + 1;
            out.write(reinterpret_cast<const char*>(&frame), sizeof(i));
            count++;
        }
    }

    /* Seek back and write the count on the missing frames */
    out.seekp(countPos);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    /* Back to the end to contine for other data/clips */
    out.seekp(0, std::ios::end);

    /* Annotations */
    int64_t annotationCount = m_Annotations.size();
    out.write(reinterpret_cast<const char*>(&annotationCount), sizeof(annotationCount));

    for (const auto& data : m_Annotations)
    {
        out.write(reinterpret_cast<const char*>(&data.first), sizeof(v_frame_t));
        data.second->Serialize(out);
    }

    int tagcount = m_TagModel->rowCount();
    out.write(reinterpret_cast<const char*>(&tagcount), sizeof(tagcount));
    for (const Tag* tag : m_TagModel->Tags())
        tag->Serialize(out);
}

void MediaClip::Deserialize(const rapidjson::Value& in)
{
    const rapidjson::Value::ConstArray missingFrames = in["missingFrames"].GetArray();

    /* A Single file is just something like a single image or maybe an audio and a movie like like .mp4, .mov etc. */
    if (in["singlefile"].GetInt())
    {
        Read(
            MediaStruct(
                in["basepath"].GetString(),
                in["name"].GetString(),
                in["extension"].GetString()
            )
        );
    }
    else if (missingFrames.Empty())
    {
        Read(
            MediaStruct(
                in["basepath"].GetString(),
                in["name"].GetString(),
                in["extension"].GetString(),
                in["start"].GetInt64(),
                in["end"].GetInt64(),
                in["framePadding"].GetUint()
            )
        );
    }
    else
    {
        std::vector<v_frame_t> missing;
        missing.reserve(missingFrames.Size());

        for (int i = 0; i < static_cast<int>(missingFrames.Size()); ++i)
            missing.emplace_back(missingFrames[i].GetInt64());

        Read(
            MediaStruct(
                in["basepath"].GetString(),
                in["name"].GetString(),
                in["extension"].GetString(),
                in["start"].GetInt64(),
                in["end"].GetInt64(),
                in["framePadding"].GetUint(),
                missing
            )
        );
    }

    const rapidjson::Value::ConstArray annotations = in["annotations"].GetArray();
    if (!annotations.Empty())
    {
        for (unsigned int i = 0; i < annotations.Size(); ++i)
        {
            Renderer::SharedAnnotation annotation = std::make_shared<Renderer::Annotation>();
            annotation->Deserialize(annotations[i]["data"]);

            m_Annotations[annotations[i]["frame"].GetInt64()] = annotation;
        }
    }

    const rapidjson::Value::ConstArray tags = in["tags"].GetArray();
    m_TagModel->Reserve(tags.Size());
    for (unsigned int i = 0; i < static_cast<unsigned int>(tags.Size()); ++i)
    {
        // Use basic name, the actual name will be deserialized from the data
        Tag* tag = new Tag("t");
        tag->Deserialize(tags[i]);

        m_TagModel->AddTag(tag);
    }
}

void MediaClip::Deserialize(std::istream& in)
{
    std::string path = ReadString(in);
    std::string name = ReadString(in);
    std::string extension = ReadString(in);

    v_frame_t start, end;
    bool singlefile;
    unsigned int padding;
    uint32_t missingCount = 0;
    uint64_t annotationCount = 0;

    in.read(reinterpret_cast<char*>(&start), sizeof(v_frame_t));
    in.read(reinterpret_cast<char*>(&end), sizeof(v_frame_t));
    in.read(reinterpret_cast<char*>(&singlefile), sizeof(singlefile));
    in.read(reinterpret_cast<char*>(&padding), sizeof(padding));
    in.read(reinterpret_cast<char*>(&missingCount), sizeof(missingCount));

    if (singlefile)
    {
        Read(MediaStruct(path, name, extension));
    }
    else if (missingCount)
    {
        std::vector<v_frame_t> missing(missingCount);
        in.read(reinterpret_cast<char*>(missing.data()), missingCount * sizeof(v_frame_t));

        Read(MediaStruct(path, name, extension, start, end, padding, missing));
    }
    else
    {
        Read(MediaStruct(path, name, extension, start, end, padding));
    }

    in.read(reinterpret_cast<char*>(&annotationCount), sizeof(annotationCount));
    for (uint64_t i = 0; i < annotationCount; ++i)
    {
        v_frame_t f;
        in.read(reinterpret_cast<char*>(&f), sizeof(f));

        Renderer::SharedAnnotation annotation = std::make_shared<Renderer::Annotation>();
        annotation->Deserialize(in);

        m_Annotations[f] = annotation;
    }

    int tagcount = 0;
    in.read(reinterpret_cast<char*>(&tagcount), sizeof(tagcount));
    m_TagModel->Reserve(tagcount);

    for (int i = 0; i < tagcount; ++i)
    {
        Tag* tag = new Tag("t");
        tag->Deserialize(in);

        m_TagModel->AddTag(tag);
    }
}

const FloatImage MediaClip::Evaluate(v_frame_t frame)
{
    Frame& f = m_Frames[frame - m_FirstFrame];
    if (f.Dirty())
    {
        FloatImage image = f.Image();
        // Copy the buffer into the editable buffer which will then be output
        image->CreateEditable();

        for (auto& effect : m_Effects)
        {
            // Only process the effects that are enabled
            if (effect->Enabled())
            {
                VOID_LOG_INFO("Processing {}", effect->Name());
                // ImageProcessor::Instance().ProcessImage(image, effect->ImageOperator());
            }
        }

        f.SetDirty(false);
        return image;
    }

    return f.Image();
}

VOID_NAMESPACE_CLOSE
