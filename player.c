#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>



static ma_engine engine;
static ma_sound sound;


static float current_duration = 0.0f;
static ma_uint32 current_sample_rate = 0;
static float mp3_get_file_duration(const char *filename);

static int engine_ready = 0;
static int sound_ready = 0;

int mp3_init(void)
{
    if (engine_ready) {
        return 0;
    }

    ma_result result = ma_engine_init(NULL, &engine);

    if (result != MA_SUCCESS) {
        return (int)result;
    }

    engine_ready = 1;
    return 0;
}

int mp3_play(const uint8_t *path, size_t path_len)
{
    if (!engine_ready || path == NULL || path_len == 0) {
        return -1;
    }

    char *filename = malloc(path_len + 1);

    if (filename == NULL) {
        return -1;
    }

    memcpy(filename, path, path_len);
    filename[path_len] = '\0';
    current_duration = mp3_get_file_duration(filename);

    if (sound_ready) {
        ma_sound_uninit(&sound);
        sound_ready = 0;
    }

    ma_result result = ma_sound_init_from_file(&engine, filename, 0, NULL, NULL, &sound);

    free(filename);

    if (result != MA_SUCCESS) {
        return (int)result;
    }

    sound_ready = 1;

    ma_uint32 channels = 0;
    ma_format format;
    
    ma_result format_result = ma_sound_get_data_format(&sound, &format, &channels, &current_sample_rate, NULL, 0);

    if (format_result != MA_SUCCESS) {
        return (int)format_result;
    }
    
    ma_uint64 length = 0;

    result = ma_sound_start(&sound);

    return (int)result;
}

int mp3_pause(void)
{
    if (!sound_ready) {
        return -1;
    }

    return (int)ma_sound_stop(&sound);
}

int mp3_resume(void)
{
    if (!sound_ready) {
        return -1;
    }

    return (int)ma_sound_start(&sound);
}

int mp3_stop(void)
{
    if (!sound_ready) {
        return 0;
    }

    ma_sound_stop(&sound);
    return (int)ma_sound_seek_to_pcm_frame(&sound, 0);
}

int mp3_set_volume(float volume)
{
    if (!sound_ready) {
        return -1;
    }

    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;

    ma_sound_set_volume(&sound, volume);
    return 0;
}

float mp3_position(void)
{
    if (!sound_ready || current_sample_rate == 0) {
        return 0.0f;
    }

    ma_uint64 cursor = 0;

    if (ma_sound_get_cursor_in_pcm_frames(&sound, &cursor) != MA_SUCCESS) {
        return 0.0f;
    }

    return (float)cursor / (float)current_sample_rate;
}

float mp3_duration(void)
{
    return current_duration;
}

void mp3_cleanup(void)
{
    if (sound_ready) {
        ma_sound_uninit(&sound);
        sound_ready = 0;
    }

    if (engine_ready) {
        ma_engine_uninit(&engine);
        engine_ready = 0;
    }
}

int mp3_finished(void)
{
    if (!sound_ready) {
        return 1;
    }

    return ma_sound_at_end(&sound) ? 1 : 0;
}

int mp3_seek(float seconds)
{
    if (!sound_ready || current_sample_rate == 0) {
        return -1;
    }

    if (seconds < 0.0f) {
        seconds = 0.0f;
    }

    if (seconds > current_duration) {
        seconds = current_duration;
    }

    ma_uint64 frame =
        (ma_uint64)(seconds * current_sample_rate);

    return (int)ma_sound_seek_to_pcm_frame(&sound, frame);
}

int mp3_duration_status(void)
{
    if (!sound_ready) {
        return -100;
    }

    ma_uint64 length = 0;

    ma_result result = ma_sound_get_length_in_pcm_frames(&sound, &length);

    if (result != MA_SUCCESS) {
        return (int)result;
    }

    return length > 0 ? 1 : 0;
}

static float mp3_get_file_duration(const char *filename)
{
    ma_dr_mp3 mp3;

    if (!ma_dr_mp3_init_file(&mp3, filename, NULL)) {
        return 0.0f;
    }

    ma_uint64 frames = ma_dr_mp3_get_pcm_frame_count(&mp3);

    float duration = 0.0f;

    if (mp3.sampleRate > 0) {
        duration = (float)frames / (float)mp3.sampleRate;
    }

    ma_dr_mp3_uninit(&mp3);

    return duration;
}
