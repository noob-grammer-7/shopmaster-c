#ifndef INVENTORY_H
#define INVENTORY_H

#include <stdbool.h>

#include "date_time.h"
#include "customer.h"

// largest price and stock accepted, so totals always fit
#define MAX_PRICE 10000000
#define MAX_QUANTITY 1000000

// a product in stock, or (in the sold products file) a sold line item
typedef struct
{
    int id, sales_id, quantity;
    char name[30];
    double price;
    bool is_available;
} Product;

// sales
typedef struct
{
    int sales_id, employee_id;
    double gross_amount, discount, net_amount, tender, change;
    DateTime date_time;
} Sales;

// functions
void add_product();                  // add new product
void get_product_details(Product *); // get product details
int generate_product_id();           // generate product id
void update_product();               // update product
void restock_product();              // restock product
void show_sold_products();           // show sold products

void search_product_menu();    // search product menu
void search_product_by_id();   // search product by id
void search_product_by_name(); // search product by name

bool fetch_product_details(int, Product *); // fetch product details
int fetch_available_products(Product **);   // fetch available products
int fetch_products(Product **);             // fetch products

void view_product_details(bool, Product *); // view product details
void view_products(bool);                   // view all products
void view_out_of_stock_products();          // view out of stock products

void remove_product(); // remove product

bool replace_products(const Product *, int); // overwrite matching products in the inventory file
void print_sales_row(int, Sales *);          // one row of a sales report

// sales management
int generate_sales_id();                              // generate sales id
int fetch_all_sales_report(Sales **);                 // fetch all sales report
bool fetch_sales_report(int, Sales *);                // fetch sales report by id
void show_all_sales();                                // show all sales
void view_todays_sales_report();                      // view today's sales report
int fetch_sold_products_by_sales_id(int, Product **); // fetch sold products

void show_sales_report_header();             // header
void show_sales_report_footer(double, double); // footer

void search_sales_report_menu();    // search sales report
void search_annual_sales_report();  // search annual sales repost
void search_monthly_sales_report(); // search monthly sales report
void search_daily_sales_report();   // search daily sales report

void search_sales_by_id(); // search sales report by id

void search_sales_by_customer_name();                   // search sales by customer name
void view_product_list(int, Product *);                 // view product list
void draw_separator(bool, bool);                        // separator
void generate_invoice(Sales, Customer, int, Product *); // generates invoice
void search_invoice();                                  // show invoice
void sell_product(int);                                 // sell product
int find_product_index(int, Product *, int);            // index of a product in a list
bool save_sale(Sales *, Customer *, Product *, int);    // save a completed sale

#endif
