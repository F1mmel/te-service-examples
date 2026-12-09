#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_CHAT_SERVICE_ID "com.dusklight.twilit_essentials.chat"
#define TWILIT_ESSENTIALS_CHAT_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_CHAT_SERVICE_MINOR 0u

// all mods together
#define TWILIT_ESSENTIALS_CHAT_MAX_TABS 8u

typedef uint64_t TwilitEssentialsChatTabHandle;

struct TwilitEssentialsChatTabDesc {
    uint32_t struct_size;

    // has to be unique
    const char* id;

    // also in front of every line, like [Twitch]
    const char* name;

    // 0xRRGGBB, 0 = normal text colour
    uint32_t color;

    // 1 = also in the All tab
    uint32_t show_in_all;

    // gets what the player types in this tab, return 0 if it didnt work
    uint32_t (*on_send)(const char* text, void* user_data);

    void* user_data;
};

#define TWILIT_ESSENTIALS_CHAT_TAB_DESC_INIT \
    {sizeof(TwilitEssentialsChatTabDesc), nullptr, nullptr, 0u, 0u, nullptr, nullptr}

struct TwilitEssentialsChatService {
    ServiceHeader header;

    ModResult (*add_tab)(ModContext* caller, const TwilitEssentialsChatTabDesc* desc,
        TwilitEssentialsChatTabHandle* out_handle);

    // call it in mod_shutdown
    ModResult (*remove_tab)(ModContext* caller, TwilitEssentialsChatTabHandle handle);

    // name can be nullptr
    ModResult (*add_line)(ModContext* caller, TwilitEssentialsChatTabHandle handle, const char* name,
        const char* text, uint32_t name_color);

    // 1 while connected to TE Online
    uint32_t (*is_available)(ModContext* caller);
};

MOD_DECLARE_SERVICE(TwilitEssentialsChatService, svc_te_chat, TWILIT_ESSENTIALS_CHAT_SERVICE_ID,
    TWILIT_ESSENTIALS_CHAT_SERVICE_MAJOR, TWILIT_ESSENTIALS_CHAT_SERVICE_MINOR);
