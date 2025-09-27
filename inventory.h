#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <conio.h>
#include <string.h>

// user define header files
#include "date_time.h"
#include "customer.h"
#include "shop.h"

#ifndef INVENTORY_H
#define INVENTORY_H

// variables
char buffer[50];

typedef struct
{
    int id, sales_id, quantity;
    char name[30];
    float price;
    bool is_available;
} Product;

// sales
typedef struct
{
    int sales_id, employee_id;
    float gross_amount, discount, net_amount, tender, change;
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

// sales management
int generate_sales_id();                              // generate sales id
int fetch_all_sales_report(Sales **);                 // fetch all sales report
bool fetch_sales_report(int, Sales *);                // fetch sales report by id
void show_all_sales();                                // show all sales
void view_todays_sales_report();                      // view today's sales report
int fetch_sold_products_by_sales_id(int, Product **); // fetch sold products

void show_sales_report_header();             // header
void show_sales_report_footer(float, float); // footer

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

// add product
void add_product()
{
    FILE *fp;
    Product product;

    char choice;
    bool add_more_product = true;

    do
    {
        common_header();
        printf("ADD NEW PRODUCT\n\n");

        get_product_details(&product); // get product details

        // assigning default values
        product.sales_id = 0;

        common_header();
        printf("PRODUCT DETAILS\n\n");
        view_product_details(true, &product); // view product details

        printf("Are you sure you want to add this product [y/n]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            show_message(warning, "Product addition cancelled!", true, 1, 2);
            getchar();
            return;
        }

        product.is_available = true;
        product.id = generate_product_id(); // generate random product id

        fp = fopen("products.txt", "ab");

        if (!fp)
        {
            show_message(failure, "\nProduct couldn't be added!", true, 1, 2);
            getchar();
            return;
        }

        if (fwrite(&product, sizeof(Product), 1, fp))
        {
            show_message(success, "Product added successfully.", false, 1, 2);
        }
        else
        {
            show_message(failure, "Product couldn't be added!", true, 1, 2);
            getchar();
            return;
        }

        fclose(fp);

        // ask use if they want to add another product
        printf("\nDo you want to add another product [y/n]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            add_more_product = false;
        }
    } while (add_more_product);
}

// get product details
void get_product_details(Product *ptr)
{
    bool valid;

    // get name
    printf("Name      : ");
    fgets(ptr->name, sizeof(ptr->name), stdin);
    ptr->name[strcspn(ptr->name, "\n")] = '\0';

    do
    {
        valid = false;
        printf("\nPrice     : ");

        if (fgets(buffer, sizeof(buffer), stdin))
        {
            if (sscanf(buffer, "%f", &ptr->price))
            {
                valid = true;
            }
            else
            {
                printf("\nInvalid product price !\n");
            }
        }
    } while (!valid);

    // get quantity
    do
    {
        valid = false;

        printf("\nQuantity  : ");
        if (fgets(buffer, sizeof(buffer), stdin))
        {
            if (sscanf(buffer, "%d", &ptr->quantity))
            {
                valid = true;
            }
            else
            {
                printf("\nInvalid product quantity!\n");
            }
        }
    } while (!valid);
}

// generate product id
int generate_product_id()
{
    long file_size;
    int product_count;

    FILE *fp = fopen("products.txt", "rb");

    if (!fp)
    {
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    fclose(fp);

    if (file_size <= 0)
    {
        return 1;
    }

    product_count = (int)file_size / sizeof(Product);

    return product_count + 1;
}

// update product
void update_product()
{
    FILE *fp_read, *fp_write;
    Product product, update_product;

    int product_id;
    char choice;
    bool product_found, updated = false;

    common_header();

    printf("UPDATE PRODUCT DETAILS\n\n");

    // get product details
    printf("Enter the product ID to update : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &product_id))
    {
        show_message(warning, "Invalid product ID.", true, 1, 2);
        getchar();
        return;
    }

    product_found = fetch_product_details(product_id, &update_product); // search product

    if (!product_found)
    {
        show_message(warning, "No product found with this ID!", true, 1, 2);
        getchar();
        return;
    }

    // show product details
    common_header();
    printf("PRODUCT DETAILS\n\n");
    view_product_details(false, &update_product); // view product details

    // get new details
    printf("GETTING NEW DETAILS\n\n");
    get_product_details(&update_product); // get product details

    // show new details
    common_header();
    printf("PRODUCT'S UPDATED DETAILS\n\n");
    view_product_details(false, &update_product); // view product's new details

    printf("Are you sure you want to update this product [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, " %c", &choice))
    {
        show_message(warning, "Invalid choice!", true, 1, 2);
        getchar();
        return;
    }

    // update product
    fp_read = fopen("products.txt", "rb");
    fp_write = fopen("updated_products.txt", "wb");

    if (!fp_read || !fp_write)
    {
        show_message(failure, "An error occurred!", true, 1, 2);

        if (fp_read)
        {
            fclose(fp_read);
        }

        if (fp_write)
        {
            fclose(fp_write);
        }
    }
    else
    {
        while (fread(&product, sizeof(Product), 1, fp_read))
        {
            fwrite(product.id == product_id ? &update_product : &product, sizeof(Product), 1, fp_write);
        }

        fclose(fp_read);
        fclose(fp_write);

        // remove olf file
        if (remove("products.txt") == 0)
        {
            if (rename("updated_products.txt", "products.txt") == 0)
            {
                updated = true;
            }
        }
        else
        {
            remove("updated_products.txt");
        }

        if (updated)
        {
            show_message(success, "Product updated successfully!", true, 1, 2);
        }
        else
        {
            show_message(failure, "Couldn't update product details!", true, 1, 2);
        }
    }

    getchar();
}

// restock product
void restock_product()
{
    int id, quantity;
    bool product_found, updated = false;

    FILE *fp_read, *fp_write;
    Product product, existing_product;

    common_header();
    printf("RESTOCK PRODUCT\n\n");

    // get product details
    printf("Enter product ID : ");
    fgets(buffer, sizeof(buffer), stdin); // get product id

    if (!sscanf(buffer, "%d", &id))
    {
        show_message(failure, "Invalid product ID.", true, 1, 2);
        getchar();
        return;
    }

    product_found = fetch_product_details(id, &product); // search for product

    if (!product_found)
    {
        show_message(warning, "Product not found with this ID.", true, 1, 2);
        getchar();
        return;
    }

    // show product details
    common_header();
    printf("PRODUCT DETAILS\n\n");

    view_product_details(false, &product); // view product details

    // get how much quantity to be added to stock
    printf("How much do you want to add? ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &quantity))
    {
        show_message(warning, "Invalid quantity!", true, 1, 2);
        getchar();
        return;
    }

    // stock must be greater than 0
    if (quantity <= 0)
    {
        show_message(warning, "Invalid product quantity!", true, 1, 2);
        getchar();
        return;
    }

    // proceed updating stock
    product.quantity += quantity;

    // update
    fp_read = fopen("products.txt", "rb");
    fp_write = fopen("new_products.txt", "wb");

    if (!fp_read || !fp_write)
    {
        if (fp_read)
        {
            fclose(fp_read);
        }

        if (fp_write)
        {
            fclose(fp_write);
        }

        show_message(failure, "An error occurred!", true, 1, 2);
        getchar();

        return;
    }

    // update stock
    while (fread(&existing_product, sizeof(Product), 1, fp_read))
    {
        fwrite(id == existing_product.id ? &product : &existing_product, sizeof(Product), 1, fp_write);
    }

    fclose(fp_read);
    fclose(fp_write);

    if (remove("products.txt") == 0) // remove old file
    {
        if (rename("new_products.txt", "products.txt") == 0) // rename new file
        {
            updated = true;
        }
    }
    else
    {
        remove("new_products.txt");
    }

    if (updated)
    {
        show_message(success, "Stock updated successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Couldn't update stock!", true, 1, 2);
    }

    getchar();
}

// show sold products
void show_sold_products()
{
    int product_count = 0;

    Product product;

    FILE *fp = fopen("sold_products.txt", "rb");

    common_header();

    printf("SOLD PRODUCTS\n\n");

    if (!fp)
    {
        show_message(info, "No record found!", true, 0, 2);
        getchar();
        return;
    }

    printf("-------------------------------------------------------------------------------\n");
    printf("%-7s %-10s %-10s %-25s %-7s %-7s %s\n", "S.N.", "ID", "Sales ID", "Name", "Price", "Qty", "Total");
    printf("-------------------------------------------------------------------------------\n");

    while (fread(&product, sizeof(Product), 1, fp))
    {
        get_word_case(product.name);
        printf("%-7d %-10d %-10d %-25s %-7.2f %-7d %.2f\n", ++product_count, product.id, product.sales_id, product.name, product.price, product.quantity, product.price * product.quantity);
    }

    fclose(fp);

    if (product_count == 0)
    {
        show_message(info, "No record found!", true, 1, 2);
    }
    else
    {
        printf("-------------------------------------------------------------------------------\n");
        printf("\nPress enter key to continue.");
    }

    getchar();
}

// search product menu
void search_product_menu()
{
    int i;
    char choice;
    char options[3][20] = {
        "Search By ID",
        "Search By Name",
        "Go Back",
    };

    while (1)
    {

        common_header();

        printf("SEARCH PRODUCT MENU\n\n");

        for (i = 0; i < 3; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("\nYour choice [1-3] : ");

        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            search_product_by_id(); // search product by id
            break;
        case '2':
            search_product_by_name(); // search product by name
            break;
        case '3':
            return;
        default:
            show_message(warning, "Invalid choice!", true, 1, 2);
            getchar();
        }
    }

    printf("Press enter key to continue.");

    getchar();
}

// search product by id
void search_product_by_id()
{
    int id;
    bool product_found = false;

    Product product;

    common_header();

    printf("SEARCH PRODUCT BY ID\n\n");

    // get product id
    printf("Enter the product ID : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &id))
    {
        show_message(warning, "Invalid product ID!", true, 1, 2);
        getchar();
        return;
    }

    product_found = fetch_product_details(id, &product); // fetch product details if available

    if (!product_found)
    {
        show_message(warning, "Couldn't find the product!", true, 1, 2);
    }
    else
    {
        common_header();
        printf("PRODUCT DETAILS\n\n");

        view_product_details(false, &product); // view product details

        printf("\nPress enter key to continue.");
    }

    getchar();
}

// search product
void search_product_by_name()
{
    int i, count = 0, product_count;
    char name[30];
    bool product_found = false;

    Product *products;

    common_header();

    printf("SEARCH PRODUCT BY NAME\n\n");

    // fetch all products
    product_count = fetch_products(&products);

    if (product_count == 0)
    {
        show_message(info, "No product has been added yet!", true, 0, 2);
        getchar();
        return;
    }

    // get product name
    printf("Enter the product name : ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    strlwr(name); // convert string into lowercase

    common_header();

    printf("Searching for %s.\n\n", name);

    printf("----------------------------------------------------------------------------------------\n");
    printf("%-8s %-8s %-24s %-9s %-7s %-13s %s\n", "S.N.", "ID", "Name", "Price", "Qty.", "Total Price", "Is Available");
    printf("----------------------------------------------------------------------------------------\n");

    // search product
    for (i = 0; i < product_count; i++)
    {
        if (strcmp(name, strlwr(products[i].name)) == 0)
        {
            product_found = true;
            get_word_case(products[i].name);
            printf("%-8d %-8d %-24s %-9.2f %-7d %-13.2f %s\n", ++count, products[i].id, products[i].name, products[i].price, products[i].quantity, products[i].price * products[i].quantity, products[i].is_available ? "Yes" : "No");
        }
    }

    if (!product_found)
    {
        show_message(warning, "Couldn't find the product!", true, 1, 2);
    }
    else
    {
        printf("----------------------------------------------------------------------------------------\n");
        printf("\nPress enter key to continue.");
    }

    free(products);

    getchar();
}

// fetch product details
bool fetch_product_details(int id, Product *product)
{
    bool product_found = false;

    Product existing_product;

    FILE *fp = fopen("products.txt", "rb");

    if (!fp)
    {
        return false;
    }

    while (fread(&existing_product, sizeof(Product), 1, fp))
    {
        if (existing_product.id == id)
        {
            product_found = true;
            *product = existing_product;
            break;
        }
    }

    fclose(fp);

    return product_found;
}

// fetch available products
int fetch_available_products(Product **products)
{
    int product_count = 0;

    Product prod;

    FILE *fp = fopen("products.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    *products = NULL;

    while (fread(&prod, sizeof(Product), 1, fp))
    {
        if (prod.is_available)
        {
            Product *tmp = realloc(*products, (product_count + 1) * sizeof(Product));

            if (!tmp)
            {
                fclose(fp);
                free(*products);
                return 0;
            }

            *products = tmp;
            (*products)[product_count] = prod;

            product_count++;
        }
    };

    fclose(fp);

    return product_count;
}

// fetch products
int fetch_products(Product **products)
{
    long file_size;
    int product_count = 0, read_count;

    Product *temp;

    FILE *fp = fopen("products.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    rewind(fp);

    product_count = (int)file_size / sizeof(Product);

    temp = malloc(product_count * sizeof(Product));

    if (!temp)
    {
        fclose(fp);
        return 0;
    }

    read_count = fread(temp, sizeof(Product), product_count, fp);

    fclose(fp);

    if (read_count != product_count)
    {
        free(temp);
        return 0;
    }

    *products = temp;

    return (int)product_count;
}

// view product details
void view_product_details(bool isNew, Product *pro)
{
    char currency[5];

    get_currency(currency); // get currency

    get_word_case(pro->name);

    if (!isNew)
    {
        printf("ID        : %d\n\n", pro->id);
    }

    printf("Name      : %s\n\n", pro->name);
    printf("Price     : %s %.2f\n\n", currency, pro->price);
    printf("Quantity  : %d\n\n", pro->quantity);
    printf("Available : %s\n\n", pro->is_available ? "Yes" : "No");
}

// view all products
void view_products(bool all)
{
    int i, product_count = 0, total_quantity = 0;

    float total = 0.0;

    Product *products;

    common_header();

    all ? printf("ALL PRODUCTS\n\n") : printf("AVAILABLE PRODUCTS\n\n");

    product_count = all ? fetch_products(&products) : fetch_available_products(&products); // fetch products

    if (product_count == 0)
    {
        show_message(info, "No product has been added yet!", true, 0, 2);
        getchar();
        return;
    }

    if (all)
    {
        printf("-----------------------------------------------------------------------------------------\n");
        printf("%-6s %-8s %-27s %9s %7s  %12s  %s\n", "S.N.", "ID", "Name", "Price", "Qty.", "Total Price", "Is Available");
        printf("-----------------------------------------------------------------------------------------\n");
    }
    else
    {
        printf("----------------------------------------------------------------------------\n");
        printf("%-6s %-8s %-27s %9s %7s  %12s\n", "S.N.", "ID", "Name", "Price", "Qty.", "Total Price");
        printf("----------------------------------------------------------------------------\n");
    }

    for (i = 0; i < product_count; i++)
    {
        get_word_case(products[i].name);

        if (all)
        {
            total += products[i].price * products[i].quantity;
            total_quantity += products[i].quantity;
            printf("%-6d %-8d %-27s %9.2f %7d  %12.2f  %s\n", i + 1, products[i].id, products[i].name, products[i].price, products[i].quantity, products[i].price * products[i].quantity, products[i].is_available ? "Yes" : "No");
        }
        else
        {
            total += products[i].price * products[i].quantity;
            total_quantity += products[i].quantity;
            printf("%-6d %-8d %-27s %9.2f %7d   %11.2f\n", i + 1, products[i].id, products[i].name, products[i].price, products[i].quantity, products[i].price * products[i].quantity);
        }
    }

    if (all)
    {
        printf("-----------------------------------------------------------------------------------------\n");
    }
    else
    {
        printf("----------------------------------------------------------------------------\n");
    }

    // total
    printf("%-53s %7d   %11.2f\n", "Total", total_quantity, total);

    if (all)
    {
        printf("-----------------------------------------------------------------------------------------\n");
    }
    else
    {
        printf("----------------------------------------------------------------------------\n");
    }

    printf("\nPress enter key to continue.");

    free(products);

    getchar();
}

// view out of stock products
void view_out_of_stock_products()
{
    Product product;
    FILE *fp;

    int product_count = 0, out_of_stock_count = 0;

    common_header();

    printf("OUT OF STOCK PRODUCTS\n\n");

    fp = fopen("products.txt", "rb");

    if (!fp)
    {
        show_message(info, "No product found!", true, 0, 2);
        getch();
        return;
    }

    // header
    printf("-------------------------------------------------------\n");
    printf("%-7s %-8s %-27s %9s\n", "S.N.", "ID", "Name", "Price");
    printf("-------------------------------------------------------\n");

    while (fread(&product, sizeof(Product), 1, fp))
    {
        product_count++;

        if (product.quantity == 0)
        {
            out_of_stock_count++;
            printf("%-7d %-8d %-27s %9.2f\n", out_of_stock_count, product.id, product.name, product.price);
        }
    }

    fclose(fp);

    if (product_count == 0)
    {
        show_message(info, "No product has been added yet!", true, 0, 2);
    }
    else
    {
        if (out_of_stock_count == 0)
        {
            show_message(success, "All the products are in stock!", true, 0, 2);
        }
        else
        {
            printf("-------------------------------------------------------\n\n");
            printf("Press enter key to continue.");
        }
    }

    getchar();
}

// remove product
void remove_product()
{
    int product_id;
    char choice;
    bool product_found, removed = false;

    FILE *fp_read, *fp_write;
    Product product;

    common_header();

    printf("REMOVE PRODUCT\n\n");

    // get product id
    printf("Enter the product ID to remove : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &product_id))
    {
        show_message(warning, "Invalid product ID!", true, 1, 2);
        getchar();
        return;
    }

    // search product
    product_found = fetch_product_details(product_id, &product); // fetch product details

    if (!product_found)
    {
        show_message(warning, "No product found with this ID!", true, 1, 2);
        getchar();
        return;
    }

    common_header();
    printf("PRODUCT DETAILS\n\n");

    view_product_details(false, &product); // view product details

    printf("Are you sure you want to remove this product [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(info, "\nProduct removal cancelled!", true, 1, 2);
        getchar();
        return;
    }

    // proceed product removal
    fp_read = fopen("products.txt", "rb");
    fp_write = fopen("new_products.txt", "wb");

    while (fread(&product, sizeof(Product), 1, fp_read))
    {
        if (product.id == product_id)
        {
            product.is_available = false;
        }
        fwrite(&product, sizeof(Product), 1, fp_write);
    }

    fclose(fp_read);
    fclose(fp_write);

    // remove old file
    if (remove("products.txt") == 0)
    {
        // rename new file
        if (rename("new_products.txt", "products.txt") == 0)
        {
            removed = true;
        }
    }
    else
    {
        remove("new_products.txt");
    }

    if (removed)
    {
        show_message(success, "Product removed successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Product couldn't be removed!", true, 1, 2);
    }

    getchar();
}

// generate sales id
int generate_sales_id()
{
    int max_sales_id = 0;

    Sales sales;

    FILE *fp = fopen("sales_log.txt", "rb");

    if (!fp)
    {
        return max_sales_id + 1;
    }

    while (fread(&sales, sizeof(Sales), 1, fp))
    {
        if (sales.sales_id > max_sales_id)
        {
            max_sales_id = sales.sales_id;
        }
    }

    fclose(fp);

    return max_sales_id + 1;
}

// show all sales
void show_all_sales()
{
    float total_gross, total_net;
    char formatted_date[15], formatted_time[15];
    int i, sales_count;

    Sales *sales = NULL;

    sales_count = fetch_all_sales_report(&sales);

    common_header();

    printf("ALL SALES\n\n");

    if (sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 0, 2);
        getchar();
        return;
    }

    show_sales_report_header(); // header

    for (i = 0; i < sales_count; i++)
    {
        total_gross += sales[i].gross_amount;
        total_net += sales[i].net_amount;

        formatted_date[0] = '\0';
        formatted_time[0] = '\0';

        get_formatted_date(sales[i].date_time, formatted_date);
        get_formatted_time(sales[i].date_time, formatted_time);

        printf("%-6d %-10d %-12d %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", i + 1, sales[i].sales_id, sales[i].employee_id, formatted_date, formatted_time, sales[i].gross_amount, sales[i].discount, sales[i].net_amount, sales[i].tender, sales[i].change);
    }

    show_sales_report_footer(total_gross, total_net); // footer

    free(sales);

    printf("\nPress enter key to continue.");

    getchar();
}

// header
void show_sales_report_header()
{
    printf("--------------------------------------------------------------------------------------------------------------------\n");
    printf("%-6s %-10s %-12s %13s %12s %10s %13s %10s %10s %10s\n", "S.N.", "Sales ID", "Employee ID", "Date", "Time", "GROSS", "Discount(%)", "NET", "TENDER", "CHANGE");
    printf("--------------------------------------------------------------------------------------------------------------------\n");
}

// footer
void show_sales_report_footer(float total_gross, float total_net)
{
    printf("--------------------------------------------------------------------------------------------------------------------\n");
    printf("%-57s %10.2f %13.2f %10.2f\n", "Total", total_gross, total_gross - total_net, total_net);
    printf("--------------------------------------------------------------------------------------------------------------------\n");
}

// fetch all sales report
int fetch_all_sales_report(Sales **reports)
{
    long file_size;
    int sales_count, read_count;

    Sales *temp;

    FILE *fp = fopen("sales_log.txt", "rb");

    if (!fp) // couldn't open file
    {
        return 0;
    }

    if (fseek(fp, 0, SEEK_END) != 0) // seek error
    {
        fclose(fp);
        return 0;
    }

    file_size = ftell(fp);

    if (file_size < 0) // empty file
    {
        fclose(fp);
        return 0;
    }

    rewind(fp);

    sales_count = (int)file_size / sizeof(Sales);

    temp = malloc(sales_count * sizeof(Sales));

    if (!temp) // allocation failed
    {
        fclose(fp);
        return 0;
    }

    read_count = fread(temp, sizeof(Sales), sales_count, fp);
    fclose(fp);

    if (sales_count != read_count) // read error or file truncated
    {
        free(temp);
        return 0;
    }

    *reports = temp;

    return read_count;
}

// fetch sales report by id
bool fetch_sales_report(int id, Sales *sales)
{
    bool status = false;

    Sales temp;

    FILE *fp = fopen("sales_log.txt", "rb");

    if (!fp)
    {
        return status;
    }

    while (fread(&temp, sizeof(Sales), 1, fp))
    {
        if (temp.sales_id == id)
        {
            status = true;
            *sales = temp;
            break;
        }
    }

    fclose(fp);

    return status;
}

// today's sales report
void view_todays_sales_report()
{
    int i, total_sales_count, sales_count = 0;
    char formatted_date[15], formatted_time[15];
    float total_gross = 0.0, total_net = 0.0;

    Sales *sales;
    DateTime today;

    total_sales_count = fetch_all_sales_report(&sales); // fetch all sales

    common_header();

    today = get_current_datetime();                    // get current date
    get_formatted_date(today, formatted_date);         // get formatted date
    printf("TODAY'S SALES :: %s\n\n", formatted_date); // show current date

    if (total_sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 0, 2);
        getchar();
        return;
    }

    show_sales_report_header(); // sales header

    for (i = 0; i < total_sales_count; i++)
    {
        if (sales[i].date_time.year == today.year && sales[i].date_time.month == today.month && sales[i].date_time.day == today.day)
        {
            sales_count++;

            total_gross += sales[i].gross_amount;
            total_net += sales[i].net_amount;

            get_formatted_time(sales[i].date_time, formatted_time);
            get_formatted_date(sales[i].date_time, formatted_date);

            printf("%-6d %-10d %-12d %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", i + 1, sales[i].sales_id, sales[i].employee_id, formatted_date, formatted_time, sales[i].gross_amount, sales[i].discount, sales[i].net_amount, sales[i].tender, sales[i].change);
        }
    }

    if (sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 1, 2);
    }
    else
    {
        show_sales_report_footer(total_gross, total_net);
        printf("\nPress enter key to continue.");
    }

    free(sales);

    getchar();
}

// search sales report
void search_sales_report_menu()
{
    int i;
    char choice;
    char options[6][25] = {"Annual", "Monthly", "Daily", "Search By ID", "Search By Customer Name", "Go Back"};

    while (1)
    {
        common_header();

        for (i = 0; i < 6; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("Your choice [1-6] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            search_annual_sales_report(); // search annual sales report
            break;
        case '2':
            search_monthly_sales_report(); // search monthly sales report
            break;
        case '3':
            search_daily_sales_report(); // search daily sales report
            break;
        case '4':
            search_sales_by_id(); // search by id
            break;
        case '5':
            search_sales_by_customer_name(); // search sales by customer name
            break;
        case '6':
            return;
        default:
            show_message(warning, "Invalid Choice!", true, 1, 2);
            getchar();
        }
    }
}

// search annual sales repost
void search_annual_sales_report()
{
    int i, year, all_sales_count, sales_count = 0;
    float total_gross = 0.0, total_net = 0.0;
    char formatted_date[15], formatted_time[15];

    Sales *all_sales = NULL;

    common_header();

    printf("SEARCH ANNUAL SALES REPORT\n\n");

    printf("Enter year to search :: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &year))
    {
        show_message(warning, "Invalid year!", true, 1, 2);
        getchar();
        return;
    }

    all_sales_count = fetch_all_sales_report(&all_sales); // fetch all sales

    if (all_sales_count == 0)
    {
        show_message(warning, "No sales report found!", true, 1, 2);
        getchar();
        return;
    }

    common_new_line(1);

    show_sales_report_header();

    for (i = 0; i < all_sales_count; i++)
    {
        if (all_sales[i].date_time.year == year)
        {
            sales_count++;
            total_gross += all_sales[i].gross_amount;
            total_net += all_sales[i].net_amount;

            get_formatted_time(all_sales[i].date_time, formatted_time);
            get_formatted_date(all_sales[i].date_time, formatted_date);

            printf("%-6d %-10d %-12d %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", ++sales_count, all_sales[i].sales_id, all_sales[i].employee_id, formatted_date, formatted_time, all_sales[i].gross_amount, all_sales[i].discount, all_sales[i].net_amount, all_sales[i].tender, all_sales[i].change);
        }
    }

    free(all_sales);

    if (sales_count == 0)
    {
        show_message(info, "No sales report found!", false, 1, 2);
    }
    else
    {
        show_sales_report_footer(total_gross, total_net);
    }

    printf("\nPress enter key to continue.");
    getchar();
}

// search monthly sales report
void search_monthly_sales_report()
{
    int i, year, month, all_sales_count, sales_count = 0;
    float total_gross = 0.0, total_net = 0.0;
    char formatted_date[15], formatted_time[15], month_name[10];

    Sales *all_sales = NULL;

    common_header();

    printf("SEARCH MONTHLY SALES REPORT\n\n");

    // get year
    printf("Enter year to search :: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &year))
    {
        show_message(warning, "Invalid year!", true, 1, 2);
        getchar();
        return;
    }

    // get month
    printf("\nEnter month to search [1-12] :: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &month))
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        getchar();
        return;
    }

    // check for the valididy of the month
    if (month <= 0 || month > 12)
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        getchar();
        return;
    }

    all_sales_count = fetch_all_sales_report(&all_sales); // fetch all sales

    if (all_sales_count == 0)
    {
        show_message(warning, "No sales report found!", true, 1, 2);
        getchar();
        return;
    }

    common_header();

    get_month_name(month, true, month_name); // get month name

    printf("SALES REPORT OF :: %d, %s\n\n", year, month_name);

    show_sales_report_header(); // header

    for (i = 0; i < all_sales_count; i++)
    {
        if (all_sales[i].date_time.year == year && all_sales[i].date_time.month == month)
        {
            sales_count++;
            total_gross += all_sales[i].gross_amount;
            total_net += all_sales[i].net_amount;

            get_formatted_time(all_sales[i].date_time, formatted_time);
            get_formatted_date(all_sales[i].date_time, formatted_date);

            printf("%-6d %-10d %-12d %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", ++sales_count, all_sales[i].sales_id, all_sales[i].employee_id, formatted_date, formatted_time, all_sales[i].gross_amount, all_sales[i].discount, all_sales[i].net_amount, all_sales[i].tender, all_sales[i].change);
        }
    }

    free(all_sales);

    if (sales_count == 0)
    {
        show_message(info, "No sales report found!", false, 1, 2);
    }
    else
    {
        show_sales_report_footer(total_gross, total_net); // footer
    }

    printf("\nPress enter key to continue.");

    getchar();
}

// search daily sales report
void search_daily_sales_report()
{
    int i, year, month, day, all_sales_count, sales_count = 0;
    float total_gross = 0.0, total_net = 0.0;
    char formatted_date[15], formatted_time[15];

    DateTime search_date;
    Sales *all_sales = NULL;

    common_header();

    printf("SEARCH DAILY SALES REPORT\n\n");

    // get year
    printf("Enter year to search :: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &year))
    {
        show_message(warning, "Invalid year!", true, 1, 2);
        getchar();
        return;
    }

    // get month
    printf("\nEnter month to search [1-12] :: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &month))
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        getchar();
        return;
    }

    // check for the valididy of the month
    if (month <= 0 || month > 12)
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        getchar();
        return;
    }

    // get day
    printf("\nEnter day to search [1-31] :: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &day))
    {
        show_message(warning, "Invalid day!", true, 1, 2);
        getchar();
        return;
    }

    // check for the valididy of the month
    if (day <= 0 || day > 31)
    {
        show_message(warning, "Invalid day!", true, 1, 2);
        getchar();
        return;
    }

    all_sales_count = fetch_all_sales_report(&all_sales); // fetch all sales

    if (all_sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 1, 2);
        getchar();
        return;
    }

    common_header();

    // convert provided input into date time
    search_date.year = year;
    search_date.month = month;
    search_date.day = day;

    get_formatted_date(search_date, formatted_date);

    printf("SALES REPORT OF :: %s\n\n", formatted_date);

    show_sales_report_header(); // header

    for (i = 0; i < all_sales_count; i++)
    {
        if (all_sales[i].date_time.year == year && all_sales[i].date_time.month == month && all_sales[i].date_time.day == day)
        {
            sales_count++;
            total_gross += all_sales[i].gross_amount;
            total_net += all_sales[i].net_amount;

            get_formatted_time(all_sales[i].date_time, formatted_time);
            get_formatted_date(all_sales[i].date_time, formatted_date);
            printf("%-6d %-10d %-12d %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", ++sales_count, all_sales[i].sales_id, all_sales[i].employee_id, formatted_date, formatted_time, all_sales[i].gross_amount, all_sales[i].discount, all_sales[i].net_amount, all_sales[i].tender, all_sales[i].change);
        }
    }

    free(all_sales);

    if (sales_count == 0)
    {
        show_message(info, "No sales report found!", false, 1, 2);
    }
    else
    {
        show_sales_report_footer(total_gross, total_net); // footer
    }

    printf("\nPress enter key to continue.");

    getchar();
}

// search sales id using sales id
void search_sales_by_id()
{
    int i, id, all_sales_count;
    bool sales_record_found = false;
    char currency[5], formatted_date[15], formatted_time[15];

    Sales *all_sales;

    all_sales_count = fetch_all_sales_report(&all_sales);

    common_header();

    if (all_sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 0, 2);
        getchar();
        return;
    }

    // get sales ID
    printf("Enter the sales ID : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &id))
    {
        show_message(warning, "Invalid ID!", true, 1, 2);
        getchar();
    }

    for (i = 0; i < all_sales_count; i++)
    {
        if (all_sales[i].sales_id == id)
        {
            sales_record_found = true;

            get_currency(currency);

            // get formatted date & time
            get_formatted_date(all_sales[i].date_time, formatted_date);
            get_formatted_time(all_sales[i].date_time, formatted_time);

            // show sales details
            common_header();

            printf("SALES DETAILS\n\n");

            printf("ID                ::   %d\n\n", all_sales[i].sales_id);
            printf("Employee ID       ::   %d\n\n", all_sales[i].employee_id);
            printf("Date              ::   %s\n\n", formatted_date);
            printf("Time              ::   %s\n\n", formatted_time);
            printf("Gross Amount      ::   %s.%.2f\n\n", currency, all_sales[i].gross_amount);
            printf("Discount          ::   %.2f%%\n\n", all_sales[i].discount);
            printf("Net Amount        ::   %s.%.2f\n\n", currency, all_sales[i].net_amount);
            printf("Tender            ::   %s.%.2f\n\n", currency, all_sales[i].tender);
            printf("Change            ::   %s.%.2f\n\n", currency, all_sales[i].change);

            printf("Press enter key to continue.");

            break;
        }
    }

    if (!sales_record_found)
    {
        show_message(info, "Couldn't find the sales record!", true, 1, 2);
    }

    free(all_sales);

    getchar();
}

// search sales by customer name
void search_sales_by_customer_name()
{
    Sales *all_sales;
    Customer customer, *all_customers;

    int i, j, all_customer_count, all_sales_count, sales_count = 0;
    char formatted_date[15], formatted_time[15], full_name[60];

    // fetch all sales report
    all_sales_count = fetch_all_sales_report(&all_sales);

    // fetch all customer
    all_customer_count = fetch_customers(&all_customers);

    common_header();

    printf("SEARCH SALES REPORT BY CUSTOMER NAME\n\n");

    if (all_sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 0, 2);
        free(all_sales);
        free(all_customers);
        getchar();
        return;
    }

    if (all_customer_count == 0)
    {
        show_message(warning, "No customer found!", true, 1, 2);
        free(all_sales);
        free(all_customers);
        getchar();
        return;
    }

    printf("Enter first name : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", customer.first);

    printf("\nEnter last name  : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", customer.last);

    // convert string into lowercase
    strlwr(customer.first);
    strlwr(customer.last);

    common_header();

    // capitalize first character
    capitalize_first_character(customer.first);
    capitalize_first_character(customer.last);

    printf("Searching sales reports of %s %s.\n\n", customer.first, customer.last);

    // converting name into lowercase
    strlwr(customer.first);
    strlwr(customer.last);

    // header
    printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("%-6s %-10s %-12s %-20s %13s %12s %10s %13s %10s %10s %10s\n", "S.N.", "Sales ID", "Employee ID", "Customer Name", "Date", "Time", "GROSS", "Discount(%)", "NET", "TENDER", "CHANGE");
    printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");

    // search customer
    for (i = 0; i < all_customer_count; i++)
    {
        if (strcmp(all_customers[i].first, customer.first) == 0 || strcmp(all_customers[i].last, customer.last) == 0) // filter customer
        {
            // fetch sales id
            for (j = 0; j < all_sales_count; j++)
            {
                if (all_sales[j].sales_id == all_customers[j].sales_id)
                {
                    sales_count++;
                    formatted_date[0] = '\0';
                    formatted_time[0] = '\0';

                    get_formatted_date(all_sales[j].date_time, formatted_date);
                    get_formatted_time(all_sales[j].date_time, formatted_time);

                    strcpy(full_name, all_customers[i].first);
                    strcat(full_name, " ");
                    strcat(full_name, all_customers[i].last);

                    get_word_case(full_name);

                    printf("%-6d %-10d %-12d %-20s %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", j + 1, all_sales[i].sales_id, all_sales[i].employee_id, full_name, formatted_date, formatted_time, all_sales[i].gross_amount, all_sales[i].discount, all_sales[i].net_amount, all_sales[i].tender, all_sales[i].change);
                    break;
                }
            }
        }
    }

    if (sales_count == 0)
    {
        show_message(info, "No sales record found!", true, 1, 2);
    }
    else
    {
        printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");
        printf("\nPress enter to continue.");
    }

    free(all_sales);
    free(all_customers);

    getchar();
}

// view product list
void view_product_list(int product_count, Product *products)
{
    int i;
    float amt;

    draw_separator(true, true); // separator
    printf("%-6s %-24s %10s %7s %9s\n", "S.N.", "Item", "Rate", "Qty.", "Amount");
    draw_separator(false, true); // separator

    for (i = 0; i < product_count; i++)
    {
        amt = products[i].price * products[i].quantity;
        get_word_case(products[i].name);
        printf("%-6d %-24s %10.2f %7d %9.2f\n", i + 1, products[i].name, products[i].price, products[i].quantity, amt);
    }

    draw_separator(false, false); // separator
}

// separater
void draw_separator(bool new_line_before, bool new_line_after)
{
    if (new_line_before)
    {
        printf("\n");
    }

    printf("------------------------------------------------------------");

    if (new_line_after)
    {
        printf("\n");
    }
}

// generate invoice
void generate_invoice(Sales sales, Customer customer, int product_count, Product *products)
{
    Shop shop;

    fetch_shop_details(&shop); // get shop details

    // shop details
    get_word_case(shop.name);
    get_word_case(shop.tole_village);
    get_word_case(shop.vdc_municipality);

    printf("%s\n", shop.name);
    printf("%s, %s - %d\n", shop.tole_village, shop.vdc_municipality, shop.ward);
    printf("PAN: %s\n", shop.pan);
    printf("Phone No: %s\n", shop.contact_number);

    // customer details
    printf("\nBill Number   : %d", sales.sales_id);

    capitalize_first_character(customer.first);
    capitalize_first_character(customer.last);

    printf("\nCustomer Name : %s %s\n", customer.first, customer.last);

    // products
    view_product_list(product_count, products);

    // printf("\n\n%31s %-18s %9.2f", " ", "Gross Amount", sales.gross_amount);
    printf("\n\n%36s %-13s %9.2f", " ", "Gross Amount", sales.gross_amount);
    printf("\n\n%36s %-13s %8.2f%%", " ", "Discount", sales.discount);
    printf("\n\n%36s %-13s %9.2f", " ", "Net Amount", sales.net_amount);
    printf("\n\n%36s %-13s %9.2f", " ", "Tender", sales.tender);
    printf("\n\n%36s %-13s %9.2f\n", " ", "Change", sales.change);

    draw_separator(true, false); // separator
}

// search invoice
void search_invoice()
{
    int sales_id, product_count;
    bool sales_exists, customer_exists;

    Sales sales;
    Product *products;
    Customer customer;

    common_header();

    printf("SEARCH INVOICE\n\n");

    printf("Enter sales ID : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &sales_id))
    {
        show_message(warning, "Invalid ID!", true, 1, 2);
        getchar();
        return;
    }

    sales_exists = fetch_sales_report(sales_id, &sales); // fetch sales report

    if (!sales_exists)
    {
        show_message(warning, "Couldn't find the invoice!", true, 1, 2);
        getchar();
        return;
    }

    customer_exists = fetch_customer_by_sales_id(sales_id, &customer); // fetch customer by sales id

    if (!customer_exists)
    {
        show_message(warning, "Couldn't find the customer details!", true, 1, 2);
        getchar();
        return;
    }

    product_count = fetch_sold_products_by_sales_id(sales_id, &products); // fetch products by sales id

    if (product_count == 0)
    {
        show_message(warning, "Couldn't find the sold products!", true, 1, 2);
    }
    else
    {
        common_header();
        generate_invoice(sales, customer, product_count, products); // generate invoice
        printf("\n\nPress enter key to continue.");
    }

    getchar();
}

// fetch sold products by sales id
int fetch_sold_products_by_sales_id(int sales_id, Product **products)
{
    int product_count = 0;

    Product product, *temp = NULL;

    FILE *fp = fopen("sold_products.txt", "rb");

    if (!fp)
    {
        perror("file open");
        return 0;
    }

    while (fread(&product, sizeof(product), 1, fp))
    {
        if (product.sales_id == sales_id)
        {
            temp = realloc(temp, (product_count + 1) * sizeof(Product));

            if (!temp)
            {
                perror("Memory Allocation");
                fclose(fp);
                return 0;
            }

            temp[product_count] = product;

            product_count++;
        }
    }

    fclose(fp);

    *products = temp;

    return product_count;
}

// sell product
void sell_product(int employee_id)
{
    char choice;
    bool out_of_stock, product_exists, available_for_sale, valid_quantity, product_already_added, is_selling_product, file_status, sales_status;
    int i, j, id, quantity, existing_product_count, selling_product_count = 0;

    FILE *fp_read, *fp_write;
    Product *existing_products, *selling_products;
    Sales sales;
    Customer customer;

    common_header();
    printf("SELL PRODUCT\n");

    existing_product_count = fetch_available_products(&existing_products); // fetch available products

    if (existing_product_count == 0)
    {
        show_message(info, "No product has been added yet!", true, 1, 2);
        getchar();
        return;
    }

    selling_products = malloc((selling_product_count + 1) * sizeof(Product));

    while (1)
    {
        common_header();
        printf("-------------------------------------------------------\n");
        printf("%-8s %-27s %10s %6s\n", "ID", "Item", "Rate", "Qty.");
        printf("-------------------------------------------------------\n");

        for (i = 0; i < existing_product_count; i++)
        {
            printf("%-8d %-27s %10.2f %6d\n", existing_products[i].id, existing_products[i].name, existing_products[i].price, existing_products[i].quantity);
        }

        printf("-------------------------------------------------------\n\n");

        // get product id
        printf("Enter product ID to sell : ");
        fgets(buffer, sizeof(buffer), stdin);

        if (!sscanf(buffer, "%d", &id))
        {
            show_message(failure, "Invalid ID!", false, 1, 2);
            printf("Do you want to try again [y/n]? ");

            fgets(buffer, sizeof(buffer), stdin);
            sscanf(buffer, " %c", &choice);

            if (choice != 'y' && choice != 'Y')
            {
                free(existing_products);
                free(selling_products);
                return;
            }
        }
        else
        {
            // check if the product is out of stock
            out_of_stock = false;

            for (i = 0; i < existing_product_count; i++)
            {
                if (existing_products[i].id == id && existing_products[i].quantity == 0)
                {
                    out_of_stock = true;
                    break;
                }
            }

            if (out_of_stock)
            {
                show_message(warning, "Sorry! this product is out of stock!", false, 1, 2);

                printf("Do you want to try again [y/n]? ");

                fgets(buffer, sizeof(buffer), stdin);
                sscanf(buffer, " %c", &choice);

                if (choice != 'y' && choice != 'Y')
                {
                    free(existing_products);
                    free(selling_products);
                    return;
                }
            }
            else
            {
                // check if the product is already added
                product_already_added = false;

                for (i = 0; i < selling_product_count; i++)
                {
                    if (selling_products[i].id == id)
                    {
                        product_already_added = true;
                        break;
                    }
                }

                if (product_already_added)
                {
                    show_message(warning, "This product is already added!", false, 1, 2);
                    printf("Do you want to add another product [y/n]? ");
                    fgets(buffer, sizeof(buffer), stdin);
                    sscanf(buffer, " %c", &choice);

                    if (choice != 'y' && choice != 'Y')
                    {
                        break;
                    }
                }
                else
                {
                    // validate that the product exists & available to be sold
                    product_exists = false;
                    available_for_sale = false;

                    for (i = 0; i < existing_product_count; i++)
                    {
                        if (existing_products[i].id == id)
                        {
                            product_exists = true;
                            available_for_sale = existing_products[i].is_available;
                            break;
                        }
                    }

                    if (!product_exists)
                    {
                        show_message(warning, "Product not found!", false, 1, 2);
                        printf("Do you want to try again [y/n]? ");

                        fgets(buffer, sizeof(buffer), stdin);
                        sscanf(buffer, " %c", &choice);

                        if (choice != 'y' && choice != 'Y')
                        {
                            free(existing_products);
                            free(selling_products);
                            return;
                        }
                    }

                    if (product_exists && !available_for_sale)
                    {
                        show_message(warning, "This product is not available for sale!", false, 1, 2);
                        printf("Do you want to try again [y/n]? ");
                        fgets(buffer, sizeof(buffer), stdin);
                        sscanf(buffer, " %c", &choice);

                        if (choice != 'y' && choice != 'Y')
                        {
                            free(existing_products);
                            free(selling_products);
                            return;
                        }
                    }

                    if (product_exists && available_for_sale)
                    {
                        // get quantity
                        printf("\nEnter quantity    : ");
                        fgets(buffer, sizeof(buffer), stdin);
                        if (!sscanf(buffer, "%d", &quantity))
                        {
                            show_message(warning, "Invalid quantity!", false, 1, 2);
                            printf("Do you want to try again [y/n]? ");

                            fgets(buffer, sizeof(buffer), stdin);
                            sscanf(buffer, " %c", &choice);

                            if (choice != 'y' && choice != 'Y')
                            {
                                free(existing_products);
                                free(selling_products);
                                return;
                            }
                        }

                        // check quantity
                        valid_quantity = false;
                        for (i = 0; i < existing_product_count; i++)
                        {
                            if (existing_products[i].id == id)
                            {
                                valid_quantity = (quantity <= existing_products[i].quantity) ? true : false;
                                if (!valid_quantity)
                                {
                                    if (existing_products[i].quantity == 1)
                                    {
                                        printf("\nSorry, only %d %s is left.", existing_products[i].quantity, existing_products[i].name);
                                    }
                                    else
                                    {
                                        printf("\nSorry, only %d %s are left.", existing_products[i].quantity, existing_products[i].name);
                                    }
                                }
                                break;
                            }
                        }

                        if (!valid_quantity)
                        {
                            printf("\n\nDo you want to try again [y/n]? ");
                            fgets(buffer, sizeof(buffer), stdin);
                            sscanf(buffer, " %c", &choice);

                            if (choice != 'y' && choice != 'Y')
                            {
                                free(existing_products);
                                free(selling_products);
                                return;
                            }
                        }
                        else
                        {
                            // add new product to basket
                            for (i = 0; i < existing_product_count; i++)
                            {
                                if (existing_products[i].id == id)
                                {
                                    selling_products[selling_product_count] = existing_products[i];
                                    (selling_products + selling_product_count)->quantity = quantity;
                                    break;
                                }
                            }

                            selling_product_count++;

                            // confirm the sale with the user
                            printf("\nDo you want to sell another product [y/n]? ");
                            fgets(buffer, sizeof(buffer), stdin);
                            sscanf(buffer, " %c", &choice);

                            if (choice != 'y' && choice != 'Y')
                            {
                                break;
                            }
                            else
                            {
                                Product *tmp = realloc(selling_products, (selling_product_count + 1) * sizeof(Product));

                                if (!tmp)
                                {
                                    show_message(failure, "An error occurred!", true, 1, 2);
                                    getchar();
                                    return;
                                }

                                selling_products = tmp;
                            }
                        }
                    }
                }
            }
        }
    }

    // show products
    if (selling_product_count == 0)
    {
        return;
    }

    // calculate gross amount
    sales.gross_amount = 0;
    for (i = 0; i < selling_product_count; i++)
    {
        sales.gross_amount += selling_products[i].price * selling_products[i].quantity;
    }

    common_header();
    printf("PRODUCT LIST\n");

    view_product_list(selling_product_count, selling_products);

    printf("\n%31s %-18s %.2f", " ", "Gross Amount", sales.gross_amount);
    draw_separator(true, true);

    printf("\nDo you want to proceed to checkout [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Sales cancelled!", true, 1, 2);
        free(existing_products);
        free(selling_products);
        getchar();
        return;
    }

    // get discount
    while (1)
    {
        printf("\nEnter discount (%%) to offer : ");
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%f", &sales.discount))
        {
            break;
        }
        else
        {
            show_message(warning, "Invalid discount!", true, 1, 2);
        }
    }

    sales.net_amount = sales.gross_amount - (sales.discount / 100) * sales.gross_amount; // calculate net amount

    draw_separator(true, false);
    printf("\n%31s %-18s %.2f", " ", "Gross Amount", sales.gross_amount);
    printf("\n%31s %-18s %.2f%%", " ", "Discount", sales.discount);
    printf("\n%31s %-18s %.2f", " ", "Net Amount", sales.net_amount);
    draw_separator(true, true);

    // get tender
    while (1)
    {
        printf("\nEnter tender amount : ");
        fgets(buffer, sizeof(buffer), stdin);
        if (!sscanf(buffer, "%f", &sales.tender))
        {
            show_message(warning, "Invalid amount!", false, 1, 2);
        }
        else
        {
            if (sales.tender < sales.net_amount)
            {
                show_message(warning, "Insufficient amount!", false, 1, 2);
            }
            else
            {
                break;
            }
        }
    }

    sales.change = sales.tender - sales.net_amount; // calculate change

    sales.date_time = get_current_datetime(); // current current date & time

    sales.sales_id = generate_sales_id(); // generate sales id

    sales.employee_id = employee_id; // assign employee id

    // assign sales id to each product
    for (i = 0; i < selling_product_count; i++)
    {
        selling_products[i].sales_id = sales.sales_id;
    }

    get_customer_details(&customer); // get customer details
    customer.sales_id = sales.sales_id;

    // show invoice
    common_header();
    generate_invoice(sales, customer, selling_product_count, selling_products); // generate invoice

    sales_status = true;

    while (sales_status)
    {
        // sold products
        fp_write = fopen("sold_products.txt", "ab");

        if (!fp_write)
        {
            file_status = false;
            break;
        }

        file_status = fwrite(selling_products, sizeof(Product), selling_product_count, fp_write);

        fclose(fp_write);

        if (!file_status)
        {
            break;
        }

        // update inventory :: products
        fp_read = fopen("products.txt", "rb");
        fp_write = fopen("new_products.txt", "wb");

        if (!fp_read || !fp_write)
        {
            file_status = false;
            break;
        }

        for (i = 0; i < existing_product_count; i++)
        {
            is_selling_product = false;

            // check if the product is to be sold
            for (j = 0; j < selling_product_count; j++)
            {
                if (existing_products[i].id == selling_products[j].id)
                {
                    is_selling_product = true;
                    selling_products[j].quantity = existing_products[i].quantity - selling_products[j].quantity;
                    fwrite(&selling_products[j], sizeof(Product), 1, fp_write);
                    break;
                }
            }

            if (!is_selling_product)
            {
                fwrite(&existing_products[i], sizeof(Product), 1, fp_write);
            }
        }

        fclose(fp_read);
        fclose(fp_write);

        // delete files
        if (remove("products.txt") != 0)
        {
            file_status = false;
        }
        else
        {
            if (rename("new_products.txt", "products.txt") != 0)
            {
                file_status = false;
            }
        }

        // customer
        file_status = add_customer(customer);

        if (!file_status)
        {
            break;
        }

        // sales log
        fp_write = fopen("sales_log.txt", "ab");
        file_status = fwrite(&sales, sizeof(Sales), 1, fp_write);

        fclose(fp_write);

        break;
    }

    // cloce file pointers
    if (fp_read)
    {
        fclose(fp_read);
    }

    if (fp_write)
    {
        fclose(fp_write);
    }

    // free the pointers
    free(existing_products);
    free(selling_products);

    if (!file_status)
    {
        show_message(failure, "Sales couldn't be completed!", true, 2, 2);
    }
    else
    {
        show_message(success, "Sales successful!", true, 2, 2);
    }

    getchar();
}

#endif