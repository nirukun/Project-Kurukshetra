#include "headers/video.h"
#include "headers/error.h"
#include "headers/log.h"

#include <chrono>
#include <filesystem>
#include <thread>

namespace
{
    constexpr int ParsePollIntervalMs = 5;
    constexpr int MaxParsePollAttempts = 600;
    constexpr int RgbaBytesPerPixel = 4;
} // namespace

bool VideoPlayer::wait_until_done()
{
    bool done = false;

    for (int attempt = 0; attempt < MaxParsePollAttempts; attempt++)
    {
        const auto status = libvlc_media_get_parsed_status(m_media);

        if (status == libvlc_media_parsed_status_done)
        {
            done = true;
            break;
        }

        if (status == libvlc_media_parsed_status_failed ||
            status == libvlc_media_parsed_status_timeout ||
            status == libvlc_media_parsed_status_skipped)
        {
            done = false;
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(ParsePollIntervalMs));
    }

    return done;
}

bool VideoPlayer::parse_media()
{
    const int status = libvlc_media_parse_with_options(m_media, libvlc_media_parse_local, -1);
    return status != -1;
}

bool VideoPlayer::extract_video_information()
{
    if (!parse_media())
    {
        return false;
    }

    return wait_until_done();
}

bool VideoPlayer::read_video_metadata()
{
    libvlc_media_track_t** track_list = nullptr;
    const unsigned int track_count = libvlc_media_tracks_get(m_media, &track_list);
    bool found_video_track = false;

    for (unsigned int i = 0; i < track_count; i++)
    {
        if (track_list[i]->i_type == libvlc_track_video && track_list[i]->video != nullptr)
        {
            if (track_list[i]->video->i_width != 0 && track_list[i]->video->i_height != 0)
            {
                m_video_width = static_cast<int>(track_list[i]->video->i_width);
                m_video_height = static_cast<int>(track_list[i]->video->i_height);
                found_video_track = true;
                break;
            }
        }
    }

    libvlc_media_tracks_release(track_list, track_count);
    return found_video_track;
}

void* VideoPlayer::lock_callback(void* opaque, void** planes)
{
    auto* player = static_cast<VideoPlayer*>(opaque);
    planes[0] = player->m_pixel_buffer;
    return player;
}

void VideoPlayer::unlock_callback(void* /*opaque*/, void* /*picture*/, void* const* /*planes*/)
{
}

void VideoPlayer::display_callback(void* /*opaque*/, void* /*picture*/)
{
}

VideoPlayer::~VideoPlayer()
{
    if (m_media_player)
    {
        libvlc_media_player_stop(m_media_player);
        libvlc_media_player_release(m_media_player);
    }

    if (m_media)
    {
        libvlc_media_release(m_media);
    }

    if (m_instance)
    {
        libvlc_release(m_instance);
    }

    delete[] m_pixel_buffer;
    m_pixel_buffer = nullptr;
}

bool VideoPlayer::initialize()
{
    m_instance = libvlc_new(0, nullptr);
    if (!m_instance)
    {
        LOG_ERROR("Failed to create libvlc instance");
        return false;
    }

    return true;
}

bool VideoPlayer::load_media(const std::string& media_path)
{
    if (m_instance == nullptr)
    {
        LOG_ERROR("VideoPlayer::load_media called before initialize()");
        return false;
    }

    if (m_media_player)
    {
        libvlc_media_player_stop(m_media_player);
        libvlc_media_player_release(m_media_player);
        m_media_player = nullptr;
    }

    if (m_media)
    {
        libvlc_media_release(m_media);
        m_media = nullptr;
    }

    const std::string resolved_path = std::filesystem::absolute(media_path).make_preferred().string();
    m_media = libvlc_media_new_path(m_instance, resolved_path.c_str());
    if (!m_media)
    {
        LOG_ERROR("Failed to create libvlc media for: " << media_path);
        return false;
    }

    if (!extract_video_information())
    {
        LOG_ERROR("Failed to extract video information for: " << media_path);
        return false;
    }

    if (!read_video_metadata())
    {
        LOG_ERROR("Failed to read video metadata for: " << media_path);
        return false;
    }

    if (m_pixel_buffer)
    {
        delete[] m_pixel_buffer;
        m_pixel_buffer = nullptr;
        m_buffer_size = 0;
    }

    m_buffer_size = static_cast<unsigned int>(m_video_width * m_video_height * RgbaBytesPerPixel);
    m_pixel_buffer = new unsigned char[m_buffer_size];

    m_media_player = libvlc_media_player_new_from_media(m_media);
    if (!m_media_player)
    {
        LOG_ERROR("Failed to create libvlc media player");
        return false;
    }

    libvlc_video_set_callbacks(
        m_media_player,
        lock_callback,
        unlock_callback,
        display_callback,
        this);

    libvlc_video_set_format(
        m_media_player,
        "RV32",
        static_cast<unsigned int>(m_video_width),
        static_cast<unsigned int>(m_video_height),
        static_cast<unsigned int>(m_video_width * RgbaBytesPerPixel));

    return true;
}

bool VideoPlayer::play()
{
    if (!m_media_player)
    {
        return false;
    }

    const int result = libvlc_media_player_play(m_media_player);
    return result != -1;
}
