#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_SOUND_SERVICE_ID "com.dusklight.twilit_essentials.sound"
#define TWILIT_ESSENTIALS_SOUND_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_SOUND_SERVICE_MINOR 0u

#define TWILIT_ESSENTIALS_SOUND_ID_MAX 63u

// all mods together
#define TWILIT_ESSENTIALS_SOUND_MAX_SOUNDS 512u
#define TWILIT_ESSENTIALS_SOUND_MAX_VOICES 24u

typedef uint64_t TwilitEssentialsSoundHandle;
typedef uint64_t TwilitEssentialsSoundVoiceHandle;

enum TwilitEssentialsSoundCategory : uint32_t {
    TWILIT_ESSENTIALS_SOUND_SFX = 0u,
    TWILIT_ESSENTIALS_SOUND_VOICE = 1u,

    // turns the game music down
    TWILIT_ESSENTIALS_SOUND_MUSIC = 2u,
};

#define TWILIT_ESSENTIALS_SOUND_PLAY_ATTACH_LINK 0x01u
#define TWILIT_ESSENTIALS_SOUND_PLAY_2D 0x02u
#define TWILIT_ESSENTIALS_SOUND_PLAY_LOOP 0x04u
#define TWILIT_ESSENTIALS_SOUND_PLAY_NO_LOOP 0x08u

struct TwilitEssentialsSoundDesc {
    uint32_t struct_size;

    // has to be unique
    const char* id;

    // .wav, .ogg, .ast or .adp from res/
    const char* path;

    // or 16 bit pcm without a path
    const int16_t* pcm_samples;

    // per channel
    uint32_t pcm_sample_count;

    // 0 = from the file, .adp and pcm need it
    uint32_t sample_rate;
    uint32_t channels;
    uint32_t category;
    uint32_t loop;

    // 0 to 2
    float volume;

    // 0 = default
    float full_distance;
    float max_distance;
};

#define TWILIT_ESSENTIALS_SOUND_DESC_INIT \
    {sizeof(TwilitEssentialsSoundDesc), nullptr, nullptr, nullptr, 0u, 0u, 0u, TWILIT_ESSENTIALS_SOUND_SFX, 0u, 1.0f, 0.0f, 0.0f}

struct TwilitEssentialsSoundPlayDesc {
    uint32_t struct_size;

    // only without ATTACH_LINK
    float pos[3];
    uint32_t flags;
    float volume;

    // 0.25 to 4
    float pitch;
    uint32_t fade_in_ms;
};

#define TWILIT_ESSENTIALS_SOUND_PLAY_DESC_INIT \
    {sizeof(TwilitEssentialsSoundPlayDesc), {0.0f, 0.0f, 0.0f}, TWILIT_ESSENTIALS_SOUND_PLAY_ATTACH_LINK, 1.0f, 1.0f, 0u}

struct TwilitEssentialsSoundService {
    ServiceHeader header;
    ModResult (*add_sound)(ModContext* caller, const TwilitEssentialsSoundDesc* desc,
                           TwilitEssentialsSoundHandle* out_handle);
    ModResult (*remove_sound)(ModContext* caller, TwilitEssentialsSoundHandle handle);

    // desc and out_voice can be nullptr
    ModResult (*play)(ModContext* caller, TwilitEssentialsSoundHandle sound,
                      const TwilitEssentialsSoundPlayDesc* desc,
                      TwilitEssentialsSoundVoiceHandle* out_voice);
    ModResult (*stop)(ModContext* caller, TwilitEssentialsSoundVoiceHandle voice, uint32_t fade_out_ms);

    // nullptr or 0 = no change
    ModResult (*update_voice)(ModContext* caller, TwilitEssentialsSoundVoiceHandle voice,
                              const float pos[3], float volume, float pitch);
    uint32_t (*is_playing)(ModContext* caller, TwilitEssentialsSoundVoiceHandle voice);
    ModResult (*stop_all)(ModContext* caller, uint32_t fade_out_ms);
};

MOD_DECLARE_SERVICE(TwilitEssentialsSoundService, svc_te_sound, TWILIT_ESSENTIALS_SOUND_SERVICE_ID,
    TWILIT_ESSENTIALS_SOUND_SERVICE_MAJOR, TWILIT_ESSENTIALS_SOUND_SERVICE_MINOR);
