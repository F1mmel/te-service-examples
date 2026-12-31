#include "d/actor/d_a_alink.h"

#include "mods/service.hpp"

#include "twilit_essentials/quick_access.h"
#include "twilit_essentials/sound.h"

#include <algorithm>
#include <cmath>
#include <vector>

DEFINE_MOD();
IMPORT_OPTIONAL_SERVICE(TwilitEssentialsSoundService, svc_te_sound);
IMPORT_OPTIONAL_SERVICE(TwilitEssentialsQuickAccessService, svc_te_quick_access);

static TwilitEssentialsSoundHandle s_chime = 0;
static TwilitEssentialsSoundHandle s_loop = 0;
static TwilitEssentialsSoundHandle s_ping = 0;
static TwilitEssentialsSoundVoiceHandle s_loopVoice = 0;

static TwilitEssentialsQuickAccessPageHandle s_page = 0;
static TwilitEssentialsQuickAccessItemHandle s_buttons[3] = {};

static uint32_t play_chime(void*) {
    return svc_te_sound->play(mod_ctx, s_chime, nullptr, nullptr) == MOD_OK;
}

static uint32_t is_looping(void*) {
    return s_loopVoice != 0 && svc_te_sound->is_playing(mod_ctx, s_loopVoice);
}

static uint32_t toggle_loop(void*) {
    if (is_looping(nullptr)) {
        svc_te_sound->stop(mod_ctx, s_loopVoice, 300);
        s_loopVoice = 0;
        return 1;
    }

    TwilitEssentialsSoundPlayDesc play = TWILIT_ESSENTIALS_SOUND_PLAY_DESC_INIT;
    play.fade_in_ms = 250;
    return svc_te_sound->play(mod_ctx, s_loop, &play, &s_loopVoice) == MOD_OK;
}

// a bit in front of Link
static uint32_t play_ping(void*) {
    daAlink_c* link = daAlink_getAlinkActorClass();
    if (link == nullptr) return 0;

    TwilitEssentialsSoundPlayDesc play = TWILIT_ESSENTIALS_SOUND_PLAY_DESC_INIT;
    play.flags = 0;
    play.pos[0] = link->current.pos.x + cM_ssin(link->shape_angle.y) * 250.0f;
    play.pos[1] = link->current.pos.y + 80.0f;
    play.pos[2] = link->current.pos.z + cM_scos(link->shape_angle.y) * 250.0f;
    return svc_te_sound->play(mod_ctx, s_ping, &play, nullptr) == MOD_OK;
}

static std::vector<int16_t> make_tone(float hz) {
    std::vector<int16_t> pcm(16000);
    for (size_t i = 0; i < pcm.size(); i++) {
        const float t = i / 32000.0f;
        const float fade = std::min(t * 200.0f, 1.0f) * std::exp(-t * 8.0f);
        pcm[i] = static_cast<int16_t>(std::sin(6.2831853f * hz * t) * fade * 12000.0f);
    }
    return pcm;
}

static void add_sound(const char* id, float hz, uint32_t category, uint32_t loop, TwilitEssentialsSoundHandle* out) {
    const std::vector<int16_t> pcm = make_tone(hz);
    TwilitEssentialsSoundDesc desc = TWILIT_ESSENTIALS_SOUND_DESC_INIT;
    desc.id = id;
    // desc.path = "sounds/chime.wav"; // instead of the pcm stuff
    desc.pcm_samples = pcm.data();
    desc.pcm_sample_count = static_cast<uint32_t>(pcm.size());
    desc.sample_rate = 32000;
    desc.channels = 1;
    desc.category = category;
    desc.loop = loop;
    // desc.volume = 1.0f;
    // desc.full_distance = 350.0f;
    // desc.max_distance = 3000.0f;
    svc_te_sound->add_sound(mod_ctx, &desc, out);
}

static void add_button(int index, const char* id, const char* name, uint32_t icon, uint32_t (*use)(void*),
                       uint32_t (*is_active)(void*)) {
    TwilitEssentialsQuickAccessItemDesc desc = TWILIT_ESSENTIALS_QUICK_ACCESS_ITEM_DESC_INIT;
    desc.id = id;
    desc.name = name;
    desc.icon_item = icon;
    desc.use = use;
    desc.is_active = is_active;
    desc.page = s_page;
    svc_te_quick_access->add_item(mod_ctx, &desc, &s_buttons[index]);
}

extern "C" {

MOD_EXPORT ModResult mod_initialize(ModError*) {
    // msvc strips these otherwise
    (void)&mod_meta_header_record;
    (void)&mod_meta_import_svc_te_sound;
    (void)&mod_meta_import_svc_te_quick_access;
    if (!svc_te_sound || !svc_te_quick_access) return MOD_OK;

    add_sound("te_sound_example.chime", 1320.0f, TWILIT_ESSENTIALS_SOUND_SFX, 0, &s_chime);
    add_sound("te_sound_example.loop", 440.0f, TWILIT_ESSENTIALS_SOUND_MUSIC, 1, &s_loop);
    add_sound("te_sound_example.ping", 880.0f, TWILIT_ESSENTIALS_SOUND_SFX, 0, &s_ping);

    TwilitEssentialsQuickAccessPageDesc page = TWILIT_ESSENTIALS_QUICK_ACCESS_PAGE_DESC_INIT;
    page.id = "te_sound_example.page";
    page.name = "Sounds";
    page.max_slots = 4;
    page.use_on_pick = 1;
    svc_te_quick_access->add_page(mod_ctx, &page, &s_page);

    add_button(0, "te_sound_example.chime_btn", "Chime", dItemNo_HORSE_FLUTE_e, play_chime, nullptr);
    add_button(1, "te_sound_example.loop_btn", "Loop", dItemNo_FAIRY_e, toggle_loop, is_looping);
    add_button(2, "te_sound_example.ping_btn", "Ping", dItemNo_KANTERA_e, play_ping, nullptr);
    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError*) {
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError*) {
    for (TwilitEssentialsQuickAccessItemHandle& handle : s_buttons) {
        if (svc_te_quick_access && handle != 0) svc_te_quick_access->remove_item(mod_ctx, handle);

        handle = 0;
    }
    if (svc_te_quick_access && s_page != 0) svc_te_quick_access->remove_page(mod_ctx, s_page);
    s_page = 0;

    if (svc_te_sound) svc_te_sound->stop_all(mod_ctx, 0);
    s_loopVoice = 0;

    for (TwilitEssentialsSoundHandle* handle : {&s_chime, &s_loop, &s_ping}) {
        if (svc_te_sound && *handle != 0) svc_te_sound->remove_sound(mod_ctx, *handle);

        *handle = 0;
    }
    return MOD_OK;
}

}
