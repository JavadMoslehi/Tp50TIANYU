#include "MenuWidget.h"




// void menuWidget_setSequenceWidth(MenuWidget* thisMenuWidget, uint16_t sequenceWidth) {
//     if (thisMenuWidget) {
//         thisMenuWidget->w1 = sequenceWidth;
//     }
// }
// uint16_t menuWidget_getSequenceWidth(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->w1;
//     }
//     return 0;
// }
// void menuWidget_setTextWidth(MenuWidget* thisMenuWidget, uint16_t textWidth) {
//     if (thisMenuWidget) {
//         thisMenuWidget->w2 = textWidth;
//     }
// }
// uint16_t menuWidget_getTextWidth(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->w2;
//     }
//     return 0;
// }
// void menuWidget_setTextHeight(MenuWidget* thisMenuWidget, uint16_t textHeight) {
//     if (thisMenuWidget) {
//         thisMenuWidget->h = textHeight;
//     }
// }
// uint16_t menuWidget_getTextHeight(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->h;
//     }
//     return 0;
// }
// void menuWidget_setSequence(MenuWidget* thisMenuWidget, uint16_t sequence) {
//     if (thisMenuWidget) {
//         thisMenuWidget->seq = sequence;
//     }
// }
// uint16_t menuWidget_getSequence(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->seq;
//     }
//     return 0;
// }
// void menuWidget_setText(MenuWidget* thisMenuWidget, uint8_t* text) {
//     if (thisMenuWidget) {
//         if (strlen(text)) {
//             thisMenuWidget->pText = text;
//             thisMenuWidget->TextLen = strlen(thisMenuWidget->pText);
//         }
//     }
// }
// uint8_t* menuWidget_getText(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->pText;
//     }
//     return 0;
// }
// void menuWidget_setFontSequence(MenuWidget* thisMenuWidget, uint16_t fontSequence) {
//     if (thisMenuWidget) {
//         switch (fontSequence) {
//             case FONT_6X12:
//             case FONT_12X12:
//             case FONT_8X16:
//             case FONT_16X16:
//             case FONT_9X18:
//             case FONT_18X18:
//             case FONT_10X20:
//             case FONT_20X20:
//             case FONT_12X24:
//             case FONT_24X24:
//             case FONT_24X48:
//             case FONT_28X56:
//             case FONT_56X56:
//                 thisMenuWidget->FontSeq = fontSequence;
//                 break;
//             default:
//                 thisMenuWidget->FontSeq = DEFAULT_EN;
//                 break;
//         }
//     }
// }
// uint16_t menuWidget_getFontSequence(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->FontSeq;
//     }
//     return 0;
// }
// void menuWidget_setFontTextEnglish(MenuWidget* thisMenuWidget, uint16_t fontTextEnglish) {
//     if (thisMenuWidget) {
//         switch (fontTextEnglish) {
//             case FONT_6X12:
//             case FONT_12X12:
//             case FONT_8X16:
//             case FONT_16X16:
//             case FONT_9X18:
//             case FONT_18X18:
//             case FONT_10X20:
//             case FONT_20X20:
//             case FONT_12X24:
//             case FONT_24X24:
//             case FONT_24X48:
//             case FONT_28X56:
//             case FONT_56X56:
//                 thisMenuWidget->FontTextEn = fontTextEnglish;
//                 break;
//             default:
//                 thisMenuWidget->FontTextEn = DEFAULT_EN;
//                 break;
//         }
//     }
// }
// uint16_t menuWidget_getFontTextEnglish(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->FontTextEn;
//     }
//     return 0;
// }
// void menuWidget_setFontTextChineese(MenuWidget* thisMenuWidget, uint16_t fontTextChineese) {
//     if (thisMenuWidget) {
//         switch (fontTextChineese) {
//             case FONT_6X12:
//             case FONT_12X12:
//             case FONT_8X16:
//             case FONT_16X16:
//             case FONT_9X18:
//             case FONT_18X18:
//             case FONT_10X20:
//             case FONT_20X20:
//             case FONT_12X24:
//             case FONT_24X24:
//             case FONT_24X48:
//             case FONT_28X56:
//             case FONT_56X56:
//                 thisMenuWidget->FontTextCn = fontTextChineese;
//                 break;
//             default:
//                 thisMenuWidget->FontTextCn = DEFAULT_CN;
//                 break;
//         }
//     }
// }
// uint16_t menuWidget_getFontTextChineese(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->FontTextCn;
//     }
//     return 0;
// }
// void menuWidget_setForegroundColorSequence(MenuWidget* thisMenuWidget, uint16_t foregroundColorSequence) {
//     if (thisMenuWidget) {
//         thisMenuWidget->ForegroundColorSeq = foregroundColorSequence;
//     }
// }
// uint16_t menuWidget_getForegroundColorSequence(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->ForegroundColorSeq;
//     }
//     return 0;
// }
// void menuWidget_setBackgroundColorSequence(MenuWidget* thisMenuWidget, uint16_t backgroundColorSequence) {
//     if (thisMenuWidget) {
//         thisMenuWidget->BackgroundColorSeq = backgroundColorSequence;
//     }
// }
// uint16_t menuWidget_getBackgroundColorSequence(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->BackgroundColorSeq;
//     }
//     return 0;
// }
// void menuWidget_setForegroundColorText(MenuWidget* thisMenuWidget, uint16_t foregroundColorText) {
//     if (thisMenuWidget) {
//         thisMenuWidget->ForegroundColorText = foregroundColorText;
//     }
// }
// uint16_t menuWidget_getForegroundColorText(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->ForegroundColorText;
//     }
//     return 0;
// }
// void menuWidget_setBackgroundColorText(MenuWidget* thisMenuWidget, uint16_t backgroundColorText) {
//     if (thisMenuWidget) {
//         thisMenuWidget->BackgroundColorText = backgroundColorText;
//     }
// }
// uint16_t menuWidget_getBackgroundColorText(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->BackgroundColorText;
//     }
//     return 0;
// }
// void menuWidget_setAlign(MenuWidget* thisMenuWidget, uint16_t align) {
//     if (thisMenuWidget) {
//         switch (align) {
//             case ALIGN_L:
//             case ALIGN_M:
//             case ALIGN_R:
//             case ALIGN_J:
//                 thisMenuWidget->Align = align;
//             default:
//                 break;
//         }
//     }
// }
// uint16_t menuWidget_getAlign(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->Align;
//     }
//     return 0;
// }
// void menuWidget_setXCoordinate(MenuWidget* thisMenuWidget, uint16_t xCoordinate) {
//     if (thisMenuWidget) {
//         thisMenuWidget->x = xCoordinate;
//     }
// }
// uint16_t menuWidget_getXCoordinate(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->x;
//     }
//     return 0;
// }
// void menuWidget_setYCoordinate(MenuWidget* thisMenuWidget, uint16_t yCoordinate) {
//     if (thisMenuWidget) {
//         thisMenuWidget->y = yCoordinate;
//     }
// }
// uint16_t menuWidget_getYCoordinate(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->y;
//     }
//     return 0;
// }
// void menuWidget_setMode(MenuWidget* thisMenuWidget, uint16_t mode) {
//     if (thisMenuWidget) {
//         thisMenuWidget->Mode = mode;
//     }
// }
// uint16_t menuWidget_getMode(MenuWidget* thisMenuWidget) {
//     if (thisMenuWidget) {
//         return thisMenuWidget->Mode;
//     }
//     return 0;
// }

