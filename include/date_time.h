#ifndef DATE_TIME_H
#define DATE_TIME_H

#include <stdbool.h>

typedef struct
{
    int year, month, day;
    int hour, minute, second;
} DateTime;

DateTime get_current_datetime();           // get current date & time
void get_formatted_date(DateTime, char *); // e.g. "Jan 5, 2025"
void get_formatted_time(DateTime, char *); // e.g. "09:05:03 PM"
void get_month_name(int, bool, char *);    // get month name
int days_in_month(int, int);               // number of days in a month

#endif
