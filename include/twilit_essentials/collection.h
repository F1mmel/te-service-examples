#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_COLLECTION_SERVICE_ID "com.dusklight.twilit_essentials.collection"
#define TWILIT_ESSENTIALS_COLLECTION_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_COLLECTION_SERVICE_MINOR 4u

enum TwilitEssentialsCollectionKind : uint32_t {
    TWILIT_ESSENTIALS_COLLECTION_SWORD = 0,
    TWILIT_ESSENTIALS_COLLECTION_SHIELD = 1,
    TWILIT_ESSENTIALS_COLLECTION_TUNIC = 2,
};

typedef uint64_t TwilitEssentialsCollectionSlotHandle;

// Will be eventually rewritten at some point since its kinda weird
struct TwilitEssentialsCollectionSlotDesc {
    uint32_t struct_size;

    uint32_t kind;
    uint32_t column;

    // the item Link really wears underneath
    uint32_t base_item;

    const char* name;
    const char* description;

    // .bti, or an .arc with file id
    const char* icon;
    uint32_t icon_arc_file_id;

    // .arc and its file ids
    const char* model_arc;
    uint32_t model_file_id;
    uint32_t sheath_file_id;

    float offset[3];
    float rotation[3];

    float scale;

    uint32_t pad_color;
    uint32_t iron_boots_hide_feet;

    uint32_t (*is_unlocked)(void* user_data);

    void* user_data;

    // looping .brk in model_arc, 0xFFFF = none (v1.1)
    uint32_t brk_file_id;

    // .bmd/.bdl instead of model_arc (v1.3)
    const char* model_bmd;

    // only with model_bmd (v1.3)
    const char* sheath_model;
    const char* model_brk;

    // swing or shield attack, nullptr = game sound (v1.4)
    const char* sound_attack;

    // when it hits something (v1.4)
    const char* sound_hit;

    // 0 to 2 (v1.4)
    float sound_volume;
};

#define TWILIT_ESSENTIALS_COLLECTION_SLOT_DESC_INIT                                      \
    {sizeof(TwilitEssentialsCollectionSlotDesc), 0, 0, 0xFFu, nullptr, nullptr, nullptr, \
        0xFFFFu, nullptr, 0, 0xFFFFu, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 1.0f,      \
        0xFFFFFFFFu, 1, nullptr, nullptr, 0xFFFFu, nullptr, nullptr, nullptr,            \
        nullptr, nullptr, 1.0f}

struct TwilitEssentialsCollectionService {
    ServiceHeader header;

    ModResult (*add_slot)(ModContext* caller, const TwilitEssentialsCollectionSlotDesc* desc,
        TwilitEssentialsCollectionSlotHandle* out_handle);

    ModResult (*remove_slot)(ModContext* caller, TwilitEssentialsCollectionSlotHandle handle);

    ModResult (*is_equipped)(ModContext* caller, TwilitEssentialsCollectionSlotHandle handle,
        uint32_t* out_equipped);

    ModResult (*refresh)(ModContext* caller);

    // kind has to stay the same (v1.1)
    ModResult (*update_slot)(ModContext* caller, TwilitEssentialsCollectionSlotHandle handle,
        const TwilitEssentialsCollectionSlotDesc* desc);

    // v1.1
    ModResult (*set_equipped)(ModContext* caller, TwilitEssentialsCollectionSlotHandle handle,
        uint32_t equipped);

    // takes over a game item, ignores kind, column and base_item (v1.2)
    ModResult (*replace_item)(ModContext* caller, uint32_t item,
        const TwilitEssentialsCollectionSlotDesc* desc, TwilitEssentialsCollectionSlotHandle* out_handle);
};

MOD_DECLARE_SERVICE(TwilitEssentialsCollectionService, svc_te_collection,
    TWILIT_ESSENTIALS_COLLECTION_SERVICE_ID, TWILIT_ESSENTIALS_COLLECTION_SERVICE_MAJOR,
    TWILIT_ESSENTIALS_COLLECTION_SERVICE_MINOR);