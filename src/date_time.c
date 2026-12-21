#include <time.h>
#include <stdio.h>
#include <string.h>

#include "date_time.h"

// get current date & time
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

// get formatted date, e.g. "Jan 5, 2025"
void get_formatted_date(DateTime date_time, char *str)
{
    char month[10];

    get_month_name(date_time.month, true, month);

    sprintf(str, "%s %d, %d", month, date_time.day, date_time.year);
}

// get formatted time, e.g. "09:05:03 PM"
void get_formatted_time(DateTime data, char *str)
{
    int hour = data.hour % 12;

    sprintf(str, "%02d:%02d:%02d %s", hour == 0 ? 12 : hour, data.minute, data.second, data.hour < 12 ? "AM" : "PM");
}

// get month name
void get_month_name(int number, bool short_format, char *name)
{
    switch (number)
    {
    case 1:
        strcpy(name, short_format ? "Jan" : "January");
        break;
    case 2:
        strcpy(name, short_format ? "Feb" : "February");
        break;
    case 3:
        strcpy(name, short_format ? "Mar" : "March");
        break;
    case 4:
        strcpy(name, short_format ? "Apr" : "April");
        break;
    case 5:
        strcpy(name, short_format ? "May" : "May");
        break;
    case 6:
        strcpy(name, short_format ? "Jun" : "June");
        break;
    case 7:
        strcpy(name, short_format ? "Jul" : "July");
        break;
    case 8:
        strcpy(name, short_format ? "Aug" : "August");
        break;
    case 9:
        strcpy(name, short_format ? "Sep" : "September");
        break;
    case 10:
        strcpy(name, short_format ? "Oct" : "October");
        break;
    case 11:
        strcpy(name, short_format ? "Nov" : "November");
        break;
    case 12:
        strcpy(name, short_format ? "Dec" : "December");
        break;
    default:
        strcpy(name, "-");
    }
}

// number of days in a month (year, month 1-12), leap years included
int days_in_month(int year, int month)
{
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;

    if (month < 1 || month > 12)
    {
        return 0;
    }

    return (month == 2 && leap) ? 29 : days[month - 1];
}

