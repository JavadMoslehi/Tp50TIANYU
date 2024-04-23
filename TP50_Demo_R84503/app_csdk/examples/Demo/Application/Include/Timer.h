#ifndef _TIMER_H
#define _TIMER_H
//=================================================================================================================================
#include <math.h>

#include "LibString.h"
#include "LibSysapi.h"
#include "Debug.h"
//=================================================================================================================================
#define TIMER_CLOCKS    *1000
#define TIMER_SECONDS   * 1 TIMER_CLOCKS
#define TIMER_MINUTES   *60 TIMER_SECONDS
#define TIMER_HOURS     *60 TIMER_MINUTES
//=================================================================================================================================
#define TIMER_CONVERT_SECOND_TO_MILISECOND(second) (((time_t)second) * 1000)
#define TIMER_CONVERT_MINUTE_TO_SECOND(minute) (((time_t)minute) * 60)
#define TIMER_CONVERT_HOUR_TO_MINUTE(hour) (((time_t)hour) * 60)
#define TIMER_CONVERT_DAY_TO_HOUR(day) (((time_t)day) * 24)
#define TIMER_CONVERT_WEEK_TO_DAY(week) (((time_t)week) * 7)
// //month can be 28, 29, 30 or 31 days
// //1 year can be 365 or 366 days
#define TIMER_CONVERT_YEAR_TO_MONTH(year) (((time_t)year) * 12)
#define TIMER_CONVERT_DECADE_TO_YEAR(decade) (((time_t)decade) * 10)
#define TIMER_CONVERT_CENTURY_TO_YEAR(century) (((time_t)century) * 100)
#define TIMER_CONVERT_MILLENNIUM_TO_YEAR(millennium) (((time_t)millennium) * 1000)
#define TIMER_CONVERT_NANOSECOND_TO_SECOND(nanoSecond) (((double_t)nanoSecond) / 1000000000)
#define TIMER_CONVERT_MILLISECOND_TO_SECOND(milliSecond) (((double_t)milliSecond) / 100)
#define TIMER_CONVERT_HOUR_TO_SECOND(hour) (((time_t)hour) * 3600)
#define TIMER_CONVERT_DAY_TO_SECOND(day) (((time_t)day) * 86400)
#define TIMER_CONVERT_WEEK_TO_SECOND(week) (((time_t)week) * 604800)
#define TIMER_CONVERT_MONTH_TO_SECOND(month) (((time_t)month) * 2628000)
#define TIMER_CONVERT_YEAR_TO_SECOND(year) (((time_t)year) * 31536000)
#define TIMER_CONVERT_DECADE_TO_SECOND(decade) (((time_t)decade) * 315360000)
#define TIMER_CONVERT_CENTURY_TO_SECOND(century) (((time_t)century) * 3153600000)
#define TIMER_CONVERT_MILLENNIUM_TO_SECOND(millennium) (((time_t)millennium) * 31536000000)

 //=================================================================================================================================
 #define TIMER_TIMEOUT_DEFAULT  (1 TIMER_MINUTES)
 //=================================================================================================================================
typedef struct {
    int64_t startTime;
    int64_t timeout;
} Timer;
//=================================================================================================================================
Timer userInterfaceTimer;
//=================================================================================================================================
// inline Timer* timer_reset(Timer* const thisTimer);
// inline void timer_setStartTime(Timer* const thisTimer, int64_t startTime);
// inline int64_t timer_getStartTime(const Timer* const thisTimer);
// inline void timer_setTimeout(Timer* const thisTimer, int64_t timeout);
// inline int64_t timer_getTimeout(const Timer* const thisTimer);
// inline Timer* const timer_timer(Timer* const thisTimer, int64_t startTime, int64_t timeout);
// inline Timer* const timer_start(Timer* const thisTimer);
// inline bool timer_isTimeout(Timer* const thisTimer);
// inline void timer_createDelay(int64_t howlongOnMilliSeconds);

Timer* timer_reset(Timer* const thisTimer);
void timer_setStartTime(Timer* const thisTimer, int64_t startTime);
int64_t timer_getStartTime(const Timer* const thisTimer);
void timer_setTimeout(Timer* const thisTimer, int64_t timeout);
int64_t timer_getTimeout(const Timer* const thisTimer);
Timer* const timer_timer(Timer* const thisTimer, int64_t startTime, int64_t timeout);
Timer* const timer_start(Timer* const thisTimer);
bool timer_isTimeout(Timer* const thisTimer);
void timer_createDelay(int64_t howlongOnMilliSeconds);
void timer_initialize();
//=================================================================================================================================

#endif