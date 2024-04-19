#include "SystemLanguage.h"

int32_t systemLanguage_getLanguage() {
    uint8_t language;
    GetLanguageParam(&language, sizeof(language));
    return language;
}

uint8_t* systemLanguage_getString(uint8_t* persianString, uint8_t* englishString, uint8_t* portugueseString) {
    switch (systemLanguage_getLanguage()) {
        case SYSTEM_LANGUAGE_PERSIAN:
            return persianString;
            break;
        case SYSTEM_LANGUAGE_ENGLISH:
            return englishString;
            break;
        case SYSTEM_LANGUAGE_PORTUGUESE:
            return portugueseString;
            break;

        default:
            break;
    }
    return "";
}
uint8_t* systemLanguage_getStringById(int64_t stringId) {
    return NULL;
}