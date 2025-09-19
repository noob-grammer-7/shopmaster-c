#include <time.h>

#ifndef DATE_TIME_H
#define DATE_TIME_H

typedef struct
{
    int year, month, day;
    int hour, minuter, second;
} DateTime;

DateTime get_current_datetime()
{
    time_t now = time(NULL);

    struct tm *t = localtime(&now);

    DateTime dt = {
        t->tm_year + 1900, // years since 1900
        t->tm_mon + 1,     // month sinze January
        t->tm_mday,
        t->tm_hour,
        t->tm_min,
        t->tm_sec,
    };

    return dt;
}
#endif