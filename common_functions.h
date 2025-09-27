#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#ifndef COMMON_FUNCTIONS_H
#define COMMON_FUNCTIONS_H

// variables
const char app_name[30] = "Shop Master - Shop Management";

enum MessageType
{
    info = 1,
    success = 2,
    failure = 4,
    warning = 6,
    standard = 7,
};

// functions declaration
void common_clear_screen();                                  // clear screen
void common_new_line(int);                                   // new line
void common_header();                                        // monnon header
void show_message(enum MessageType, char *, bool, int, int); // show coloured message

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

// show message
void show_message(enum MessageType type, char *str, bool show_instruction, int preceding, int succeeding)
{
    // set color
#ifdef _WIN32
    // windows console colors (0-15)
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, type);
#else
    // ANSI colours for Linux/macOS
    switch (type)
    {
    case 0: // default
        printf("\033[0m");
        break;
    case 1: // failure :: red
        printf("\033[31m");
        break;
    case 2: // success :: green
        printf("\033[32m");
        break;
    case 4: // info :: blue
        printf("\033[34m");
        break;
    default: // default || reset
        printf("\033[0m");
        break;
    }
#endif

    common_new_line(preceding); // preceeding new line

    printf("%s", str); // show string

    common_new_line(succeeding); // succeeding new line

// reset color
#ifdef _WIN32
    // windows console colors (0-15)
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, standard);
#else
    printf("\033[37m");
#endif

    if (show_instruction)
    {
        printf("Press enter key to continue...");
    }
}

#endif