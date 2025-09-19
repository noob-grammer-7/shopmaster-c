#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>

// user defined header file
#include "common_functions.h"
#include "admin.h"
#include "employee.h"
#include "customer.h"
#include "inventory.h"
#include "shop.h"

// menus
void admin_main_menu();           // main menu
void inventory_management_menu(); // inventory management menu
void reporting_and_search_menu(); // reporting & search menu
void employee_management_menu();  // employee management menu
void customer_management_menu();  // customer management menu

// main function
int main()
{
    srand(time(NULL));

    while (1)
    {
        if (check_admin_registration()) // check admin registration
        {
            if (log_in_admin()) // login
            {
                if (!check_shop_registration()) // check if register shop if has  been registered
                {
                    if (!register_shop())
                    {
                        exit(0);
                    }
                }

                admin_main_menu(); // main menu
            }
            else
            {
                printf("\nLogin failed!\n");
                getch();
            }
        }
        else
        {
            register_admin() ? printf("\nAdmin registration successful. Press any key to login.") : printf("\nAdmin registration failed!");
            getch();
        }
    }

    return 1;
}

// main menu
void admin_main_menu()
{
    int i;
    char choice, buffer[50];
    char options[7][21] = {
        "Inventory Management",
        "Reporting & Search",
        "Employee Management",
        "Customer Management",
        "My Profile",
        "My Shop",
        "Exit",
    };

    while (1)
    {
        common_header();

        printf("MAIN MENU\n\n");

        for (i = 0; i < 7; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        // get user input
        printf("\nYour choice [1-6] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            inventory_management_menu();
            break;
        case '2':
            reporting_and_search_menu();
            break;
        case '3':
            employee_management_menu();
            break;
        case '4':
            customer_management_menu();
            break;
        case '5':
            admin_profile_menu();
            break;
        case '6':
            shop_menu();
            break;
        case '7':
            exit(0);
        default:
            printf("\nInvalid choice! Press any key to try again");
            getch();
        }
    }
}

// inventory management menu
void inventory_management_menu()
{
    int i;
    char choice, buffer[50];
    char options[8][24] = {
        "Add Product",
        "View Available Products",
        "View All Products",
        "Search Product",
        "Restock Product",
        "Update Product",
        "Remove Product",
        "Go back",
    };

    while (1)
    {
        common_header();
        printf("INVENTORY MANAGEMENT MENU\n\n");

        for (i = 0; i < 8; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("\nYour choice [1-5] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            add_product();
            break;
        case '2':
            view_products(false);
            break;
        case '3':
            view_products(true);
            break;
        case '4':
            search_product();
            break;
        case '5':
            restock_product();
            break;
        case '6':
            update_product();
            break;
        case '7':
            remove_product();
            break;
        case '8':
            return;
        default:
            printf("\nInvalid choice. Press any key to try again.");
            getch();
        }
    }
}

// reporting & search menu
void reporting_and_search_menu()
{
    int i;
    char choice, buffer[50];
    char options[5][26] = {
        "Search Invoice",
        "Show Today's Sales Report",
        "Search Report",
        "Generate Summaries",
        "Go Back",
    };

    while (1)
    {

        common_header();

        printf("REPORTING & SEARCH MENU\n\n");

        for (i = 0; i < 5; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("\nYour choice [1-5] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            // search invoice
            break;
        case '2':
            // show today's sales report
            show_all_sales();
            break;
        case '3':
            // search sales report
            break;
        case '4':
            // generate summaries
            break;
        case '5':
            return;
        default:
            printf("\nInvalid choice. Press any key to try again.");
            getch();
        }
    }
}

// employee management menu
void employee_management_menu()
{
    int i;
    char choice, buffer[50];
    char options[7][25] = {
        "Add Employee",
        "View Employees",
        "Search Employee",
        "Update Employee Details",
        "Update Employee Password",
        "Remove Employee",
        "Go Back",
    };

    while (1)
    {
        common_header();

        printf("EMPLOYEE MANAGEMENT MENU\n\n");
        for (i = 0; i < 7; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("\nYour choice [1-6] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            add_employee();
            break;
        case '2':
            view_employees();
            break;
        case '3':
            search_employee();
            break;
        case '4':
            update_employee_details();
            break;
        case '5':
            update_employee_password();
            break;
        case '6':
            remove_employee();
            break;
        case '7':
            return;
        default:
            printf("\nInvalid choice. Press any key to try again.");
            getch();
        }
    }
}

// customer management menu
void customer_management_menu()
{
    int i;
    int id; // temporary
    char choice;
    char options[5][16] = {
        "View Customers",
        "Search Customer",
        "Delete Customer",
        "Go back",
        "Add Customer", // temporary
    };

    while (1)
    {
        common_header();

        printf("CUSTOMER MANAGEMENT MENU\n\n");

        for (i = 0; i < 5; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("Your choice [1-5] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            view_customers();
            break;
        case '2':
            search_customer_menu();
            break;
        case '3':
            delete_customer_menu();
            break;
        case '4':
            return;
        // temporary
        case '5':
            common_header();

            printf("Enter sales id : ");
            fgets(buffer, sizeof(buffer), stdin);
            if (!sscanf(buffer, "%d", &id))
            {
                printf("Invalid input!");
            }
            else
            {
                add_customer(id);
            }
            break;

        default:
            printf("\nInvalid choice. Press any key to try again.");
            getch();
        }
    }

    getch();
}