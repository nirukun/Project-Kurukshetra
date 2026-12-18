#pragma once

#include <vlc/vlc.h>

#include <string>

class VideoPlayer
{
private:
    libvlc_instance_t* m_instance = nullptr;
    libvlc_media_t* m_media = nullptr;
    libvlc_media_player_t* m_media_player = nullptr;

    unsigned char* m_pixel_buffer = nullptr;
    unsigned int m_buffer_size = 0;

    int m_video_width = 0;
    int m_video_height = 0;

    bool wait_until_done();
    bool parse_media();
    bool extract_video_information();
    bool read_video_metadata();

    static void* lock_callback(void* opaque, void** planes);
    static void unlock_callback(void* opaque, void* picture, void* const* planes);
    static void display_callback(void* opaque, void* picture);

public:
    VideoPlayer() = default;
    ~VideoPlayer();

    bool initialize();
    void load_media(const std::string& media_path);
    bool play();

    unsigned char* get_video_buffer() const { return m_pixel_buffer; }
    int get_video_width() const { return m_video_width; }
    int get_video_height() const { return m_video_height; }
    unsigned int get_buffer_size() const { return m_buffer_size; }
};
