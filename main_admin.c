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

// variables
char buffer[50];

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
                        exit(1);
                    }
                }

                admin_main_menu(); // main menu
            }
            else
            {
                show_message(failure, "Login failed!", true, 1, 2);
                getchar();
                break;
            }
        }
        else
        {
            if (register_admin())
            {
                show_message(success, "Admin registration successful.", true, 1, 2);
            }
            else
            {
                show_message(failure, "Admin registration failed!", true, 1, 2);
            }

            getchar();
        }
    }

    return 0;
}

// main menu
void admin_main_menu()
{
    int i;
    char choice;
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
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            inventory_management_menu(); // inventory management menu
            break;
        case '2':
            reporting_and_search_menu(); // reporting & search menu
            break;
        case '3':
            employee_management_menu(); // employee management menu
            break;
        case '4':
            customer_management_menu(); // customer management menu
            break;
        case '5':
            admin_profile_menu(); // admin profile menu
            break;
        case '6':
            shop_menu(); // shop menu
            break;
        case '7':
            exit(0);
        default:
            show_message(warning, "Invalid choice!", true, 1, 2);
            getchar();
        }
    }
}

// inventory management menu
void inventory_management_menu()
{
    int i;
    char choice;
    char options[9][24] = {
        "Add Product",
        "View Available Products",
        "View All Products",
        "Out of Stock Products",
        "Search Product",
        "Restock Product",
        "Update Product Details",
        "Remove Product",
        "Go back",
    };

    while (1)
    {
        common_header();
        printf("INVENTORY MANAGEMENT MENU\n\n");

        for (i = 0; i < 9; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("\nYour choice [1-8] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            add_product(); // add product
            break;
        case '2':
            view_products(false); // view available products
            break;
        case '3':
            view_products(true); // view all products
            break;
        case '4':
            view_out_of_stock_products(); // out of stock products
            break;
        case '5':
            search_product_menu(); // search product menu
            break;
        case '6':
            restock_product(); // restock product
            break;
        case '7':
            update_product(); // update product details
            break;
        case '8':
            remove_product(); // remove product
            break;
        case '9':
            return;
        default:
            show_message(warning, "Invalid choice!", true, 1, 2);
            getchar();
        }
    }
}

// reporting & search menu
void reporting_and_search_menu()
{
    int i;
    char choice;
    char options[6][26] = {
        "Show all sales",
        "Show Today's Sales Report",
        "Search Sales Report",
        "Show Sold Products",
        "Search Invoice",
        "Go Back",
    };

    while (1)
    {
        common_header();

        printf("REPORTING & SEARCH MENU\n\n");

        for (i = 0; i < 6; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("\nYour choice [1-6] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            show_all_sales(); // show all sales
            break;
        case '2':
            view_todays_sales_report(); // show today's sales report
            break;
        case '3':
            search_sales_report_menu(); // search sales report menu
            break;
        case '4':
            show_sold_products(); // show sold products
            break;
        case '5':
            search_invoice(); // search invoice
            break;
        case '6':
            return;
        default:
            printf("\nInvalid choice. Press enter key to try again.");
            getchar();
        }
    }
}

// employee management menu
void employee_management_menu()
{
    int i;
    char choice;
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

        printf("\nYour choice [1-7] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            add_employee(); // add new employee
            break;
        case '2':
            view_employees(); // view all employee
            break;
        case '3':
            search_employee(); // search employee
            break;
        case '4':
            update_employee_details(); // update employee details
            break;
        case '5':
            update_employee_password(); // update employee password
            break;
        case '6':
            remove_employee(); // ewmove employee
            break;
        case '7':
            return;
        default:
            printf("\nInvalid choice! Press enter key to try again.");
            getchar();
        }
    }
}

// customer management menu
void customer_management_menu()
{
    int i;
    char choice;
    char options[4][16] = {
        "View Customers",
        "Search Customer",
        // "Delete Customer",
        "Go back",
    };

    while (1)
    {
        common_header();

        printf("CUSTOMER MANAGEMENT MENU\n\n");

        for (i = 0; i < 3; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("Your choice [1-3] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            view_customers(); // view all customers
            break;
        case '2':
            search_customer_menu(); // search customer menu
            break;
        // case '3':
        // delete_customer_menu(); // delete customer menu
        // break;
        case '3':
            return;
        default:
            printf("\nInvalid choice. Press enter key to try again.");
            getchar();
        }
    }

    getchar();
}