#include "DateTime.h"

bool dateTime_isValidYear(int16_t year) {
    return (0 <= year);
}
bool dateTime_isValidMonth(int8_t month) {
    return (1 <= month && month <= 12);
}
bool dateTime_isValidDay(int8_t day) {
    return (1 <= day && day <= 31);
}
bool dateTime_isValidHour(int8_t hour) {
    return (0 <= hour && hour <= 23);
}
bool dateTime_isValidMinute(int8_t minute) {
    return (0 <= minute && minute <= 59);
}
bool dateTime_isValidSecond(int8_t second) {
    return (0 <= second && second <= 59);
}
bool dateTime_isValidDateTime(const DateTime* const thisTime) {
    return (!thisTime) &&
           dateTime_isValidYear(dateTime_getYear(thisTime)) &&
           dateTime_isValidMonth(dateTime_getMonth(thisTime)) &&
           dateTime_isValidDay(dateTime_getDay(thisTime)) &&
           dateTime_isValidHour(dateTime_getHour(thisTime)) &&
           dateTime_isValidMinute(dateTime_getMinute(thisTime)) &&
           dateTime_isValidSecond(dateTime_getSecond(thisTime)) &&
           dateTime_isValidWeekDay(dateTime_getWeekDay(thisTime));
}

//====================================================================================================================================
DateTime* const dateTime_reset(DateTime* const thisDateTime) {
    if (!thisDateTime)
        return (DateTime* const)0;
    memset(thisDateTime, 0, sizeof(DateTime));
    return thisDateTime;
}
//====================================================================================================================================
void dateTime_setYear(DateTime* const thisDateTime, int16_t year) {
    (thisDateTime && dateTime_isValidYear(year)) ? (thisDateTime->year = year) : (NULL);
}
int16_t dateTime_getYear(const DateTime* const thisDateTime) {
    return (thisDateTime ? thisDateTime->year : -1);
}
void dateTime_setMonth(DateTime* thisDateTime, int8_t month) {
    (thisDateTime && dateTime_isValidMonth(month)) ? (thisDateTime->month = month) : (NULL);
}
int8_t dateTime_getMonth(const DateTime* const thisDateTime) {
    return (thisDateTime ? thisDateTime->month : -1);
}
void dateTime_setDay(DateTime* thisDateTime, int8_t day) {
    (thisDateTime && dateTime_isValidDay(day)) ? (thisDateTime->day = day) : (NULL);
}
int8_t dateTime_getDay(const DateTime* const thisDateTime) {
    return (thisDateTime ? thisDateTime->day : -1);
}
void dateTime_setHour(DateTime* thisDateTime, int8_t hour) {
    (thisDateTime && dateTime_isValidHour(hour)) ? (thisDateTime->hour = hour) : (NULL);
}
int8_t dateTime_getHour(const DateTime* const thisDateTime) {
    return (thisDateTime ? thisDateTime->hour : -1);
}
void dateTime_setMinute(DateTime* thisDateTime, int8_t minute) {
    (thisDateTime && dateTime_isValidMinute(minute)) ? (thisDateTime->minute = minute) : (NULL);
}
int8_t dateTime_getMinute(const DateTime* const thisDateTime) {
    return (thisDateTime ? thisDateTime->minute : -1);
}
void dateTime_setSecond(DateTime* thisDateTime, int8_t second) {
    (thisDateTime && dateTime_isValidSecond(second)) ? (thisDateTime->second = second) : (NULL);
}
int8_t dateTime_getSecond(const DateTime* const thisDateTime) {
    return (thisDateTime ? thisDateTime->second : -1);
}
DateTime* const dateTime_dateTime(DateTime* const thisDateTime, int16_t year, int8_t month, int8_t day, int8_t hour, int8_t minute, int8_t second) {
    if (!thisDateTime)
        return (DateTime* const)0;
    dateTime_reset(thisDateTime);
    dateTime_setYear(thisDateTime, year);
    dateTime_setMonth(thisDateTime, month);
    dateTime_setDay(thisDateTime, day);
    dateTime_setHour(thisDateTime, hour);
    dateTime_setMinute(thisDateTime, minute);
    dateTime_setSecond(thisDateTime, second);
    return thisDateTime;
}
int8_t* const dateTime_toString(const DateTime* const thisDateTime, int8_t* const outputString, size_t outputStringTotalLength) {
    if (!thisDateTime || !outputString || (((int64_t)outputStringTotalLength) <= 0) || outputStringTotalLength - 1 < ((96 + 1) - (6 * 4) + (4 + 2 + 2 + 2 + 2 + 2))) {
        return (outputString != NULL) ? (outputString) : ((int8_t*)0);
    }
    memset(outputString, 0, outputStringTotalLength);
    sprintf(
        outputString,
        "DateTime[[year: %04d], [month: %02d], [day: %02d], [hour: %02d], [minute: %02d], [second: %02d]]",
        dateTime_getYear(thisDateTime),
        dateTime_getMonth(thisDateTime),
        dateTime_getDay(thisDateTime),
        dateTime_getHour(thisDateTime),
        dateTime_getMinute(thisDateTime),
        dateTime_getSecond(thisDateTime));
    return outputString;
}
int8_t* const dateTime_toStringInFormatYyyyMmDdHhMmSs(const DateTime* const thisDateTime, int8_t* const outputString, size_t outputStringTotalLength) {
    if (!thisDateTime || !outputString || (((int64_t)outputStringTotalLength) <= 0) || outputStringTotalLength - 1 < 14) {
        // debug_sendToPort(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__, "1", NULL);
        return (outputString != NULL) ? (outputString) : ((int8_t*)0);
    }
    memset(outputString, 0, outputStringTotalLength);
    sprintf(
        outputString,
        "%04d%02d%02d%02d%02d%02d",
        dateTime_getYear(thisDateTime),
        dateTime_getMonth(thisDateTime),
        dateTime_getDay(thisDateTime),
        dateTime_getHour(thisDateTime),
        dateTime_getMinute(thisDateTime),
        dateTime_getSecond(thisDateTime));
    return outputString;
}
uint8_t* dateTime_toStatndardFormat(DateTime* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) {
    if ((!__this__) || (!outputString) || (outputStringTotalCapacity - 1 < 19)) {
        return outputString ? outputString : NULL;
    }
    //=============================================================================
    memset(outputString, 0, outputStringTotalCapacity);
    //=============================================================================
    uint8_t stringOfYyyyMmDdHhMmSs[14 + 1] = {0};
    dateTime_toStringInFormatYyyyMmDdHhMmSs(__this__, stringOfYyyyMmDdHhMmSs, ARRAY_LENGTH(stringOfYyyyMmDdHhMmSs));
    //=============================================================================
    uint8_t dateSeparatorString[1 + 1] = {0};
    // if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
    //     strcpy(dateSeparatorString, "/");
    // } else {
    //     strcpy(dateSeparatorString, "/");
    // }
    strcpy(dateSeparatorString, "/");
    //=============================================================================
    uint8_t timeSeparatorFromDateString[1 + 1] = {0};
    strcpy(timeSeparatorFromDateString, "-");
    //=============================================================================
    uint8_t timeSeparatorString[1 + 1] = {0};
    strcpy(timeSeparatorString, ":");
    //=============================================================================
    strncpy(outputString + string_length(outputString), stringOfYyyyMmDdHhMmSs + 0, 4);
    strncpy(outputString + string_length(outputString), dateSeparatorString, string_length(dateSeparatorString));
    strncpy(outputString + string_length(outputString), stringOfYyyyMmDdHhMmSs + 4, 2);
    strncpy(outputString + string_length(outputString), dateSeparatorString, string_length(dateSeparatorString));
    strncpy(outputString + string_length(outputString), stringOfYyyyMmDdHhMmSs + 4 + 2, 2);
    strncpy(outputString + string_length(outputString), timeSeparatorFromDateString, string_length(timeSeparatorFromDateString));
    strncpy(outputString + string_length(outputString), stringOfYyyyMmDdHhMmSs + 4 + 2 + 2, 2);
    strncpy(outputString + string_length(outputString), timeSeparatorString, string_length(timeSeparatorString));
    strncpy(outputString + string_length(outputString), stringOfYyyyMmDdHhMmSs + 4 + 2 + 2 + 2, 2);
    strncpy(outputString + string_length(outputString), timeSeparatorString, string_length(timeSeparatorString));
    strncpy(outputString + string_length(outputString), stringOfYyyyMmDdHhMmSs + 4 + 2 + 2 + 2 + 2, 2);
        //=============================================================================
    return outputString;
}

DateTime* const dateTime_convertYyyyMmDdHhMmSsFormatStringToDateTime(DateTime* const outputDateTime, const uint8_t* const inputYyyyMmDdHhMmSsAsciiString) {
    if (
        (!outputDateTime) ||
        (string_isEmpty(inputYyyyMmDdHhMmSsAsciiString) &&
         (string_length(inputYyyyMmDdHhMmSsAsciiString) != 14) &&
         (!string_isDecimal(inputYyyyMmDdHhMmSsAsciiString)))) {
        return (!outputDateTime) ? NULL : (memset(outputDateTime, 0, sizeof(DateTime)), outputDateTime);
    }
    //================================================================================
    memset(outputDateTime, 0, sizeof(DateTime));
    //================================================================================
    uint8_t* p = inputYyyyMmDdHhMmSsAsciiString;
    size_t length = string_length(inputYyyyMmDdHhMmSsAsciiString);
    //================================================================================
    size_t i = 0;
    while (i < length) {
        uint8_t temp[4 + 1] = {0};
        strncpy(temp, p + i, (i == 0 ? 4 : 2));
        int16_t value = atoi(temp);
        switch (i) {
            case 0:
                dateTime_setYear(outputDateTime, (int16_t)value);
                break;
            case 4:
                dateTime_setMonth(outputDateTime, (int8_t)value);
                break;
            case 6:
                dateTime_setDay(outputDateTime, (int8_t)value);
                break;
            case 8:
                dateTime_setHour(outputDateTime, (int8_t)value);
                break;
            case 10:
                dateTime_setMinute(outputDateTime, (int8_t)value);
                break;
            case 12:
                dateTime_setSecond(outputDateTime, (int8_t)value);
                break;
            default:
                break;
        }
        (i == 0) ? (i += 4) : (i += 2);
    }
    //================================================================================
    // dateTime_debug(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__, "outputDateTime, ",outputDateTime, true);
    return outputDateTime;
}

DateTime* const dateTime_getCurrentDateTime(DateTime* const thisDateTime) {
    if (!thisDateTime) return NULL;
    uint8_t bcdDateTime[6] = {0};
    if (Lib_GetDateTime(bcdDateTime) != TY_OK) return thisDateTime;

    uint8_t asciiDateTimeString[(sizeof(bcdDateTime) * 2) + 1] = {0};
    BcdToAsc(bcdDateTime, (int8_t*)asciiDateTimeString, sizeof(bcdDateTime));
    // debug_sendToPort(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "asciiDateTimeString: %s", asciiDateTimeString);

    memset(thisDateTime, 0, sizeof(DateTime));
    size_t asciiDateTimeStringLength = string_length(asciiDateTimeString);
    for (size_t i = 0; i < asciiDateTimeStringLength; i += 2) {
        uint8_t temp[2 + 1] = {0};
        strncpy(temp, asciiDateTimeString + i, 2);
        int8_t value = (int8_t)atoi(temp);
        switch (i) {
            case 0:
                dateTime_setYear(thisDateTime, value + 2000);
                break;
            case 2:
                dateTime_setMonth(thisDateTime, value);
                break;
            case 4:
                dateTime_setDay(thisDateTime, value);
                break;
            case 6:
                dateTime_setHour(thisDateTime, value);
                break;
            case 8:
                dateTime_setMinute(thisDateTime, value);
                break;
            case 10:
                dateTime_setSecond(thisDateTime, value);
                break;
            default:
                break;
        }
    }
    // debug_sendToPort(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__,
    //                  "thisDateTime: ",
    //                  "%04d%02d%02d%02d%02d%02d",
    //                  thisDateTime->year,
    //                  thisDateTime->month,
    //                  thisDateTime->day,
    //                  thisDateTime->hour,
    //                  thisDateTime->minute,
    //                  thisDateTime->second);

    return thisDateTime;
}

DateTime* const dateTime_setCurrentDateTime(const DateTime* const thisDateTime) {
    if (!thisDateTime) return NULL;

    uint8_t asciiString[14 + 1] = {0};  //"20240708010203";
    dateTime_toStringInFormatYyyyMmDdHhMmSs(thisDateTime, asciiString, ARRAY_LENGTH(asciiString));

    uint8_t bcdString[7 + 1] = {0};
    AscToBcd(asciiString, bcdString, string_length(asciiString));
    Lib_SetDateTime(bcdString + 1);
    return thisDateTime;
}

void dateTime_debug(bool debugLevel, char* thisFile, char* thisFunction, long thisLine, char* title, const DateTime* const thisDateTime, bool yyyyMmDdHhMmSsFormatStringStatus) {
    if (debugLevel && thisDateTime) {
        uint8_t asciiDateTimsString[87 + 1] = {0};
        memset(asciiDateTimsString, 0, sizeof(asciiDateTimsString));
        (
            (yyyyMmDdHhMmSsFormatStringStatus)
                ? (dateTime_toString(thisDateTime, asciiDateTimsString, sizeof(asciiDateTimsString)))
                : (dateTime_toStringInFormatYyyyMmDdHhMmSs(thisDateTime, asciiDateTimsString, sizeof(asciiDateTimsString))));
        debug_sendToPort(DEBUG_LEVEL_ON_DATE_TIME_VALUE, thisFile, thisFunction, thisLine, title, "%s", asciiDateTimsString);
    }
}
void dateTime_demo() {
    DateTime dateTime;
    dateTime_reset(&dateTime);
    dateTime_debug(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__, "dateTime:", &dateTime, true);
    dateTime_reset(&dateTime);
    dateTime_getCurrentDateTime(&dateTime);
    dateTime_debug(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__, "dateTime:", &dateTime, true);

    dateTime_reset(&dateTime);
    dateTime_convertYyyyMmDdHhMmSsFormatStringToDateTime(&dateTime, "2024014141903");  // or you can use dateTime_dateTime(&newDateTime, 2027, 2, 2, 3, 3, 3);
    dateTime_debug(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__, "newDateTime, ", &dateTime, true);
    dateTime_setCurrentDateTime(&dateTime);
    dateTime_reset(&dateTime);
    dateTime_getCurrentDateTime(&dateTime);
    dateTime_debug(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __FUNCTION__, __LINE__, "newDateTime, ", &dateTime, true);
}
DateTime* const dateTime_copy(DateTime* const thisDateTime, const DateTime* const inputDateTime) {
    if (!thisDateTime)
        return NULL;
    if (!inputDateTime)
        return thisDateTime;
    memset(thisDateTime, 0, sizeof(DateTime));
    if (dateTime_isValidDateTime(inputDateTime)) {
        *thisDateTime = *inputDateTime;
    }
    return thisDateTime;
}

int pv_km(int greg) {
    return ((greg / 400) + (greg / 4) - (greg / 100) + 2);
}
int pv_ki(int persian) {
    int y, y1, y2, y3, y4;
    y = (persian - 508);
    y1 = y / 128;
    y2 = y % 128;
    y3 = y2 / 33;
    y4 = y2 % 33;
    return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
}
int pv_rsm(int persian) {
    return pv_ki(persian - 1) - pv_km(persian + 620) + 355;
}
void dateTime_convertDateFromGregorianToPersian(DateTime* outputPersianDateTime, const DateTime* inputGregorianDateTime) {
    int mt[][12] = {{0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334}, {0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335}};
    int it[12] = {0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336};
    int r;
    int r2;
    int r3;
    int i;
    DateTime dtGreg;
    memcpy(&dtGreg, inputGregorianDateTime, sizeof(dtGreg));

    outputPersianDateTime->year = dtGreg.year - 621;
    r = pv_rsm(outputPersianDateTime->year);
    r3 = dtGreg.day + mt[pv_km(dtGreg.year) - pv_km(dtGreg.year - 1)][dtGreg.month - 1];
    if (r3 > r) {
        r2 = r3 - r;
    } else {
        outputPersianDateTime->year = outputPersianDateTime->year - 1;
        r2 = r3 + 365 + pv_ki(outputPersianDateTime->year) - pv_ki(outputPersianDateTime->year - 1) - r;
    }
    for (i = 1; i <= 12 && !(r2 <= it[i - 1]); i++) {
        ;
    }
    i--;

    outputPersianDateTime->day = r2 - it[i - 1];
    outputPersianDateTime->month = i;
    outputPersianDateTime->hour = dtGreg.hour;
    outputPersianDateTime->minute = dtGreg.minute;
    outputPersianDateTime->second = dtGreg.second;
    // outputPersianDateTime->weekDay = dtGreg.weekDay;
}

// struct DATE_TIME*const dateTime_copyDate(struct DATE_TIME*const thisDateTime, const struct DATE_TIME* const inputDateTime) {
// 	if (!thisDateTime)
// 		return (struct DATE_TIME*)0;
// 	if (!inputDateTime)
// 		return thisDateTime;
// 	if (dateTime_isValidDateTime(inputDateTime)) {
// 		(*thisDateTime).Year = (*inputDateTime).Year;
// 		(*thisDateTime).Month = (*inputDateTime).Month;
// 		(*thisDateTime).Day = (*inputDateTime).Day;
// 		(*thisDateTime).weekDay = (*inputDateTime).weekDay;
// 	}
// 	return thisDateTime;
// }
// struct DATE_TIME*const dateTime_copyTime(struct DATE_TIME*const thisDateTime, const struct DATE_TIME* const inputDateTime) {
// 	if (!thisDateTime)
// 		return (struct DATE_TIME*)0;
// 	if (!inputDateTime)
// 		return thisDateTime;
// 	//if (dateTime_isValidDateTime(inputDateTime)) {
// 		(*thisDateTime).Hour = (*inputDateTime).Hour;
// 		(*thisDateTime).Minute = (*inputDateTime).Minute;
// 		(*thisDateTime).Second = (*inputDateTime).Second;
// 	//}
// 	return thisDateTime;
// }
// struct DATE_TIME*const dateTime_copy(struct DATE_TIME*const thisDateTime, const struct DATE_TIME* const inputDateTime) {
// 	if (!thisDateTime) {
// 		return (struct DATE_TIME*)0;
// 	}
// 	if (!inputDateTime) {
// 		return thisDateTime;
// 	}
// 	//if (dateTime_isValidDateTime(inputDateTime)) {//it has bug for validation, it must be checked in future
// 		memcpy(thisDateTime, inputDateTime, sizeof(struct DATE_TIME));
// 	//}
// 	return thisDateTime;
// }

// unsigned char dateTime_equals(const struct DATE_TIME* const thisDateTime, const struct DATE_TIME* const inputDateTime) {
// 	if (!thisDateTime && !inputDateTime)
// 		return 1;
// 	if ((!thisDateTime && inputDateTime) || (thisDateTime && !inputDateTime))
// 		return 0;
// 	if (thisDateTime == inputDateTime) {
// 		return 1;
// 	}
// 	return (
// 		(dateTime_getYear(thisDateTime) == dateTime_getYear(inputDateTime))
// 		&&
// 		(dateTime_getMonth(thisDateTime) == dateTime_getMonth(inputDateTime))
// 		&&
// 		(dateTime_getDay(thisDateTime) == dateTime_getDay(inputDateTime))
// 		&&
// 		(dateTime_getHour(thisDateTime) == dateTime_getHour(inputDateTime))
// 		&&
// 		(dateTime_getMinute(thisDateTime) == dateTime_getMinute(inputDateTime))
// 		&&
// 		(dateTime_getSecond(thisDateTime) == dateTime_getSecond(inputDateTime))
// 		&&
// 		(dateTime_getWeekDay(thisDateTime) == dateTime_getWeekDay(inputDateTime))
// 		);
// }
// //int dateTime_compare(const DateTime*const thisDateTime, const DateTime*const inputDateTime) {
// //	return memcmp(thisDateTime, inputDateTime, sizeof(DateTime));
// //}
// ////char* dateTime_getStringOfWeekDay(DateTime *thisDateTime) {
// ////	switch (thisDateTime->weekDay) {
// ////	case WEEK_DAY_MONDAY:
// ////		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_MONDAY);
// ////	case WEEK_DAY_TUESDAY:
// ////		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_TUESDAY);
// ////	case WEEK_DAY_WEDNESDAY:
// ////		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_WEDNESDAY);
// ////	case WEEK_DAY_THURSDAY:
// ////		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_THURSDAY);
// ////	case WEEK_DAY_FRIDAY:
// ////		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_FRIDAY);
// ////	case WEEK_DAY_SATURDAY:
// ////		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_SATURDAY);
// ////	case WEEK_DAY_SUNDAY:
// ////		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_SUNDAY);
// ////	default:
// ////		return (char *)stringsResource_getStringContent(IDS_NULL);
// ////	}
// ////}

// ////void dateTime_convertTimeToString(DateTime* thisDateTime, char* outputHhMmFormatString) {
// ////	sprintf(outputHhMmFormatString, "%2.2d%2.2d", thisDateTime->hour, thisDateTime->minute);
// ////}
// ////void dateTime_convertTimeToStringFormatHHMM(DateTime* thisDateTime, char* outputHhMmFormatString) {
// ////	sprintf(outputHhMmFormatString, "%2.2d:%2.2d", thisDateTime->hour, thisDateTime->minute);
// ////}
// ////void dateTime_convertDateToString(DateTime* thisDateTime, char* outputDateString) {
// ////	sprintf(outputDateString, "%4.4d%2.2d%2.2d", thisDateTime->year, thisDateTime->month, thisDateTime->day);
// ////}
// ////void dateTime_convertDateToStringFormatYYMMDD(DateTime* thisDateTime, char* outputYyMmDdFormatString) {
// ////	sprintf(outputYyMmDdFormatString, "%4.4d.%2.2d.%2.2d", thisDateTime->year, thisDateTime->month, thisDateTime->day);
// ////}
// ////void dateTime_convertHHMMStringTimeToDateTime(DateTime* outputDateTime, char inputHhMmFormatString[] ) {
// ////	char hour[2 + 1] = { 0 };
// ////	char minute[2 + 1] = { 0 };
// ////
// ////	memcpy(hour, inputHhMmFormatString + 0, 2);
// ////	memcpy(minute, inputHhMmFormatString + 2 + 1, 2);
// ////
// ////	outputDateTime->hour = (char)atol(hour);
// ////	outputDateTime->minute = (char)atol(minute);
// ////}
// ////DateTime* dateTime_convertStringToDateTime(DateTime* outputDateTime, char* inputYyMmDdHhMmSsString) {
// ////	char year[4 + 1] = { 0 };
// ////	char month[2 + 1] = { 0 };
// ////	char day[2 + 1] = { 0 };
// ////	char hour[2 + 1] = { 0 };
// ////	char minute[2 + 1] = { 0 };
// ////	char second[2 + 1] = { 0 };
// ////	//---------------------------------------------------------------------------------------------------------
// ////	strcpy(year, (char *)common_SubString(year, inputYyMmDdHhMmSsString, 0, 4));
// ////	strcpy(month, (char *)common_SubString(month, inputYyMmDdHhMmSsString, 4, 2));
// ////	strcpy(day, (char *)common_SubString(day, inputYyMmDdHhMmSsString, 6, 2));
// ////	strcpy(hour, (char *)common_SubString(hour, inputYyMmDdHhMmSsString, 8, 2));
// ////	strcpy(minute, (char *)common_SubString(minute, inputYyMmDdHhMmSsString, 10, 2));
// ////	strcpy(second, (char *)common_SubString(second, inputYyMmDdHhMmSsString, 12, 2));
// ////	//---------------------------------------------------------------------------------------------------------
// ////	outputDateTime->year = (short int)atoi(year);
// ////	outputDateTime->month = (char)atoi(month);
// ////	outputDateTime->day = (char)atoi(day);
// ////	outputDateTime->hour = (char)atoi(hour);
// ////	outputDateTime->minute = (char)atoi(minute);
// ////	outputDateTime->second = (char)atoi(second);
// ////	outputDateTime->weekDay = 0;
// ////	//---------------------------------------------------------------------------------------------------------
// ////	return outputDateTime;
// ////}
// ////void dateTime_convertStringShamsiToMiladi(char date[], DateTime* dtPersian) {
// ////	char year[4 + 1] = { 0 };
// ////	char month[2 + 1] = { 0 };
// ////	char day[2 + 1] = { 0 };
// ////	memcpy(year, date + 0, 4);
// ////	memcpy(month, date + 5, 2);
// ////	memcpy(day, date + 8, 2);
// ////	dtPersian->year = (short)atol(year);
// ////	dtPersian->month = (char)atol(month);
// ////	dtPersian->day = (char)atol(day);
// ////}
// //
// //
// //
// //
// //
// //
// //
// //
// ////unsigned char dateTime_isSolarYearLeapOrNot(int inputSolarYear) {
// ////	unsigned char isThisYearLeapOrNot = 0;// false;
// ////	int persianLeapYears[11] = { 1399, 1403, 1408, 1412, 1416, 1420, 1424, 1428, 1432, 1436, 1441 };
// ////	int i;
// ////	for (i = 0; i < 12; i++) {
// ////		if (inputSolarYear == persianLeapYears[i]) {
// ////			isThisYearLeapOrNot = 1;// TRUE;
// ////			break;
// ////		}
// ////		else {
// ////			continue;
// ////		}
// ////	}
// ////	return isThisYearLeapOrNot;
// ////}
// ////int dateTime_getLeftDaysToEndOfSolarYear(DateTime *solarDateTime) {
// ////#define NUMBER_OF_FARVARDIN_DAYS	31
// ////#define	NUMBER_OF_ORDIBEHESHT_DAYS	31
// ////#define	NUMBER_OF_KHORDAD_DAYS		31
// ////#define	NUMBER_OF_TIR_DAYS			31
// ////#define	NUMBER_OF_MORDAD_DAYS		31
// ////#define	NUMBER_OF_SHAHRIVAR_DAYS	31
// ////#define	NUMBER_OF_MEHR_DAYS			30
// ////#define	NUMBER_OF_ABAN_DAYS			30
// ////#define	NUMBER_OF_AZAR_DAYS			30
// ////#define	NUMBER_OF_DEY_DAYS			30
// ////#define	NUMBER_OF_BAHMAN_DAYS		30
// ////#define	NUMBER_OF_ESFAND_DAYS		29
// ////	typedef enum {
// ////		FARVARDIN = 1,
// ////		ORDIBEHESHT = 2,
// ////		KHORDAD = 3,
// ////		TIR = 4,
// ////		MORDAD = 5,
// ////		SHAHRIVAR = 6,
// ////		MEHR = 7,
// ////		ABAN = 8,
// ////		AZAR = 9,
// ////		DEY = 10,
// ////		BAHMAN = 11,
// ////		ESFAND = 12
// ////	} PersianMonths;
// ////	int remainDaysToEndOfYear = 0;
// ////	char isThisYearLeapOrNot = dateTime_isSolarYearLeapOrNot((*(solarDateTime)).year);
// ////	//============================================================================================================
// ////
// ////	switch ((*(solarDateTime)).month) {
// ////	case FARVARDIN:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_FARVARDIN_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_ORDIBEHESHT_DAYS)+
// ////				(NUMBER_OF_KHORDAD_DAYS)+
// ////				(NUMBER_OF_TIR_DAYS)+
// ////				(NUMBER_OF_MORDAD_DAYS)+
// ////				(NUMBER_OF_SHAHRIVAR_DAYS)+
// ////				(NUMBER_OF_MEHR_DAYS)+
// ////				(NUMBER_OF_ABAN_DAYS)+
// ////				(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case ORDIBEHESHT:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_ORDIBEHESHT_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_KHORDAD_DAYS)+
// ////				(NUMBER_OF_TIR_DAYS)+
// ////				(NUMBER_OF_MORDAD_DAYS)+
// ////				(NUMBER_OF_SHAHRIVAR_DAYS)+
// ////				(NUMBER_OF_MEHR_DAYS)+
// ////				(NUMBER_OF_ABAN_DAYS)+
// ////				(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case KHORDAD:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_KHORDAD_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_TIR_DAYS)+
// ////				(NUMBER_OF_MORDAD_DAYS)+
// ////				(NUMBER_OF_SHAHRIVAR_DAYS)+
// ////				(NUMBER_OF_MEHR_DAYS)+
// ////				(NUMBER_OF_ABAN_DAYS)+
// ////				(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case TIR:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_TIR_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_MORDAD_DAYS)+
// ////				(NUMBER_OF_SHAHRIVAR_DAYS)+
// ////				(NUMBER_OF_MEHR_DAYS)+
// ////				(NUMBER_OF_ABAN_DAYS)+
// ////				(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case MORDAD:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_MORDAD_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_SHAHRIVAR_DAYS)+
// ////				(NUMBER_OF_MEHR_DAYS)+
// ////				(NUMBER_OF_ABAN_DAYS)+
// ////				(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case SHAHRIVAR:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_SHAHRIVAR_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_MEHR_DAYS)+
// ////				(NUMBER_OF_ABAN_DAYS)+
// ////				(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case MEHR:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_MEHR_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_ABAN_DAYS)+
// ////				(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case ABAN:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_ABAN_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_AZAR_DAYS)+
// ////				(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////
// ////	}
// ////	break;
// ////	case AZAR:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_AZAR_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_DEY_DAYS)+
// ////				(NUMBER_OF_BAHMAN_DAYS)+
// ////				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////	}
// ////	break;
// ////	case DEY:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_DEY_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(NUMBER_OF_BAHMAN_DAYS)
// ////				+
// ////				((isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS))
// ////				);
// ////	}
// ////	break;
// ////	case BAHMAN:
// ////	{
// ////		remainDaysToEndOfYear =
// ////			(NUMBER_OF_BAHMAN_DAYS - (*(solarDateTime)).day)
// ////			+
// ////			(
// ////			(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
// ////				);
// ////	}
// ////	break;
// ////	case ESFAND:
// ////	{
// ////		remainDaysToEndOfYear = ((isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS) - (*(solarDateTime)).day);
// ////	}
// ////	break;
// ////	default:
// ////		return -1;
// ////	}
// ////	return remainDaysToEndOfYear;
// ////}
// ////int dateTime_getSpentDaysFromStartOfSolarYear(DateTime *solarDateTime) {
// ////#define NUMBER_OF_FARVARDIN_DAYS	31
// ////#define	NUMBER_OF_ORDIBEHESHT_DAYS	31
// ////#define	NUMBER_OF_KHORDAD_DAYS		31
// ////#define	NUMBER_OF_TIR_DAYS			31
// ////#define	NUMBER_OF_MORDAD_DAYS		31
// ////#define	NUMBER_OF_SHAHRIVAR_DAYS	31
// ////#define	NUMBER_OF_MEHR_DAYS			30
// ////#define	NUMBER_OF_ABAN_DAYS			30
// ////#define	NUMBER_OF_AZAR_DAYS			30
// ////#define	NUMBER_OF_DEY_DAYS			30
// ////#define	NUMBER_OF_BAHMAN_DAYS		30
// ////#define	NUMBER_OF_ESFAND_DAYS		29
// ////	typedef enum {
// ////		FARVARDIN = 1,
// ////		ORDIBEHESHT = 2,
// ////		KHORDAD = 3,
// ////		TIR = 4,
// ////		MORDAD = 5,
// ////		SHAHRIVAR = 6,
// ////		MEHR = 7,
// ////		ABAN = 8,
// ////		AZAR = 9,
// ////		DEY = 10,
// ////		BAHMAN = 11,
// ////		ESFAND = 12
// ////	} PersianMonths;
// ////	int leftDaysToEndOfYear = 0;
// ////	char isThisYearLeapOrNot = dateTime_isSolarYearLeapOrNot((*(solarDateTime)).year);
// ////	//============================================================================================================
// ////
// ////	switch ((*(solarDateTime)).month) {
// ////	case FARVARDIN:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day;
// ////	}
// ////	break;
// ////	case ORDIBEHESHT:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case KHORDAD:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case TIR:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case MORDAD:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case SHAHRIVAR:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case MEHR:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case ABAN:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case AZAR:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case DEY:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case BAHMAN:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_DEY_DAYS + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	case ESFAND:
// ////	{
// ////		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_BAHMAN_DAYS + NUMBER_OF_DEY_DAYS + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
// ////	}
// ////	break;
// ////	default:
// ////		return -1;
// ////	}
// ////	return leftDaysToEndOfYear;
// ////}
// ////void dateTime_copyTimeFromGregorianToPersian(const DateTime *gregorianDateTime, DateTime *persianDateTime) {
// ////	(*(persianDateTime)).hour = (*(gregorianDateTime)).hour;
// ////	(*(persianDateTime)).minute = (*(gregorianDateTime)).minute;
// ////	(*(persianDateTime)).second = (*(gregorianDateTime)).second;
// ////}
// ////
// ////
// ////
// ////
// ////
// ////
// ////int pv_km(int greg) {
// ////	return ((greg / 400) + (greg / 4) - (greg / 100) + 2);
// ////}
// ////
// ////int pv_ki(int persian) {
// ////	int y, y1, y2, y3, y4;
// ////	y = (persian - 508);
// ////	y1 = y / 128;
// ////	y2 = y % 128;
// ////	y3 = y2 / 33;
// ////	y4 = y2 % 33;
// ////	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
// ////}
// ////int pv_rsm(int persian) {
// ////	return pv_ki(persian - 1) - pv_km(persian + 620) + 355;
// ////}
// ////void dateTime_convertDateFromGregorianToPersian(DateTime *outputPersianDateTime, const DateTime *inputGregorianDateTime) {
// ////	int mt[][12] = { { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 },{ 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 } };
// ////	int it[12] = { 0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336 };
// ////	int r;
// ////	int r2;
// ////	int r3;
// ////	int i;
// ////	DateTime dtGreg;
// ////	memcpy(&dtGreg, inputGregorianDateTime, sizeof(dtGreg));
// ////
// ////	outputPersianDateTime->year = dtGreg.year - 621;
// ////	r = pv_rsm(outputPersianDateTime->year);
// ////	r3 = dtGreg.day + mt[pv_km(dtGreg.year) - pv_km(dtGreg.year - 1)][dtGreg.month - 1];
// ////	if (r3 > r) {
// ////		r2 = r3 - r;
// ////	}
// ////	else {
// ////		outputPersianDateTime->year = outputPersianDateTime->year - 1;
// ////		r2 = r3 + 365 + pv_ki(outputPersianDateTime->year) - pv_ki(outputPersianDateTime->year - 1) - r;
// ////	}
// ////	for (i = 1; i <= 12 && !(r2 <= it[i - 1]); i++) {
// ////		;
// ////	}
// ////	i--;
// ////
// ////	outputPersianDateTime->day = r2 - it[i - 1];
// ////	outputPersianDateTime->month = i;
// ////	outputPersianDateTime->hour = dtGreg.hour;
// ////	outputPersianDateTime->minute = dtGreg.minute;
// ////	outputPersianDateTime->second = dtGreg.second;
// ////	outputPersianDateTime->weekDay = dtGreg.weekDay;
// ////
// ////
// ////
// ////
// ////}
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// ////int dateTime_getDayofYear(int Month, int day) {
// ////	int days = 0;
// ////	if (Month == 12) {
// ////		days += (6 * 31) + (5 * 30);
// ////	}
// ////	else if (Month > 6) {
// ////		days += 186;
// ////		days += (Month - 7) * 30;
// ////	}
// ////	else {
// ////		days += (Month - 1) * 31;
// ////	}
// ////	days += day;
// ////
// ////	return days;
// ////}
// ////
// ////
// ////unsigned int dateTime_generateRandomNumberFromThisTime(const DateTime* dateTime) {
// ////	return(unsigned int)
// ////		(dateTime->year + dateTime->month + dateTime->day + dateTime->hour + dateTime->minute + dateTime->second + dateTime->weekDay);
// ////}
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////
// ////int it[12] = { 0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336 };
// ////int mt[][12] = { { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 },{ 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 } };
// ////
// ////
// ////
// ////
// ////
// ////
// ////int dateTime_convertToGregorianDate_ki(int shamsi) {
// ////	int y;
// ////	int y1;
// ////	int y2;
// ////	int y3;
// ////	int y4;
// ////	y = (shamsi - 508);
// ////	y1 = y / 128;
// ////	y2 = y % 128;
// ////	y3 = y2 / 33;
// ////	y4 = y2 % 33;
// ////	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
// ////}
// ////
// ////int dateTime_convertToGregorianDate_km(int milady) {
// ////	return ((milady / 400) + (milady / 4) - (milady / 100) + 2);
// ////}
// ////int dateTime_convertToMiladiDate_rsm(int shamsi) {
// ////	return dateTime_convertToGregorianDate_ki(shamsi - 1) - dateTime_convertToGregorianDate_km(shamsi + 620) + 355;
// ////}
// ////void dateTime_convertDateFromPersianToGregorian(DateTime* outputGregorianDateTime,const DateTime* inputPersianDateTime) {
// ////	int r, r1, r2, i, mk;
// ////	outputGregorianDateTime->year = inputPersianDateTime->year + 621;
// ////	r = dateTime_convertToMiladiDate_rsm(inputPersianDateTime->year);
// ////	r1 = inputPersianDateTime->day + it[inputPersianDateTime->month - 1];
// ////	r2 = r + r1;
// ////	mk = dateTime_convertToGregorianDate_km(outputGregorianDateTime->year) - dateTime_convertToGregorianDate_km(outputGregorianDateTime->year - 1);
// ////	if (r2 > (365 + mk)) {
// ////		outputGregorianDateTime->year = outputGregorianDateTime->year + 1;
// ////		r2 = r2 - 365 + mk;
// ////		mk = dateTime_convertToGregorianDate_km(outputGregorianDateTime->year) - dateTime_convertToGregorianDate_km(outputGregorianDateTime->year - 1);
// ////	}
// ////	for (i = 1; i <= 12 && r2 > mt[mk][i - 1]; i++);
// ////	i--;
// ////	outputGregorianDateTime->day = r2 - mt[mk][i - 1];
// ////	outputGregorianDateTime->month = i;
// ////}
// ////
// //
// ////
// ////
// ////
// //
// //
// //
// //
// //
// ////======================================================================================================
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //
// //#define _DATE_TYPE_JALALI	0
// //#define _DATE_TYPE_MILADI	1
// //
// //#define remDateCmp(rd1, rd2) 				(rd1->y == rd2->y ? (rd1->m == rd2->m ? (rd1->d == rd2->d ? 0 : (rd1->d > rd2->d ? 1 : -1)) : (rd1->m > rd2->m ? 1 : -1)) : (rd1->y > rd2->y ? 1 : -1))
// //#define remDateIsYearCabiseh_MILADI(year) 	(((year)%4) == 0)
// //
// //struct remDate {
// //	short y;
// //	char m;
// //	char d;
// //} _dtRef[2] = { {1380, 1, 1}, {2001, 3, 21}};
// //
// //int it[12] = {0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336};
// //int mt[][12] = { {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334},
// //				 {0, 31, 60, 91, 121, 152, 182,213, 244, 274, 305, 335}};
// //
// //int pv_km(int greg)
// //{
// //	return ((greg / 400) + (greg / 4) - (greg / 100) + 2);
// //}
// //
// //int pv_ki(int persian)
// //{
// //	int y, y1, y2, y3, y4;
// //	y = (persian - 508);
// //	y1 = y / 128;
// //	y2 = y % 128;
// //	y3 = y2 / 33;
// //	y4 = y2 % 33;
// //	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
// //}
// //
// //int pv_rsm(int persian)
// //{
// //	return pv_ki(persian - 1) - pv_km(persian + 620) + 355;
// //}
// //
// //unsigned char remDateIsYearCabiseh_JALALI(short year) {
// //	int nReminder;
// //	if (year < 1379) {
// //		nReminder = (1379 - year);
// //		nReminder = (33 - (nReminder % 33));
// //	} else {
// //		nReminder = (1379 - year);
// //		nReminder = (nReminder % 33);
// //	}
// //	return (nReminder % 4 == 0);
// //}
// //int remDateDayOfYear(int dtType, const struct remDate* dt) {
// //	int i, cDays = 0;
// //	unsigned char m[24] = {
// //							31, 31, 31,
// //							31, 31, 31,
// //							30, 30, 30,
// //							30, 30, 29,
// //							31, 28, 31,
// //							30, 31, 30,
// //							31, 31, 30,
// //							31, 30, 31};
// //
// //	if (dtType == _DATE_TYPE_JALALI && remDateIsYearCabiseh_JALALI(dt->y))
// //		m[11] += 1;
// //	else if (dtType == _DATE_TYPE_MILADI && remDateIsYearCabiseh_MILADI(dt->y))
// //		m[13] += 1;
// //
// //	for (i = 1; i < dt->m; i++)
// //		cDays += m[12 * dtType + i - 1];
// //
// //	return cDays + dt->d;
// //}
// //int remDateDaysBetween(int dtType, const struct remDate* dt1, const struct remDate* dt2) {
// //	int nCmp = remDateCmp(dt1, dt2);
// //	int cDays = 0;
// //
// //	if (nCmp == 0)
// //		return 0;
// //
// //	if (nCmp > 0) {
// //		int i = dt2->y;
// //		while (i < dt1->y) {
// //			cDays += ((dtType == _DATE_TYPE_JALALI ? remDateIsYearCabiseh_JALALI(i) : remDateIsYearCabiseh_MILADI(i)) ? 366 : 365);
// //			i++;
// //		}
// //		cDays += remDateDayOfYear(dtType, dt1);
// //		cDays -= remDateDayOfYear(dtType, dt2);
// //	} else {
// //		int i = dt1->y;
// //		while (i < dt2->y) {
// //			cDays += ((dtType == _DATE_TYPE_JALALI ? remDateIsYearCabiseh_JALALI(i) : remDateIsYearCabiseh_MILADI(i)) ? 366 : 365);
// //			i++;
// //		}
// //		cDays += remDateDayOfYear(dtType, dt2);
// //		cDays -= remDateDayOfYear(dtType, dt1);
// //		cDays = (0 - cDays);
// //	}
// //	return cDays;
// //}
// //
// //void remDateDaysAdd2Date(int dtType, const struct remDate* dt, int cDays, struct remDate* dtOut) {
// //	if (dtType == _DATE_TYPE_MILADI) {
// //		if (cDays < 0) {
// //			struct remDate dtTemp = {dt->y, dt->m, dt->d};
// //			while (cDays < 0) {
// //				dtTemp.y--;
// //				cDays += (remDateIsYearCabiseh_MILADI(dtTemp.y) ? 366 : 365);
// //			}
// //			if (remDateIsYearCabiseh_MILADI(dt->y) && remDateDayOfYear(dtType, dt) > 60) {
// //				cDays++;
// //			}
// //			remDateDaysAdd2Date(dtType, &dtTemp, cDays, dtOut);
// //		} else {
// //			int cDaysOfYear = remDateDayOfYear(dtType, dt);
// //			int cTaghsim = (cDays + cDaysOfYear) / (365 * 4 + 1);
// //			int cReminder = (cDays + cDaysOfYear) % (365 * 4 + 1);
// //
// //			dtOut->y = dt->y + cTaghsim * 4;
// //			while (cReminder > (remDateIsYearCabiseh_MILADI(dtOut->y) ? 366 : 365))
// //			{
// //				cReminder -= (remDateIsYearCabiseh_MILADI(dtOut->y) ? 366 : 365);
// //				dtOut->y++;
// //			}
// //
// //			{
// //				unsigned char m[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
// //				int i = 0;
// //
// //				if (remDateIsYearCabiseh_MILADI(dtOut->y))
// //					m[1] += 1;
// //
// //				while (cReminder > m[i])
// //				{
// //					cReminder -= m[i];
// //					i++;
// //				}
// //
// //				dtOut->m = i + 1;
// //				dtOut->d = cReminder;
// //			}
// //		}
// //	}
// //	else
// //	{
// //		if (cDays < 0)
// //		{
// //			struct remDate dtTemp = {dt->y, dt->m, dt->d};
// //
// //			while (cDays < 0)
// //			{
// //				dtTemp.y--;
// //				cDays += (remDateIsYearCabiseh_JALALI(dtTemp.y) ? 366 : 365);
// //			}
// //			remDateDaysAdd2Date(dtType, &dtTemp, cDays, dtOut);
// //		}
// //		else
// //		{
// //			int cDaysOfYear = remDateDayOfYear(dtType, dt);
// //			int cTaghsim = (cDays + cDaysOfYear) / ((365 * 4 + 1) * 8 + 365);
// //			int cReminder = (cDays + cDaysOfYear) % ((365 * 4 + 1) * 8 + 365);
// //
// //			dtOut->y = dt->y + cTaghsim * 33;
// //			while (cReminder > (remDateIsYearCabiseh_JALALI(dtOut->y) ? 366 : 365))
// //			{
// //				cReminder -= (remDateIsYearCabiseh_JALALI(dtOut->y) ? 366 : 365);
// //				dtOut->y++;
// //			}
// //
// //			{
// //				unsigned char m[12] = {31, 31, 31, 31, 31, 31, 30, 30, 30, 30, 30, 29};
// //				int i = 0;
// //
// //				if (remDateIsYearCabiseh_JALALI(dtOut->y))
// //					m[11] += 1;
// //
// //				while (cReminder > m[i])
// //				{
// //					cReminder -= m[i];
// //					i++;
// //				}
// //
// //				dtOut->m = i + 1;
// //				dtOut->d = cReminder;
// //			}
// //		}
// //	}
// //}
// //
// //void remDateM2J(const struct remDate* rd, struct remDate* rdOut)
// //{
// //	int days = remDateDaysBetween(_DATE_TYPE_MILADI, rd, &(_dtRef[_DATE_TYPE_MILADI]));
// //	remDateDaysAdd2Date(_DATE_TYPE_JALALI, &(_dtRef[_DATE_TYPE_JALALI]), days, rdOut);
// //}
// //
// //void remDateJ2M(const struct remDate* rd, struct remDate* rdOut)
// //{
// //	int days = remDateDaysBetween(_DATE_TYPE_JALALI, rd, &(_dtRef[_DATE_TYPE_JALALI]));
// //	remDateDaysAdd2Date(_DATE_TYPE_MILADI, &(_dtRef[_DATE_TYPE_MILADI]), days, rdOut);
// //}
// //
// //
// ////void common_ConvertToPersianDate(const DateTime* dt, DateTime* dtPersian) {//dateTime_convertDateFromGregorianToPersian
// //DateTime*const dateTime_convertDateFromGregorianToPersian(DateTime*const outputPersianDateTime, const DateTime*const inputGregorianDateTime) {
// //
// ///*
// //	int mt[][12] = {
// //			{0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334},
// //			{0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335}};
// //	int it[12] = {0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336};
// //	int r, r2, r3, i;
// //	DateTime dtGreg;
// //	memcpy(&dtGreg, dt, sizeof(dtGreg));
// //
// //	if (outputPersianDateTime->year == 2017 && outputPersianDateTime->Month == 12 && outputPersianDateTime->Day == 31)
// //	{
// //		inputGregorianDateTime->year = 1396;
// //		inputGregorianDateTime->Day = 10;
// //		inputGregorianDateTime->Month = 10;
// //
// //		return;
// //	}
// //
// //	inputGregorianDateTime->year = dtGreg.year - 621;
// //	r = pv_rsm(inputGregorianDateTime->year);
// //	r3 = dtGreg.Day + mt[pv_km(dtGreg.year) - pv_km(dtGreg.year - 1)][dtGreg.Month - 1];
// //	if (r3 > r)
// //	{
// //		r2 = r3 - r;
// //	}
// //	else
// //	{
// //		inputGregorianDateTime->year = inputGregorianDateTime->year - 1;
// //		r2 = r3 + 365 + pv_ki(inputGregorianDateTime->year) - pv_ki(inputGregorianDateTime->year - 1) - r;
// //	}
// //
// //	for (i = 1; i <= 12 && !(r2 <= it[i - 1]); i++)
// //	{
// //	}
// //	i--;
// //	inputGregorianDateTime->Day = r2 - it[i - 1];
// //	inputGregorianDateTime->Month = i;
// //*/
// //	remDateM2J((struct remDate*) outputPersianDateTime, (struct remDate*) inputGregorianDateTime);
// //	return outputPersianDateTime;
// //}
// //int common_ConvertToMiladiDate_ki(int shamsi)
// //{
// //	int y, y1, y2, y3, y4;
// //	y = (shamsi - 508);
// //	y1 = y / 128;
// //	y2 = y % 128;
// //	y3 = y2 / 33;
// //	y4 = y2 % 33;
// //	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
// //}
// //
// //int common_ConvertToMiladiDate_km(int milady)
// //{
// //	return ((milady / 400) + (milady / 4) - (milady / 100) + 2);
// //}
// //
// //int common_ConvertToMiladiDate_rsm(int shamsi)
// //{
// //	return common_ConvertToMiladiDate_ki(shamsi - 1) - common_ConvertToMiladiDate_km(shamsi + 620) + 355;
// //}
// //
// //void common_ConvertToMiladiDate(DateTime* dtGreg, DateTime* dtPersian)
// //{
// //	int r, r1, r2, i, mk;
// //
// //	dtGreg->year = dtPersian->year + 621;
// //	r = common_ConvertToMiladiDate_rsm(dtPersian->year);
// //	r1 = dtPersian->day + it[dtPersian->month - 1];
// //	r2 = r + r1;
// //	mk = common_ConvertToMiladiDate_km(dtGreg->year) - common_ConvertToMiladiDate_km(dtGreg->year - 1);
// //
// //	if (r2 > (365 + mk))
// //	{
// //		dtGreg->year = dtGreg->year + 1;
// //		r2 = r2 - 365 + mk;
// //		mk = common_ConvertToMiladiDate_km(dtGreg->year) - common_ConvertToMiladiDate_km(dtGreg->year - 1);
// //	}
// //
// //	for (i = 1; i <= 12 && r2 > mt[mk][i - 1]; i++);
// //	i--;
// //	dtGreg->day = r2 - mt[mk][i - 1];
// //	dtGreg->month = i;
// //}
// //
// //void common_ConvertStringShamsiToMiladi(char date[], DateTime* dtPersian)
// //{
// //	char szInvoiceDate_Year[5] = {0};
// //	char szInvoiceDate_Month[3] = {0};
// //	char szInvoiceDate_Day[3] = {0};
// //	memcpy(szInvoiceDate_Year, &date[0], 4);
// //	memcpy(szInvoiceDate_Month, date + 5, 2);
// //	memcpy(szInvoiceDate_Day, date + 8, 2);
// //	dtPersian->year = (short) atol(szInvoiceDate_Year);
// //	dtPersian->month = (char) atol(szInvoiceDate_Month);
// //	dtPersian->day = (char) atol(szInvoiceDate_Day);
// //}

unsigned int dateTime_generateRandomNumberFromThisTime(const DateTime* dateTime) {
    return (unsigned int)(dateTime->year + dateTime->month + dateTime->day + dateTime->hour + dateTime->minute + dateTime->second);
}

void dateTime_debugCurrentDateTimeInFormatYyyyMmDdHhMmSs(bool debugLevel, char* thisFile, char* thisFunction, long thisLine, char* title, DateTime* __this__) {
    uint8_t yyyyMmDdHhMmSs[14 + 1] = {0};
    if (__this__ != NULL) {
        dateTime_toStringInFormatYyyyMmDdHhMmSs(__this__, yyyyMmDdHhMmSs, ARRAY_LENGTH(yyyyMmDdHhMmSs));
    } else {
        DateTime dateTime = {0};
        dateTime_getCurrentDateTime(&dateTime);
        dateTime_toStringInFormatYyyyMmDdHhMmSs(&dateTime, yyyyMmDdHhMmSs, ARRAY_LENGTH(yyyyMmDdHhMmSs));
    }
    debug_sendToCoolWatcher2(debugLevel, thisFile, thisFunction, thisLine, title, "%s", yyyyMmDdHhMmSs);
}