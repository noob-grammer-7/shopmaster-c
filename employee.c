#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "common_functions.c"

// global variables
static int employee_id = 0;
static char buffer[50];

// functions
void main_menu();                // main menu
bool login();                    // login
bool fetch_employee_details();   // fetch employee details
void sell_product();             // sell product
void view_todays_sales_report(); // view today's sales report
void employee_profile();         // employee profile

int main()
{
    if (login())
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

    char options[6][27] = {
        "Sell Product",
        "Search Product",
        "View All Products",
        "View Today's Sales Summary",
        "My Account Details",
        "Exit",
    };

    while (1)
    {
        c_header();

        for (i = 0; i < 6; i++)
        {
            c_show_option(i + 1, options[i]);
        }

        printf("\nWhat do you want to do [1-5]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            sell_product();
            break;
        case '2':
            c_search_product();
            break;
        case '3':
            c_view_products();
            break;
        case '4':
            view_todays_sales_report();
            break;
        case '5':
            employee_profile();
            break;
        case '6':
            return;
        default:
            printf("\nInvalid choice! Press any key to try again.");
        }
    }
}

// login
bool login()
{
    FILE *fp;
    Employee employee, existing_employee;

    int try_count = 0;
    bool employee_existence = false;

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

        printf("EMPLOYEE LOGIN\n\n");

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
                employee_id = existing_employee.id;
                employee_existence = true;
                break;
            }
        }

        if (employee_existence)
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

    return employee_existence;
}

// sell product
void sell_product()
{
    FILE *fp_read, *fp_write;
    float total = 0;
    bool product_exists, valid_quantity;
    char choice;
    int i, j, id, quantity, existing_product_count, selling_product_count = 0;
    Product *existing_products, *selling_products;

    // existing_products = malloc(sizeof(Product));

    c_header();
    printf("SELL PRODUCT\n\n");

    existing_product_count = c_fetch_products(&existing_products);
    selling_products = malloc((selling_product_count + 1) * sizeof(Product));

    if (existing_product_count == 0)
    {
        printf("No product has been added yet. Press any key to go back.");
        getch();
        return;
    }

    // loop starts here
    while (1)
    {
        c_header();
        printf("ID       Name                     Qty.\n");
        for (i = 0; i < existing_product_count; i++)
        {
            printf("%-8d %-24s %-9d\n", existing_products[i].id, existing_products[i].name, existing_products[i].quantity);
        }

        printf("\nEnter product ID  : ");
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d", &id) != 1)
        {
            printf("\nInvalid ID. Press any key to continue.");
        }
        else
        {
            // validate that the product exists
            product_exists = false;
            for (i = 0; i < existing_product_count; i++)
            {
                if (existing_products[i].id == id)
                {
                    product_exists = true;
                    break;
                }
            }

            if (!product_exists)
            {
                printf("\nProduct not found!");
                getch();
            }
            else
            {
                printf("\nEnter quantity    : ");
                fgets(buffer, sizeof(buffer), stdin);
                if (sscanf(buffer, "%d", &quantity) != 1)
                {
                    printf("\nInvalid quanaity!");
                }
                else
                {
                    // check quantity
                    for (i = 0; i < existing_product_count; i++)
                    {
                        if (existing_products[i].id == id)
                        {
                            valid_quantity = (quantity <= existing_products[i].quantity) ? true : false;
                            if (!valid_quantity)
                            {
                                printf("\nSorry, only %d %s left.", existing_products[i].quantity, existing_products[i].name);
                            }
                            break;
                        }
                    }

                    if (valid_quantity)
                    {
                        // add new product to basket
                        for (i = 0; i < existing_product_count; i++)
                        {
                            if (existing_products[i].id == id)
                            {
                                selling_products[i] = existing_products[i];
                                (selling_products + i)->quantity = quantity;
                                break;
                            }
                        }

                        selling_product_count++;

                        // confirm the sale with the user
                        printf("\nDo you want to sell another product [y/n]? ");
                        fgets(buffer, sizeof(buffer), stdin);
                        sscanf(buffer, "%c", &choice);

                        if (choice != 'y' && choice != 'Y')
                        {
                            break;
                        }
                        else
                        {
                            Product *tmp = realloc(selling_products, (selling_product_count + 1) * sizeof(Product));

                            if (!tmp)
                            {
                                printf("An error occurred!");
                                getch();
                                return;
                            }

                            selling_products = tmp;
                        }
                    }
                }
            }
        }
    }

    // show products
    if (selling_product_count > 0)
    {
        c_header();

        printf("PRODUCT LISTS\n\n");

        printf("S.N.   Name                     Price      Qty.\n");
        for (i = 0; i < selling_product_count; i++)
        {
            total += selling_products[i].price * selling_products[i].quantity;
            printf("%-6d %-24s %-10.2f %d\n", i + 1, selling_products[i].name, selling_products[i].price, selling_products[i].quantity);
        }

        printf("\nTotal : %.2f", total);

        printf("\n\nDo you want to proceed to checkout [y/n]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            printf("\nCancelled!");
        }
        else
        {
            // update sales log
            fp_write = fopen("sales.txt", "ab");

            if (fwrite(selling_products, sizeof(Product), selling_product_count, fp_write) != 1)
            {
                fclose(fp_write);
                printf("An error occurred!");
            }
            else
            {
                fclose(fp_write);
                // update inventory
                fp_read = fopen("products.txt", "rb");
                fp_write = fopen("new_products.txt", "wb");

                bool selling_product;
                for (i = 0; i < existing_product_count; i++)
                {
                    selling_product = false;

                    // check if the product is to be sold
                    for (j = 0; j < selling_product_count; j++)
                    {
                        if (existing_products[i].id == selling_products[j].id)
                        {
                            selling_product = true;
                            selling_products[j].quantity = existing_products[i].quantity - selling_products[j].quantity;
                            fwrite(&selling_products[j], sizeof(Product), 1, fp_write);
                            break;
                        }
                    }

                    if (!selling_product)
                    {
                        fwrite(&existing_products[i], sizeof(Product), 1, fp_write);
                    }
                }

                fclose(fp_read);
                fclose(fp_write);

                // remove old file
                if (remove("products.txt") == 0)
                {
                    // rename old file
                    if (rename("new_products.txt", "products.txt") == 0)
                    {
                        printf("\nSales successful");
                    }
                    else
                    {
                        printf("\nSales failed!");
                    }
                }
                else
                {
                    remove("new_products.txt");
                    printf("\nAn error occurred!");
                }

                // generate bill
            }
        }
    }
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
    Employee employee;
    bool employee_exists;
    c_header();

    printf("MY PROFILE");

    employee_exists = c_fetch_employee(employee_id, &employee);

    if (!employee_exists)
    {
        printf("Couldn't find your details. Press any key to go back.");
    }
    else
    {
        printf("YOUR DETAILS\n\n");
        printf("ID             : %d\n\n", employee.id);
        printf("Name           : %s %s\n\n", employee.first, employee.last);
        printf("Contact Number : %s\n\n", employee.contact_number);
        printf("Username       : %s\n\n", employee.username);
        printf("Password       : %s\n\n", employee.password);

        printf("Enter any key to go back.");
    }

    getch();
}