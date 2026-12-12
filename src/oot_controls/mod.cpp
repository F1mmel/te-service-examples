#include "mods/service.hpp"
#include "mods/svc/ui.h"

#include "twilit_essentials/oot_controls.h"

#include <cstdio>

DEFINE_MOD();
IMPORT_OPTIONAL_SERVICE(UiService, svc_ui);
IMPORT_OPTIONAL_SERVICE(TwilitEssentialsOotControlsService, svc_te_oot_controls);

static TwilitEssentialsOotRClaimHandle s_claim = 0;
static bool s_enabled = true;

// RB shields while targeting
static uint32_t wants_r(void*) {
    if (!s_enabled) return 0;

    TwilitEssentialsOotControlsState state = TWILIT_ESSENTIALS_OOT_CONTROLS_STATE_INIT;
    svc_te_oot_controls->get_state(&state);
    return (state.held & TWILIT_ESSENTIALS_OOT_BIT(TWILIT_ESSENTIALS_OOT_TARGET)) != 0;
}

static void get_enabled(ModContext*, void*, UiControlValue* out) {
    out->bool_value = s_enabled;
}

static void set_enabled(ModContext*, void*, const UiControlValue* value) {
    s_enabled = value->bool_value;
}

static ModResult build_panel(ModContext*, UiElementHandle pane, void*, ModError*) {
    UiControlDesc toggle = UI_CONTROL_DESC_INIT;
    toggle.kind = UI_CONTROL_TOGGLE;
    toggle.label = "RB is R while targeting";
    toggle.get = get_enabled;
    toggle.set = set_enabled;
    svc_ui->pane_add_control(mod_ctx, pane, &toggle, nullptr);

    char item[32];
    char r[32];
    char text[128];
    svc_te_oot_controls->get_label(TWILIT_ESSENTIALS_OOT_ITEM, item, sizeof(item));
    svc_te_oot_controls->get_label(TWILIT_ESSENTIALS_OOT_R, r, sizeof(r));
    std::snprintf(text, sizeof(text), "OoT layout: item on %s, R actions on %s", item, r);
    svc_ui->pane_add_text(mod_ctx, pane, text, nullptr);
    return MOD_OK;
}

extern "C" {

MOD_EXPORT ModResult mod_initialize(ModError*) {
    // msvc strips these otherwise
    (void)&mod_meta_header_record;
    (void)&mod_meta_import_svc_ui;
    (void)&mod_meta_import_svc_te_oot_controls;
    if (!svc_te_oot_controls) return MOD_OK;

    TwilitEssentialsOotRClaimDesc desc = TWILIT_ESSENTIALS_OOT_R_CLAIM_DESC_INIT;
    desc.wants_r = wants_r;
    svc_te_oot_controls->add_r_claim(mod_ctx, &desc, &s_claim);

    if (svc_ui) {
        UiModsPanelDesc panel = UI_MODS_PANEL_DESC_INIT;
        panel.build = build_panel;
        svc_ui->register_mods_panel(mod_ctx, &panel);
    }

    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError*) {
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError*) {
    if (svc_te_oot_controls && s_claim != 0) svc_te_oot_controls->remove_r_claim(mod_ctx, s_claim);
    s_claim = 0;
    return MOD_OK;
}

}
