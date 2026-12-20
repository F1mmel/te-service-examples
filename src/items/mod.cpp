#include "d/d_com_inf_game.h"

#include "mods/service.hpp"

#include "twilit_essentials/items.h"

DEFINE_MOD();
IMPORT_OPTIONAL_SERVICE(TwilitEssentialsItemsService, svc_te_items);

static TwilitEssentialsItemHandle s_pouch = 0;
static TwilitEssentialsItemHandle s_bombBoomerangs[3] = {};
static int s_charges = 3;

static uint32_t use_pouch(void*) {
    if (s_charges <= 0) return 0;

    s_charges--;
    dComIfGp_setItemRupeeCount(5);
    return 1;
}

static uint32_t pouch_count(void*, int32_t* count, int32_t* max) {
    *count = s_charges;
    *max = 3;
    return 1;
}

extern "C" {

MOD_EXPORT ModResult mod_initialize(ModError*) {
    // msvc strips these otherwise
    (void)&mod_meta_header_record;
    (void)&mod_meta_import_svc_te_items;
    if (!svc_te_items) return MOD_OK;

    TwilitEssentialsItemDesc pouch = TWILIT_ESSENTIALS_ITEM_DESC_INIT;
    pouch.id = "example.rupee_pouch";
    pouch.name = "Rupee Pouch";
    // Info window text, \n only before a {bullet}, {btn:X} draws the button
    pouch.description = "A small pouch with a few rupees left in it.\n"
                        "{bullet}Press {btn:X} or {btn:Y} to shake out 5 rupees. Works three times.\n"
                        "{bullet}Does nothing once it is empty.";
    pouch.icon_item = dItemNo_WALLET_LV1_e; // no own icon, so the game icon of this item
    // pouch.icon = "textures/rupee_pouch.bti";
    // pouch.is_unlocked = nullptr; // nullptr = always owned
    // pouch.icon_scale = 1.0f; // size in the item wheel, 1 = like the game items
    // pouch.te_online = 1; // on the Online page instead of the Modded one, only there while TE Online is on

    // the Advanced UI shows the wallet in 3D, so you can provide a model for it here
    // pouch.model = "models/rupee_pouch.bmd";
    // pouch.model_brk = "models/rupee_pouch.brk"; // optional
    // pouch.model_scale = 1.0f; // 1 = fills the preview box
    pouch.use = use_pouch;
    pouch.get_count = pouch_count;
    svc_te_items->add_item(mod_ctx, &pouch, &s_pouch);

    // combined items, one per bomb type
    const char* const ids[3] = {"example.bomb_boomerang", "example.water_bomb_boomerang", "example.bombling_boomerang"};
    const char* const names[3] = {"Bomb Boomerang", "Water Bomb Boomerang", "Bombling Boomerang"};
    const uint32_t bombs[3] = {dItemNo_NORMAL_BOMB_e, dItemNo_WATER_BOMB_e, dItemNo_POKE_BOMB_e};
    for (int i = 0; i < 3; i++) {
        TwilitEssentialsItemDesc bombBoomerang = TWILIT_ESSENTIALS_ITEM_DESC_INIT;
        bombBoomerang.id = ids[i];
        bombBoomerang.name = names[i];
        bombBoomerang.description = "The Gale Boomerang with a bomb tied to it.\n"
                                    "{bullet}Throw it like the boomerang.";
        bombBoomerang.combine_a_item = dItemNo_BOOMERANG_e;
        bombBoomerang.combine_b_item = bombs[i];
        // Link throws the real boomerang, get_item_button tells you when it is the combined one
        bombBoomerang.use_item = dItemNo_BOOMERANG_e;
        // text on R in the item wheel, nullptr = "Combine"
        // bombBoomerang.combine_text = "Combine with xyz";
        // bombBoomerang.combine_text = "example.tie_on_bombs"; // key in res/localization/<lang>/items/items.json
        // no own icon, the bombs show behind the game's boomerang icon like bomb arrows
        bombBoomerang.icon_item = dItemNo_BOOMERANG_e;
        // model straight out of the game's archive
        bombBoomerang.model = "dvd:/res/Object/O_gD_boom.arc/bmdr/o_gd_boom.bmd";
        svc_te_items->add_item(mod_ctx, &bombBoomerang, &s_bombBoomerangs[i]);
    }
    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError*) {
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError*) {
    if (svc_te_items && s_pouch != 0) svc_te_items->remove_item(mod_ctx, s_pouch);

    for (TwilitEssentialsItemHandle& handle : s_bombBoomerangs) {
        if (svc_te_items && handle != 0) svc_te_items->remove_item(mod_ctx, handle);

        handle = 0;
    }

    s_pouch = 0;
    return MOD_OK;
}

}
