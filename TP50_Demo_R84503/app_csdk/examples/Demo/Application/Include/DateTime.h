#ifndef _DATETIME_H
#define _DATETIME_H

#include <stdbool.h>
#include <stdint.h>

#include "Debug.h"
#include "LibString.h"
#include "SystemLanguage.h"

typedef enum {
    DATE_TIME_WEEK_DAY_MONDAY = 1,
    DATE_TIME_WEEK_DAY_TUESDAY = 2,
    DATE_TIME_WEEK_DAY_WEDNESDAY = 3,
    DATE_TIME_WEEK_DAY_THURSDAY = 4,
    DATE_TIME_WEEK_DAY_FRIDAY = 5,
    DATE_TIME_WEEK_DAY_SATURDAY = 6,
    DATE_TIME_WEEK_DAY_SUNDAY = 7,
} WeekDay;

typedef struct {
    int16_t year;
    int8_t month;
    int8_t day;
    int8_t hour;
    int8_t minute;
    int8_t second;
    // int8_t weekDay;//add this field for future usage
} DateTime;
//===================================================================================================================================

bool dateTime_isValidYear(int16_t year);
bool dateTime_isValidMonth(int8_t month);
bool dateTime_isValidDay(int8_t day);
bool dateTime_isValidHour(int8_t hour);
bool dateTime_isValidMinute(int8_t minute);
bool dateTime_isValidSecond(int8_t second);
bool dateTime_isValidDateTime(const DateTime* const thisTime);
//====================================================================================================================================
DateTime* const dateTime_reset(DateTime* const thisDateTime);
//====================================================================================================================================
void dateTime_setYear(DateTime* const thisDateTime, int16_t year);
int16_t dateTime_getYear(const DateTime* const thisDateTime);
void dateTime_setMonth(DateTime* thisDateTime, int8_t month);
int8_t dateTime_getMonth(const DateTime* const thisDateTime);
void dateTime_setDay(DateTime* thisDateTime, int8_t day);
int8_t dateTime_getDay(const DateTime* const thisDateTime);
void dateTime_setHour(DateTime* thisDateTime, int8_t hour);
int8_t dateTime_getHour(const DateTime* const thisDateTime);
void dateTime_setMinute(DateTime* thisDateTime, int8_t minute);
int8_t dateTime_getMinute(const DateTime* const thisDateTime);
void dateTime_setSecond(DateTime* thisDateTime, int8_t second);
int8_t dateTime_getSecond(const DateTime* const thisDateTime);
DateTime* const dateTime_dateTime(DateTime* const thisDateTime, int16_t year, int8_t month, int8_t day, int8_t hour, int8_t minute, int8_t second);
int8_t* const dateTime_toString(const DateTime* const thisDateTime, int8_t* const outputString, size_t outputStringTotalLength);
int8_t* const dateTime_toStringInFormatYyyyMmDdHhMmSs(const DateTime* const thisDateTime, int8_t* const outputString, size_t outputStringTotalLength);
uint8_t* dateTime_toStatndardFormat(DateTime* __this__, uint8_t* outputString, size_t outputStringTotalCapacity);
DateTime* const dateTime_getCurrentDateTime(DateTime* const thisDateTime);
DateTime* const dateTime_setCurrentDateTime(const DateTime* const thisDateTime);
DateTime* const dateTime_convertYyyyMmDdHhMmSsFormatStringToDateTime(DateTime* const outputDateTime, const uint8_t* const inputYyyyMmDdHhMmSsAsciiString);
void dateTime_debug(bool debugLevel, char* thisFile, char* thisFunction, long thisLine, char* title, const DateTime* const thisDateTime, bool yyyyMmDdHhMmSsFormatStringStatus);
// void dateTime_demo();
DateTime* const dateTime_copy(DateTime* const thisDateTime, const DateTime* const inputDateTime);

void dateTime_convertDateFromGregorianToPersian(DateTime* outputPersianDateTime, const DateTime* inputGregorianDateTime);
unsigned int dateTime_generateRandomNumberFromThisTime(const DateTime* dateTime);
void dateTime_debugCurrentDateTimeInFormatYyyyMmDdHhMmSs(bool debugLevel, char* thisFile, char* thisFunction, long thisLine, char* title, DateTime* __this__);

#endif