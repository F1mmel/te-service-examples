#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_ID "com.dusklight.twilit_essentials.quick_access"
#define TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MINOR 3u

#define TWILIT_ESSENTIALS_QUICK_ACCESS_ID_MAX 63u

// all mods together
#define TWILIT_ESSENTIALS_QUICK_ACCESS_MAX_ITEMS 16u
#define TWILIT_ESSENTIALS_QUICK_ACCESS_MAX_PAGES 8u

typedef uint64_t TwilitEssentialsQuickAccessItemHandle;
typedef uint64_t TwilitEssentialsQuickAccessPageHandle;

struct TwilitEssentialsQuickAccessItemDesc {
    uint32_t struct_size;

    // saved with the slot, dont change it later
    const char* id;

    const char* name;

    // .bti or the icon of a game item
    const char* icon;
    uint32_t icon_item;

    uint32_t usable_in_air;

    uint32_t (*is_available)(void* user_data);

    // return 0 if nothing happened
    uint32_t (*use)(void* user_data);

    // number on the icon, like arrows
    uint32_t (*get_count)(void* user_data, int32_t* out_count, int32_t* out_max);

    void* user_data;

    // game item or item id for each part
    uint32_t combine_a_item;
    const char* combine_a_id;
    uint32_t combine_b_item;
    const char* combine_b_id;

    // Link takes this out first, like the bow
    uint32_t use_item;

    // from add_page, 0 = Mods page (v1.2)
    TwilitEssentialsQuickAccessPageHandle page;

    // 1 = gold frame, like the worn tunic (v1.2)
    uint32_t (*is_active)(void* user_data);

    // 1 = only in TE Online (v1.3)
    uint32_t te_online;

    // with te_online, also works in the game modes (v1.3)
    uint32_t is_emote;
};

#define TWILIT_ESSENTIALS_QUICK_ACCESS_ITEM_DESC_INIT                                          \
    {sizeof(TwilitEssentialsQuickAccessItemDesc), nullptr, nullptr, nullptr, 0xFFu, 0, nullptr, \
        nullptr, nullptr, nullptr, 0xFFu, nullptr, 0xFFu, nullptr, 0xFFu, 0, nullptr, 0u, 0u}

// own page next to Items and Tunics (v1.2)
struct TwilitEssentialsQuickAccessPageDesc {
    uint32_t struct_size;

    const char* id;

    const char* name;

    // 1 to 16
    uint32_t max_slots;

    // 1 = picking uses it, 0 = puts it on the button
    uint32_t use_on_pick;
};

#define TWILIT_ESSENTIALS_QUICK_ACCESS_PAGE_DESC_INIT \
    {sizeof(TwilitEssentialsQuickAccessPageDesc), nullptr, nullptr, 8u, 0u}

struct TwilitEssentialsQuickAccessService {
    ServiceHeader header;

    ModResult (*add_item)(ModContext* caller, const TwilitEssentialsQuickAccessItemDesc* desc,
        TwilitEssentialsQuickAccessItemHandle* out_handle);

    ModResult (*remove_item)(ModContext* caller, TwilitEssentialsQuickAccessItemHandle handle);

    // v1.2
    ModResult (*add_page)(ModContext* caller, const TwilitEssentialsQuickAccessPageDesc* desc,
        TwilitEssentialsQuickAccessPageHandle* out_handle);

    // remove its items first (v1.2)
    ModResult (*remove_page)(ModContext* caller, TwilitEssentialsQuickAccessPageHandle handle);
};

MOD_DECLARE_SERVICE(TwilitEssentialsQuickAccessService, svc_te_quick_access,
    TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_ID, TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MAJOR,
    TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MINOR);
