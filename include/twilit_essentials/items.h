#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_ITEMS_SERVICE_ID "com.dusklight.twilit_essentials.items"
#define TWILIT_ESSENTIALS_ITEMS_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_ITEMS_SERVICE_MINOR 4u

#define TWILIT_ESSENTIALS_ITEM_ID_MAX 63u

#define TWILIT_ESSENTIALS_ITEMS_PER_PAGE 20u

// old name
#define TWILIT_ESSENTIALS_MAX_ITEMS TWILIT_ESSENTIALS_ITEMS_PER_PAGE

#define TWILIT_ESSENTIALS_ITEM_BUTTON_NONE 0xFFu

typedef uint64_t TwilitEssentialsItemHandle;

// files come from res/, or from the disc with "dvd:/res/Object/Boom.arc/bmdr/boom.bmd"

// texts can be keys from res/localization/<lang>/items/items.json

struct TwilitEssentialsItemDesc {
    uint32_t struct_size;

    // the buttons save this, dont change it later
    const char* id;

    const char* name;

    // {bullet} and {btn:A} work in here
    const char* description;

    // .bti or the icon of a game item
    const char* icon;
    uint32_t icon_item;

    // nullptr = always owned
    uint32_t (*is_unlocked)(void* user_data);

    // return 0 for the error sound, not needed with use_item
    uint32_t (*use)(void* user_data);

    // number under the icon, return 0 for none
    uint32_t (*get_count)(void* user_data, int32_t* out_count, int32_t* out_max);

    void* user_data;

    // 1 = like the game items
    float icon_scale;

    // .bmd for the Advanced UI, nullptr = model of icon_item
    const char* model;

    // optional, both loop
    const char* model_btk;
    const char* model_brk;

    float model_scale;

    // game item or item id for each part
    uint32_t combine_a_item;
    const char* combine_a_id;
    uint32_t combine_b_item;
    const char* combine_b_id;

    // Link uses this game item instead
    uint32_t use_item;

    // nullptr = "Combine"
    const char* combine_text;

    // 1 = only in TE Online, on the Online page (v1.4)
    uint32_t te_online;
};

#define TWILIT_ESSENTIALS_ITEM_DESC_INIT                                                                  \
    {sizeof(TwilitEssentialsItemDesc), nullptr, nullptr, nullptr, nullptr, 0xFFu, nullptr, nullptr, nullptr, \
        nullptr, 1.0f, nullptr, nullptr, nullptr, 1.0f, 0xFFu, nullptr, 0xFFu, nullptr, 0xFFu, nullptr, 0u}

struct TwilitEssentialsItemsService {
    ServiceHeader header;

    ModResult (*add_item)(ModContext* caller, const TwilitEssentialsItemDesc* desc, TwilitEssentialsItemHandle* out_handle);

    ModResult (*remove_item)(ModContext* caller, TwilitEssentialsItemHandle handle);

    // 0 = X, 1 = Y, 2 = Z
    ModResult (*get_item_button)(ModContext* caller, TwilitEssentialsItemHandle handle, uint32_t* out_button);
};

MOD_DECLARE_SERVICE(TwilitEssentialsItemsService, svc_te_items, TWILIT_ESSENTIALS_ITEMS_SERVICE_ID,
    TWILIT_ESSENTIALS_ITEMS_SERVICE_MAJOR, TWILIT_ESSENTIALS_ITEMS_SERVICE_MINOR);
