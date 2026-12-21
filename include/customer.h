#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <stdbool.h>

typedef struct
{
    int sales_id;
    struct
    {
        char first[30];
        char last[30];
    };
} Customer;

bool add_customer(Customer);                      // add customer
void get_customer_details(Customer *);            // get customer details
void show_customer_details(Customer *);           // show customer detail
void view_customers();                            // view customers
int fetch_customers(Customer **);                 // fetch customers
bool fetch_customer_by_sales_id(int, Customer *); // fetch customer by sales id
void delete_customer_menu();                      // delete customer menu
bool delete_customer_by_sales_id(int);            // delete customer by sales id
void search_customer_menu();                      // search customer menu

#endif
