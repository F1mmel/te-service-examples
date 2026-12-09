#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_CHAT_SERVICE_ID "com.dusklight.twilit_essentials.chat"
#define TWILIT_ESSENTIALS_CHAT_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_CHAT_SERVICE_MINOR 0u

// Maximum number of own tabs, counted over all mods together
#define TWILIT_ESSENTIALS_CHAT_MAX_TABS 8u

typedef uint64_t TwilitEssentialsChatTabHandle;

// An own tab in the TE Online chat, shown after All, System, Area, Party and the PM tabs
struct TwilitEssentialsChatTabDesc {
    // Size of the struct, used for version compatibility
    uint32_t struct_size;

    // Unique id, adding the same id again (hot reload) takes the old tab over
    const char* id;

    // Shown on the tab and in front of every line, like [Twitch]
    const char* name;

    // Colour of the name as 0xRRGGBB (0 = normal text colour)
    uint32_t color;

    // 1 = the lines also show up in the All tab
    uint32_t show_in_all;

    // Optional: gets what the player types while this tab is open, instead of the TE Online chat.
    // Commands starting with / still go to TE Online. Return 0 if the text could not be sent
    uint32_t (*on_send)(const char* text, void* user_data);

    // Custom data passed to on_send
    void* user_data;
};

#define TWILIT_ESSENTIALS_CHAT_TAB_DESC_INIT \
    {sizeof(TwilitEssentialsChatTabDesc), nullptr, nullptr, 0u, 0u, nullptr, nullptr}

struct TwilitEssentialsChatService {
    ServiceHeader header;

    // Adds a tab and returns its handle
    ModResult (*add_tab)(ModContext* caller, const TwilitEssentialsChatTabDesc* desc,
        TwilitEssentialsChatTabHandle* out_handle);

    // Removes a tab and its lines, call it in mod_shutdown
    ModResult (*remove_tab)(ModContext* caller, TwilitEssentialsChatTabHandle handle);

    // Adds a line to the tab. name = who wrote it (null = no name), name_color as 0xRRGGBB (0 = default).
    // The text is plain text, links can be clicked
    ModResult (*add_line)(ModContext* caller, TwilitEssentialsChatTabHandle handle, const char* name,
        const char* text, uint32_t name_color);

    // 1 while the TE Online chat is there (TE Online on and connected).
    // Lines added while it is not still land in the tab
    uint32_t (*is_available)(ModContext* caller);
};

MOD_DECLARE_SERVICE(TwilitEssentialsChatService, svc_te_chat, TWILIT_ESSENTIALS_CHAT_SERVICE_ID,
    TWILIT_ESSENTIALS_CHAT_SERVICE_MAJOR, TWILIT_ESSENTIALS_CHAT_SERVICE_MINOR);
