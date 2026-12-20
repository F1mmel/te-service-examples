#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_ITEMS_SERVICE_ID "com.dusklight.twilit_essentials.items"
#define TWILIT_ESSENTIALS_ITEMS_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_ITEMS_SERVICE_MINOR 4u

// Maximum length of an item id
#define TWILIT_ESSENTIALS_ITEM_ID_MAX 63u

// Items per Modded page in the item wheel and Advanced UI (extra pages appear automatically)
#define TWILIT_ESSENTIALS_ITEMS_PER_PAGE 20u

// Legacy alias kept for source compatibility; there is no longer a 20-item limit
#define TWILIT_ESSENTIALS_MAX_ITEMS TWILIT_ESSENTIALS_ITEMS_PER_PAGE

// Returned by get_item_button when the item is on no button
#define TWILIT_ESSENTIALS_ITEM_BUTTON_NONE 0xFFu

typedef uint64_t TwilitEssentialsItemHandle;

// File paths: "x.bti" in the mod's res, "x.arc/bmdr/x.bmd" inside an uncompressed .arc there, "dvd:/res/Object/Boom.arc/bmdr/boom.bmd" from the game disc

// Texts: name, description and combine_text can be keys from the mod's res/localization/<lang>/items/items.json
// (lang = en, de, fr, es, it, flat {"key": "text"} like Twilit Essentials' own). They follow the language picked in
// Twilit Essentials, and languages from the localization service translate them too. Plain text works as well.

// An item on the Modded page of the item wheel and the Advanced UI, the player puts it on X, Y or Z
struct TwilitEssentialsItemDesc {
    // Size of the struct, used for version compatibility
    uint32_t struct_size;

    // Unique id, the buttons remember the item by it, so keep it the same between versions
    const char* id;

    // Display name shown in the wheel
    const char* name;

    // Info window text, lines wrap on their own, \n only before a {bullet}, {btn:A} etc. draw the button
    const char* description;

    // Icon .bti (see file paths above), or a game item whose icon is used instead, a combined item then shows its other part behind it like bomb arrows
    const char* icon;
    uint32_t icon_item;

    // Checks whether the player owns the item, nullptr = always owned
    uint32_t (*is_unlocked)(void* user_data);

    // Called when the button is pressed, return 0 for the error sound, can be nullptr with use_item
    uint32_t (*use)(void* user_data);

    // Optional number shown under the icon, return 0 for none
    uint32_t (*get_count)(void* user_data, int32_t* out_count, int32_t* out_max);

    // Custom data passed to the callbacks
    void* user_data;

    // Size in the item wheel, 1 = as big as the game's own items there
    float icon_scale;

    // .bmd for the 3D preview in the Advanced UI (see file paths above), nullptr = icon_item's model
    const char* model;

    // Optional .btk and .brk animations for the model, both loop
    const char* model_btk;
    const char* model_brk;

    // Size of the model in the preview, 1 = fills the box like the game's items
    float model_scale;

    // Combined item of two parts (game item number or item id)
    uint32_t combine_a_item;
    const char* combine_a_id;
    uint32_t combine_b_item;
    const char* combine_b_id;

    // Game item Link uses instead of calling use (the other item part becomes its mix item)
    uint32_t use_item;

    // Text on R in the item wheel while this combined item can be made, nullptr = "Combine"
    const char* combine_text;

    // 1 = TE Online item, it goes on the Online page instead of the Modded one and only exists while TE Online is on (since 1.4)
    uint32_t te_online;
};

#define TWILIT_ESSENTIALS_ITEM_DESC_INIT                                                                  \
    {sizeof(TwilitEssentialsItemDesc), nullptr, nullptr, nullptr, nullptr, 0xFFu, nullptr, nullptr, nullptr, \
        nullptr, 1.0f, nullptr, nullptr, nullptr, 1.0f, 0xFFu, nullptr, 0xFFu, nullptr, 0xFFu, nullptr, 0u}

struct TwilitEssentialsItemsService {
    ServiceHeader header;

    // Adds an item, the Modded page shows up as soon as there is one
    ModResult (*add_item)(ModContext* caller, const TwilitEssentialsItemDesc* desc, TwilitEssentialsItemHandle* out_handle);

    // Removes an item. The button keeps its id, so it comes back when the same id is added again
    ModResult (*remove_item)(ModContext* caller, TwilitEssentialsItemHandle handle);

    // Which button holds the item: 0 = X, 1 = Y, 2 = Z, TWILIT_ESSENTIALS_ITEM_BUTTON_NONE = none
    ModResult (*get_item_button)(ModContext* caller, TwilitEssentialsItemHandle handle, uint32_t* out_button);
};

MOD_DECLARE_SERVICE(TwilitEssentialsItemsService, svc_te_items, TWILIT_ESSENTIALS_ITEMS_SERVICE_ID,
    TWILIT_ESSENTIALS_ITEMS_SERVICE_MAJOR, TWILIT_ESSENTIALS_ITEMS_SERVICE_MINOR);
