#include "Timer.h"

inline Timer* timer_reset(Timer* const thisTimer) {
    return thisTimer
           ? memset(thisTimer, 0, sizeof(Timer)),
           thisTimer
           : NULL;
}
inline void timer_setStartTime(Timer* const thisTimer, int64_t startTime) {
    (thisTimer && startTime >= 0)
        ?
        (
              thisTimer->startTime = startTime
        )
        :
        (
            NULL
        );
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TIMER_VALUE, "thisTimer->startTime: %lld", thisTimer->startTime);
}
inline int64_t timer_getStartTime(const Timer* const thisTimer) {
    return thisTimer ? thisTimer->startTime : -1;
}
inline void timer_setTimeout(Timer* const thisTimer, int64_t timeout) {
    ((thisTimer) && (timeout >= 0))
    ?
    (
        thisTimer->timeout = timeout)
    :
    (
        NULL
    );
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TIMER_VALUE, "thisTimer->timeout: %lld", thisTimer->timeout);
}
inline int64_t timer_getTimeout(const Timer* const thisTimer) {
    return thisTimer ? thisTimer->timeout : -1;
}
inline Timer* const timer_timer(Timer* const thisTimer, int64_t startTime, int64_t timeout) {
    return (thisTimer && (startTime >= 0) && (timeout >= 0))
               ? (
                     timer_reset(thisTimer),
                     timer_setStartTime(thisTimer, startTime),
                     timer_setTimeout(thisTimer, timeout),
                     thisTimer)
               : NULL;
}
Timer* const timer_start(Timer* const thisTimer) {
    return thisTimer
           ? timer_setStartTime(thisTimer, Lib_SysGetTimer()),
           thisTimer
           : NULL;
}
inline bool timer_isTimeout(Timer* const thisTimer) {
    return ((((int64_t)Lib_SysGetTimer()) - ((int64_t)timer_getStartTime(thisTimer))) >= ((int64_t)timer_getTimeout(thisTimer)));
    //return ((unsigned long)(Lib_SysGetTimer() - (unsigned long)(thisTimer->startTime)) >= (unsigned long)(thisTimer->timeout));
    //====================================================================================================================================
    // bool timeoutStatus =  IS_TIME_OUT(thisTimer->startTime, thisTimer->timeout);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TIMER_VALUE, "timeoutStatus: %s",string_boolalpha(timeoutStatus));
    // return timeoutStatus;
}
inline void timer_createDelay(int64_t howlongOnMilliSeconds) {
    Lib_DelayMs((unsigned long)howlongOnMilliSeconds);
}
inline unsigned long timer_getMiliseconds() {
    return Lib_SysGetTimer();
}
void timer_initialize() {
    timer_timer(&userInterfaceTimer, 0, 300000);
}