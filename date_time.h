#include <time.h>
#include <string.h>

#ifndef DATE_TIME_H
#define DATE_TIME_H

// variables
typedef struct
{
    int year, month, day;
    int hour, minute, second;
} DateTime;

// function declaration
DateTime get_current_datetime();           // get current date & time
void get_formatted_date(DateTime, char *); // get formatted date
void get_formatted_time(DateTime, char *); // get formatted time
void get_month_short_name(int, char *);    // get month name
void get_month_full_name(int, char *);     // get month full name

// function definitions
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

// get formatted date
void get_formatted_date(DateTime date_time, char *str)
{
    switch (date_time.month)
    {
    case 1:
        strcpy(str, "Jan");
        break;
    case 2:
        strcpy(str, "Feb");
        break;
    case 3:
        strcpy(str, "Mar");
        break;
    case 4:
        strcpy(str, "Apr");
        break;
    case 5:
        strcpy(str, "May");
        break;
    case 6:
        strcpy(str, "Jun");
        break;
    case 7:
        strcpy(str, "Jul");
        break;
    case 8:
        strcpy(str, "Aug");
        break;
    case 9:
        strcpy(str, "Sep");
        break;
    case 10:
        strcpy(str, "Oct");
        break;
    case 11:
        strcpy(str, "Nov");
        break;
    case 12:
        strcpy(str, "Dec");
        break;
    default:
        strcpy(str, "-");
    }

    sprintf(str, "%s %d, %d", str, date_time.day, date_time.year);
}

// get formatted time
void get_formatted_time(DateTime data, char *str)
{
    sprintf(str, "%d:%d:%d %s", data.hour <= 12 ? data.hour : data.hour - 12, data.minute, data.second, data.hour <= 12 ? "AM" : "PM");
}

// get month name
void get_month_short_name(int number, char *name)
{
    switch (number)
    {
    case 1:
        strcpy(name, "Jan");
        break;
    case 2:
        strcpy(name, "Feb");
        break;
    case 3:
        strcpy(name, "Mar");
        break;
    case 4:
        strcpy(name, "Apr");
        break;
    case 5:
        strcpy(name, "May");
        break;
    case 6:
        strcpy(name, "Jun");
        break;
    case 7:
        strcpy(name, "Jul");
        break;
    case 8:
        strcpy(name, "Aug");
        break;
    case 9:
        strcpy(name, "Sep");
        break;
    case 10:
        strcpy(name, "Oct");
        break;
    case 11:
        strcpy(name, "Nov");
        break;
    case 12:
        strcpy(name, "Dec");
        break;
    default:
        strcpy(name, "-");
    }
}

// get month full name
void get_month_full_name(int number, char *name)
{
    switch (number)
    {
    case 1:
        strcpy(name, "January");
        break;
    case 2:
        strcpy(name, "February");
        break;
    case 3:
        strcpy(name, "March");
        break;
    case 4:
        strcpy(name, "April");
        break;
    case 5:
        strcpy(name, "May");
        break;
    case 6:
        strcpy(name, "June");
        break;
    case 7:
        strcpy(name, "July");
        break;
    case 8:
        strcpy(name, "August");
        break;
    case 9:
        strcpy(name, "September");
        break;
    case 10:
        strcpy(name, "October");
        break;
    case 11:
        strcpy(name, "November");
        break;
    case 12:
        strcpy(name, "December");
        break;
    default:
        strcpy(name, "Unkbown");
    }
}

#endif