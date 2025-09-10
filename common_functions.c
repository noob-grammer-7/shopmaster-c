#include <stdio.h>
#include <stdlib.h>

// clear screen
void c_clear_screen()
{
    system("cls");
}

// new line
void c_new_line(int count)
{
    for (int i = 0; i < count; i++)
    {
        printf("\n");
    }
}

// header
void c_header()
{
    c_clear_screen();
    printf("------------------------------------------\n");
    printf("       ShopMaster - Shop Management\n");
    printf("------------------------------------------\n\n");
}

// shoe option
void c_show_option(int num, char title[20])
{
    printf("%-38s [%d]\n", title, num);
}