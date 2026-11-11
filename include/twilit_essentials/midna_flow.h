#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_MIDNA_FLOW_SERVICE_ID "com.dusklight.twilit_essentials.midna_flow"
#define TWILIT_ESSENTIALS_MIDNA_FLOW_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_MIDNA_FLOW_SERVICE_MINOR 0u

#define TWILIT_ESSENTIALS_MIDNA_BUTTON_LABEL_MAX 63u

typedef uint64_t TwilitEssentialsMidnaButtonHandle;

struct TwilitEssentialsMidnaButtonDesc {
    uint32_t struct_size;

    const char* label;

    // checked every frame, nullptr = always there
    uint32_t (*is_visible)(void* user_data);

    // runs once the menu is closed
    void (*on_select)(void* user_data);

    void* user_data;
};

#define TWILIT_ESSENTIALS_MIDNA_BUTTON_DESC_INIT \
    {sizeof(TwilitEssentialsMidnaButtonDesc), nullptr, nullptr, nullptr, nullptr}

struct TwilitEssentialsMidnaFlowService {
    ServiceHeader header;

    ModResult (*add_button)(ModContext* caller, const TwilitEssentialsMidnaButtonDesc* desc,
        TwilitEssentialsMidnaButtonHandle* out_handle);

    ModResult (*remove_button)(ModContext* caller, TwilitEssentialsMidnaButtonHandle handle);

    ModResult (*set_label)(ModContext* caller, TwilitEssentialsMidnaButtonHandle handle, const char* label);
};

MOD_DECLARE_SERVICE(TwilitEssentialsMidnaFlowService, svc_te_midna_flow,
    TWILIT_ESSENTIALS_MIDNA_FLOW_SERVICE_ID, TWILIT_ESSENTIALS_MIDNA_FLOW_SERVICE_MAJOR,
    TWILIT_ESSENTIALS_MIDNA_FLOW_SERVICE_MINOR);
