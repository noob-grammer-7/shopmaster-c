#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#ifndef COMMON_FUNCTIONS_H
#define COMMON_FUNCTIONS_H

// variables
const char app_name[30] = "Shop Master - Shop Management";

// functions declaration
void common_clear_screen();
void common_new_line(int);
void common_header();

// function definitons
// clear screen
void common_clear_screen()
{
    system("cls");
}

// new line
void common_new_line(int count)
{
    for (int i = 0; i < count; i++)
    {
        printf("\n");
    }
}

// header
void common_header()
{
    common_clear_screen();
    printf("------------------------------------------\n");
    printf("%7s %s\n", " ", app_name);
    printf("------------------------------------------\n\n");
}

// show option
void common_show_option(int num, char title[20])
{
    printf("%-38s [%d]\n\n", title, num);
}

// capitalize first character
void capitalize_first_character(char *str)
{
    if (str[0] != '\0')
    {
        str[0] = toupper(str[0]);
    }
}

// get word case
void get_word_case(char *str)
{
    size_t i, length = strlen(str);

    for (i = 0; i < length; i++)
    {
        if (i == 0 && isalpha(str[i]))
        {
            str[i] = toupper(str[i]);
        }
        else
        {
            if (isspace(str[i - 1]) && isalpha(str[i]))
            {

                str[i] = toupper(str[i]);
            }
        }
    }
}

#endif