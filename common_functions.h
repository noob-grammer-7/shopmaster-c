#include <stdio.h>
#include <stdlib.h>

#ifndef COMMON_FUNCTIONS_H
#define COMMON_FUNCTIONS_H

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
    printf("       ShopMaster - Shop Management\n");
    printf("------------------------------------------\n\n");
}

// shoe option
void common_show_option(int num, char title[20])
{
    printf("%-38s [%d]\n\n", title, num);
}

#endif