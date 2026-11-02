#pragma once

#include <mods/service.hpp>

#define TWILIT_ESSENTIALS_LOCALIZATION_SERVICE_ID "com.dusklight.twilit_essentials.localization"
#define TWILIT_ESSENTIALS_LOCALIZATION_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_LOCALIZATION_SERVICE_MINOR 0u

typedef uint64_t TwilitEssentialsLanguageHandle;

struct TwilitEssentialsLanguageDesc {
    uint32_t struct_size;

    const char* code;
    const char* name;

    // used for missing texts
    const char* fallback;

    // optional
    const char* (*translate)(const char* key, const char* text, void* user_data);

    void* user_data;
};

#define TWILIT_ESSENTIALS_LANGUAGE_DESC_INIT \
    {sizeof(TwilitEssentialsLanguageDesc), nullptr, nullptr, nullptr, nullptr, nullptr}

struct TwilitEssentialsLocalizationService {
    ServiceHeader header;

    ModResult (*add_language)(ModContext* caller, const TwilitEssentialsLanguageDesc* desc,
        TwilitEssentialsLanguageHandle* out_handle);

    ModResult (*remove_language)(ModContext* caller, TwilitEssentialsLanguageHandle handle);

    ModResult (*set_text)(ModContext* caller, TwilitEssentialsLanguageHandle handle, const char* key,
        const char* text);
};

MOD_DECLARE_SERVICE(TwilitEssentialsLocalizationService, svc_te_localization,
    TWILIT_ESSENTIALS_LOCALIZATION_SERVICE_ID, TWILIT_ESSENTIALS_LOCALIZATION_SERVICE_MAJOR,
    TWILIT_ESSENTIALS_LOCALIZATION_SERVICE_MINOR);