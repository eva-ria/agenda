#include "agenda.h"
#include <stdio.h>
#include <time.h>

static int
is_leap_year(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static int
days_in_month(int year, int month)
{
    static const int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (month == 2 && is_leap_year(year))
        return 29;
    return days[month - 1];
}

int
parse_date(const char *str, int *year, int *month, int *day)
{
    char extra;

    if (sscanf(str, "%4d-%2d-%2d%c", year, month, day, &extra) != 3)
        return -1;
    if (*year < 1900 || *month < 1 || *month > 12)
        return -1;
    if (*day < 1 || *day > days_in_month(*year, *month))
        return -1;
    return 0;
}

int
days_until(int year, int month, int day)
{
    time_t now = time(NULL);
    struct tm today = *localtime(&now);
    struct tm target = { 0 };
    double seconds;

    today.tm_hour = 12;
    today.tm_min = 0;
    today.tm_sec = 0;
    today.tm_isdst = -1;

    target.tm_year = year - 1900;
    target.tm_mon = month - 1;
    target.tm_mday = day;
    target.tm_hour = 12;
    target.tm_isdst = -1;

    seconds = difftime(mktime(&target), mktime(&today));

    return (int)(seconds / 86400.0 + (seconds >= 0 ? 0.5 : -0.5));
}