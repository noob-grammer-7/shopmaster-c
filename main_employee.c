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
char buffer[50];
int final_employee_id = 0;

// functions
void main_menu(); // main menu

int main()
{
    final_employee_id = log_in_employee(); // login and set employee id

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
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            sell_product(final_employee_id); // sell product
            break;
        case '2':
            search_product(); // search product
            break;
        case '3':
            view_products(false); // view all products
            break;
        case '4':
            view_todays_sales_report(); // view today's sales report
            break;
        case '5':
            employee_profile(final_employee_id); // show employee profile
            break;
        case '6':
            return;
        default:
            printf("\nInvalid choice! Press enter key to try again.");
            getchar();
        }
    }
}