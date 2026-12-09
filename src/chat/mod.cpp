#include "d/d_com_inf_game.h"

#include "mods/service.hpp"

#include "twilit_essentials/chat.h"

#include <cstdio>

DEFINE_MOD();
IMPORT_OPTIONAL_SERVICE(TwilitEssentialsChatService, svc_te_chat);

static TwilitEssentialsChatTabHandle s_tab = 0;
static int s_rupees = -1;

// what the player types in the tab stays there as a note, nobody else sees it
static uint32_t on_send(const char* text, void*) {
    svc_te_chat->add_line(mod_ctx, s_tab, "Note", text, 0xFFD966);
    return 1;
}

extern "C" {

MOD_EXPORT ModResult mod_initialize(ModError*) {
    // msvc strips these otherwise
    (void)&mod_meta_header_record;
    (void)&mod_meta_import_svc_te_chat;
    if (!svc_te_chat) return MOD_OK;

    TwilitEssentialsChatTabDesc desc = TWILIT_ESSENTIALS_CHAT_TAB_DESC_INIT;
    desc.id = "te_chat_example.log";
    desc.name = "Log";
    desc.color = 0x7CFF9A;
    desc.on_send = on_send;
    svc_te_chat->add_tab(mod_ctx, &desc, &s_tab);
    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError*) {
    if (!svc_te_chat || s_tab == 0) return MOD_OK;

    const int rupees = dComIfGs_getRupee();
    if (s_rupees >= 0 && rupees != s_rupees) {
        char line[64];
        std::snprintf(line, sizeof(line), "Rupees: %d -> %d", s_rupees, rupees);
        svc_te_chat->add_line(mod_ctx, s_tab, nullptr, line, 0);
    }
    s_rupees = rupees;
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError*) {
    if (svc_te_chat && s_tab != 0) svc_te_chat->remove_tab(mod_ctx, s_tab);
    s_tab = 0;
    return MOD_OK;
}

}
