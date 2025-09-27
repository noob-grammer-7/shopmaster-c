#include <stdio.h>
#include <stdbool.h>
#include <conio.h>

#ifndef CUSTOMER_H
#define CUSTOMER_H

// variables
char buffer[50];

typedef struct
{
    int sales_id;
    struct
    {
        char first[30];
        char last[30];
    };
} Customer;

// function initializations
bool add_customer(Customer);                      // add customer
void get_customer_details(Customer *);            // get customer details
void show_customer_details(Customer *);           // show customer detail
void view_customers();                            // view customers
int fetch_customers(Customer **);                 // fetch customers
bool fetch_customer_by_sales_id(int, Customer *); // fetch customer by sales id
void delete_customer_menu();                      // delete customer menu
bool delete_customer_by_sales_id(int);            // delete customer by sales id
void search_customer_menu();                      // search customer menu

// function definitions
// add customer
bool add_customer(Customer temp)
{
    bool status = false;

    FILE *fp = fopen("customers.txt", "ab");

    if (!fp)
    {
        return false;
    }

    if (fwrite(&temp, sizeof(Customer), 1, fp))
    {
        status = true;
    }

    fclose(fp);

    return status;
}

// get customer details
void get_customer_details(Customer *ptr)
{
    printf("\nGETTING CUSTOMER'S DETAILS\n\n");

    // first name
    printf("First name : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", ptr->first);
    strlwr(ptr->first);

    // last name
    printf("\nLast name  : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", ptr->last);
    strlwr(ptr->last);
}

// show customer details
void show_customer_details(Customer *ptr)
{
    capitalize_first_character(ptr->first);
    capitalize_first_character(ptr->last);

    printf("CUSTOMER DETAILS\n\n");
    printf("Sales ID    :: %d\n\n", ptr->sales_id);
    printf("Name        :: %s %s\n\n", ptr->first, ptr->last);
}

// view customers
void view_customers()
{
    Customer *customers = NULL;

    int i, customer_count = fetch_customers(&customers);

    common_header();
    printf("CUSTOMERS\n\n");

    printf("------------------------------------------\n");
    printf("%-8s %-12s %s\n", "S.N.", "Sales ID", "Name");
    printf("------------------------------------------\n");

    if (customer_count == 0)
    {
        show_message(warning, "No customers found!", true, 0, 2);
        getchar();
        return;
    }

    for (i = 0; i < customer_count; i++)
    {
        capitalize_first_character(customers[i].first);
        capitalize_first_character(customers[i].last);

        printf("%-8d %-12d %s %s\n", i + 1, customers[i].sales_id, customers[i].first, customers[i].last);
    }

    printf("------------------------------------------\n\n");
    printf("Press enter key to continue.");

    free(customers);

    getchar();
}

// fetch customers
int fetch_customers(Customer **customers)
{
    long file_size;
    int customer_count, read_count;

    Customer *arr;

    FILE *fp = fopen("customers.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    fseek(fp, 0, SEEK_END); // move file pointer to the end of the file
    file_size = ftell(fp);  // get file size
    rewind(fp);             // move file pointer to the beginning of the file

    if (file_size < 0)
    {
        fclose(fp);
        return 0;
    }

    customer_count = (size_t)file_size / sizeof(Customer);

    arr = malloc(customer_count * sizeof(Customer));

    if (!arr)
    {
        fclose(fp);
        return 0;
    }

    read_count = fread(arr, sizeof(Customer), customer_count, fp);

    fclose(fp);

    if (read_count != customer_count)
    {
        free(arr);
        return 0;
    }

    *customers = arr;

    return (int)customer_count;
}

// fetch customer by sales id
bool fetch_customer_by_sales_id(int id, Customer *ptr)
{
    bool status = false;

    Customer temp;

    FILE *fp = fopen("customers.txt", "rb");

    if (!fp)
    {
        return false;
    }

    while (fread(&temp, sizeof(temp), 1, fp))
    {
        if (id == temp.sales_id)
        {
            *ptr = temp;
            status = true;
            break;
        }
    }

    fclose(fp);

    return status;
}

// delete customer menu
void delete_customer_menu()
{
    int id;

    common_header();

    printf("DELETE CUSTOMER\n\n");

    // get sales id
    printf("Enter sales id : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &id))
    {
        show_message(warning, "Invalid input!", true, 1, 2);
    }
    else
    {
        if (delete_customer_by_sales_id(id)) // delete customer by sales id
        {
            show_message(success, "Customer deleted successfully.", true, 1, 2);
        }
        else
        {
            show_message(failure, "Couldn't find customer.", true, 1, 2);
        }
    }
    getchar();
}

// delete customer by sales id
bool delete_customer_by_sales_id(int id)
{
    int i, customer_count;
    bool customer_exists, deleted = false;

    FILE *fp_write;
    Customer customer, *customers;

    customer_exists = fetch_customer_by_sales_id(id, &customer); // search customer if exists

    if (!customer_exists)
    {
        return false;
    }

    customer_count = fetch_customers(&customers); // fetch customers

    fp_write = fopen("new_customers.txt", "wb");

    for (i = 0; i < customer_count; i++)
    {
        if (id == customers[i].sales_id)
        {
            deleted = true;
        }
        else
        {
            fwrite(&customers[i], sizeof(Customer), 1, fp_write);
        }
    }

    fclose(fp_write);

    if (!deleted)
    {
        return false;
    }

    deleted = false;

    if (remove("customers.txt") == 0)
    {
        if (rename("new_customers.txt", "customers.txt") == 0)
        {
            deleted = true;
        }
        else
        {
            remove("new_customers.txt");
        }
    }
    else
    {
        remove("new_customers.txt");
    }

    return deleted;
}

// search customer menu
void search_customer_menu()
{
    int id;
    bool status;

    Customer customer;

    common_header();

    printf("SEARCH CUSTOMER\n\n");

    // get sales id
    printf("Enter the sales ID : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &id))
    {
        show_message(warning, "Invalid sales ID!", true, 1, 2);
        getchar();
        return;
    }

    status = fetch_customer_by_sales_id(id, &customer); // fetch customer by sales id if exists

    if (!status)
    {
        show_message(warning, "Couldn't find customer!", true, 1, 2);
        getchar();
        return;
    }

    // show customer details
    common_header();
    show_customer_details(&customer); // show customer details

    printf("\nPress enter key to continue.");

    getchar();
}

#endif