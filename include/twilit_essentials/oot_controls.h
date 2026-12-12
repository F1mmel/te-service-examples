#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_OOT_CONTROLS_SERVICE_ID "com.dusklight.twilit_essentials.oot_controls"
#define TWILIT_ESSENTIALS_OOT_CONTROLS_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_OOT_CONTROLS_SERVICE_MINOR 0u

enum TwilitEssentialsOotAction : uint32_t {
    // R2, game X
    TWILIT_ESSENTIALS_OOT_ITEM = 0,

    // L1 with the second item option, game Y
    TWILIT_ESSENTIALS_OOT_ITEM_2 = 1,

    // R1, the game's R actions or the item list
    TWILIT_ESSENTIALS_OOT_R = 2,

    // Square with OoT Controls on, else B
    TWILIT_ESSENTIALS_OOT_SWORD = 3,

    // Circle with OoT Controls on, else A
    TWILIT_ESSENTIALS_OOT_PUT_AWAY = 4,

    // Game A
    TWILIT_ESSENTIALS_OOT_ACTION = 5,

    // Game Y
    TWILIT_ESSENTIALS_OOT_JUMP = 6,

    // Game L
    TWILIT_ESSENTIALS_OOT_TARGET = 7,
    TWILIT_ESSENTIALS_OOT_ACTION_COUNT = 8,
};

#define TWILIT_ESSENTIALS_OOT_BIT(action) (1u << (action))

struct TwilitEssentialsOotControlsState {
    uint32_t struct_size;
    uint32_t layout_on;

    // 0 as wolf and in menus
    uint32_t controls_on;

    // OoT Controls option
    uint32_t face_controls;
    uint32_t item_2_on;

    // TWILIT_ESSENTIALS_OOT_BIT per action
    uint32_t held;
    uint32_t pressed;
};

#define TWILIT_ESSENTIALS_OOT_CONTROLS_STATE_INIT {sizeof(TwilitEssentialsOotControlsState), 0, 0, 0, 0, 0, 0}

typedef uint64_t TwilitEssentialsOotRClaimHandle;

struct TwilitEssentialsOotRClaimDesc {
    uint32_t struct_size;

    // Return 1 and R1 is the game's R this frame
    uint32_t (*wants_r)(void* user_data);
    void* user_data;
};

#define TWILIT_ESSENTIALS_OOT_R_CLAIM_DESC_INIT {sizeof(TwilitEssentialsOotRClaimDesc), nullptr, nullptr}

struct TwilitEssentialsOotControlsService {
    ServiceHeader header;
    ModResult (*get_state)(TwilitEssentialsOotControlsState* out);

    // "R2", "RT", "ZR", empty when unbound
    ModResult (*get_label)(uint32_t action, char* out, uint32_t out_size);

    // Only while the hud draws, cx/cy is the middle
    ModResult (*draw_glyph)(uint32_t action, float cx, float cy, float height, uint8_t alpha);
    ModResult (*add_r_claim)(ModContext* caller, const TwilitEssentialsOotRClaimDesc* desc,
        TwilitEssentialsOotRClaimHandle* out_handle);
    ModResult (*remove_r_claim)(ModContext* caller, TwilitEssentialsOotRClaimHandle handle);
};

MOD_DECLARE_SERVICE(TwilitEssentialsOotControlsService, svc_te_oot_controls,
    TWILIT_ESSENTIALS_OOT_CONTROLS_SERVICE_ID, TWILIT_ESSENTIALS_OOT_CONTROLS_SERVICE_MAJOR,
    TWILIT_ESSENTIALS_OOT_CONTROLS_SERVICE_MINOR);
