#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

// user defined header files
#include "common_functions.h"
#include "employee.h"
#include "inventory.h"

// variables
static char buffer[50];
static int final_employee_id = 0;

// functions
void main_menu(); // main menu

int main()
{
    final_employee_id = log_in_employee();

    if (final_employee_id != 0)
    {
        main_menu();
    }

    return 0;
}

// main menu
void main_menu()
{
    int i;
    char choice;
    char options[6][19] = {
        "Sell Product",
        "Search Product",
        "View Products",
        "View Today's Sales",
        "My Account Details",
        "Exit",
    };

    while (1)
    {
        common_header();

        for (i = 0; i < 6; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("\nYour choice [1-5] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            sell_product();
            break;
        case '2':
            search_product();
            break;
        case '3':
            view_products(false);
            break;
        case '4':
            view_todays_sales_report();
            break;
        case '5':
            employee_profile(final_employee_id);
            break;
        case '6':
            return;
        default:
            printf("\nInvalid choice! Press any key to try again.");
            getch();
        }
    }
}