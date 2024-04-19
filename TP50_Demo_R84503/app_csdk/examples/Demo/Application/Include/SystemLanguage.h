#ifndef _SYSTEMLANGUAGE_H
#define _SYSTEMLANGUAGE_H


//#include "ParamManage.h"

#include"LanguageProcess.h"


typedef enum {
    SYSTEM_LANGUAGE_ENGLISH =ENGLISH_ID,
    SYSTEM_LANGUAGE_PORTUGUESE = PORTUGUESE_ID,
    SYSTEM_LANGUAGE_PERSIAN = FARSI_ID,
} SystemLanguage;



int32_t systemLanguage_getLanguage();
uint8_t* systemLanguage_getString(uint8_t* persianString, uint8_t* englishString, uint8_t* portugueseString) ;



#endif