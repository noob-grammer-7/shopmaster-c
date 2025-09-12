#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "structures.c"
#include "common_functions.c"

// global variables
char buffer[50];

// functions
void main_menu();                // main menu
bool login();                    // login
bool fetch_employee_details();   // fetch employee details
void search_product();           // search product :: ny id and name
void sell_product();             // sell product
void view_todays_sales_report(); // view today's sales report
void employee_profile();         // employee profile

int main()
{
    bool login_status = login();

    if (login_status)
    {
        main_menu();
    }

    return 0;
}

// main menu
void main_menu()
{
    int i, option_count = 5;
    char choice;

    char options[7][27] = {
        "Search Product",
        "Sell Product",
        "View Today's Sales Summary",
        "My Account Details",
        "Exit",
    };

    while (1)
    {
        c_header();

        for (i = 0; i < option_count; i++)
        {
            c_show_option(i + 1, options[i]);
        }

        printf("\nWhat do you want to do [1-%d]? ", option_count);
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            search_product();
            break;
        case '2':
            sell_product();
            break;
        case '3':
            view_todays_sales_report();
            break;
        case '4':
            employee_profile();
            break;
        case '5':
            exit(0);
        default:
            printf("Invalid choice! Press any key to try again...");
        }
    }
}

// login
bool login()
{
    FILE *fp;
    Employee employee, existing_employee;

    int try_count = 0;
    bool status = false;

    fp = fopen("employees.txt", "rb");

    if (!fp)
    {
        printf("\nSystem not set up!");
        return false;
    }

    while (try_count < 3)
    {
        try_count++;
        c_header();

        printf("Username : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%s", employee.username);

        printf("\nPassword : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%s", employee.password);

        while (fread(&existing_employee, sizeof(employee), 1, fp) == 1)
        {
            if (strcmp(employee.username, existing_employee.username) == 0 && strcmp(employee.password, existing_employee.password) == 0)
            {
                status = true;
                break;
            }
        }

        if (status)
        {
            break;
        }
        else
        {
            if (try_count < 3)
            {
                printf("\nInvalid credentials. Press any key to try again...");
                getch();
                rewind(fp);
            }
            else
            {
                printf("\nExiting the program...\n");
            }
        }
    }

    fclose(fp);

    return status;
}

// fetch employee details
bool fetch_employee_details()
{
    return true;
}

// search product
void search_product()
{
    c_header();
    printf("SEARCH PRODUCT\n\n");
    getch();
}

// sell product
void sell_product()
{
    c_header();
    printf("SELL PRODUCT\n\n");
    getch();
}

// view today's sales report
void view_todays_sales_report()
{
    c_header();
    printf("TODAY'S SALES REPORT");
    getch();
}

// employee profile
void employee_profile()
{
    c_header();
    printf("MY PROFILE");
    getch();
}