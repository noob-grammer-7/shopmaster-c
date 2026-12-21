#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"
#include "common.h"
#include "customer.h"
#include "shop.h"
#include "date_time.h"

// add product
void add_product()
{
    FILE *fp;
    Product product = {0}; // no leftover memory is written to the file

    char choice;
    bool add_more_product = true, saved;

    do
    {
        common_header();
        printf("ADD NEW PRODUCT\n\n");

        get_product_details(&product); // get product details

        // assigning default values
        product.sales_id = 0;
        product.is_available = true;

        common_header();
        printf("PRODUCT DETAILS\n\n");
        view_product_details(true, &product); // view product details

        printf("Are you sure you want to add this product [y/n]? ");
        choice = '\0';
        read_line(buffer, sizeof(buffer));
        sscanf(buffer, " %c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            show_message(warning, "Product addition cancelled!", true, 1, 2);
            wait_for_enter();
            return;
        }

        product.id = generate_product_id(); // generate product id

        fp = fopen(PRODUCTS_FILE, "ab");

        if (!fp)
        {
            show_message(failure, "Product couldn't be added!", true, 1, 2);
            wait_for_enter();
            return;
        }

        saved = fwrite(&product, sizeof(Product), 1, fp) == 1;
        saved = fclose(fp) == 0 && saved;

        if (saved)
        {
            show_message(success, "Product added successfully.", false, 1, 2);
        }
        else
        {
            show_message(failure, "Product couldn't be added!", true, 1, 2);
            wait_for_enter();
            return;
        }

        // ask user if they want to add another product
        printf("\nDo you want to add another product [y/n]? ");
        choice = '\0';
        read_line(buffer, sizeof(buffer));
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
    // get name
    do
    {
        printf("Name      : ");
        read_line(ptr->name, sizeof(ptr->name));
        strlwr(ptr->name);

        if (ptr->name[0] == '\0')
        {
            show_message(warning, "Product name can't be empty!", false, 0, 2);
        }
    } while (ptr->name[0] == '\0');

    // get price :: must be positive
    while (1)
    {
        printf("\nPrice     : ");

        if (read_decimal(&ptr->price) && round_money(ptr->price) > 0 && ptr->price <= MAX_PRICE)
        {
            ptr->price = round_money(ptr->price);
            break;
        }

        show_message(warning, "Invalid product price!", false, 1, 0);
        printf(" It must be from 0.01 to %d.\n", MAX_PRICE);
    }

    // get quantity :: can't be negative
    while (1)
    {
        printf("\nQuantity  : ");

        if (read_int(&ptr->quantity) && ptr->quantity >= 0 && ptr->quantity <= MAX_QUANTITY)
        {
            break;
        }

        show_message(warning, "Invalid product quantity!", false, 1, 0);
        printf(" It must be a whole number from 0 to %d.\n", MAX_QUANTITY);
    }

    common_new_line(1);
}

// generate product id
int generate_product_id()
{
    int max_id = 0;

    Product product;

    FILE *fp = fopen(PRODUCTS_FILE, "rb");

    if (!fp)
    {
        return 1;
    }

    while (fread(&product, sizeof(Product), 1, fp))
    {
        if (product.id > max_id)
        {
            max_id = product.id;
        }
    }

    fclose(fp);

    return max_id + 1;
}

// overwrite every product in the inventory file whose id matches one of items
bool replace_products(const Product *items, int item_count)
{
    int i;
    bool write_ok = true;

    Product product;

    FILE *fp_read = fopen(PRODUCTS_FILE, "rb");
    FILE *fp_write = fopen(PRODUCTS_TEMP_FILE, "wb");

    if (!fp_read || !fp_write)
    {
        if (fp_read)
        {
            fclose(fp_read);
        }

        if (fp_write)
        {
            fclose(fp_write);
            remove(PRODUCTS_TEMP_FILE);
        }

        return false;
    }

    while (write_ok && fread(&product, sizeof(Product), 1, fp_read))
    {
        for (i = 0; i < item_count; i++)
        {
            if (items[i].id == product.id)
            {
                product = items[i];
                break;
            }
        }

        write_ok = fwrite(&product, sizeof(Product), 1, fp_write) == 1;
    }

    fclose(fp_read);

    if (fclose(fp_write) != 0 || !write_ok)
    {
        remove(PRODUCTS_TEMP_FILE);
        return false;
    }

    return replace_file(PRODUCTS_TEMP_FILE, PRODUCTS_FILE); // swap the new file in
}

// update product
void update_product()
{
    Product product;

    int product_id;

    common_header();

    printf("UPDATE PRODUCT DETAILS\n\n");

    // get product details
    printf("Enter the product ID to update : ");

    if (!read_int(&product_id))
    {
        show_message(warning, "Invalid product ID.", true, 1, 2);
        wait_for_enter();
        return;
    }

    if (!fetch_product_details(product_id, &product)) // search product
    {
        show_message(warning, "No product found with this ID!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // show product details
    common_header();
    printf("PRODUCT DETAILS\n\n");
    view_product_details(false, &product); // view product details

    // get new details
    printf("GETTING NEW DETAILS\n\n");
    get_product_details(&product); // get product details (id, availability and sales id are kept)

    // show new details
    common_header();
    printf("PRODUCT'S UPDATED DETAILS\n\n");
    view_product_details(false, &product); // view product's new details

    if (!confirm("Are you sure you want to update this product"))
    {
        show_message(warning, "Product updation cancelled!", true, 1, 2);
    }
    else if (replace_products(&product, 1))
    {
        show_message(success, "Product updated successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Couldn't update product details!", true, 1, 2);
    }

    wait_for_enter();
}

// restock product
void restock_product()
{
    int id, quantity;

    Product product;

    common_header();
    printf("RESTOCK PRODUCT\n\n");

    // get product details
    printf("Enter product ID : ");

    if (!read_int(&id))
    {
        show_message(failure, "Invalid product ID.", true, 1, 2);
        wait_for_enter();
        return;
    }

    if (!fetch_product_details(id, &product)) // search for product
    {
        show_message(warning, "Product not found with this ID.", true, 1, 2);
        wait_for_enter();
        return;
    }

    if (!product.is_available)
    {
        show_message(warning, "This product has been removed and can't be restocked!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // show product details
    common_header();
    printf("PRODUCT DETAILS\n\n");

    view_product_details(false, &product); // view product details

    // get how much quantity to be added to stock :: must be greater than 0
    printf("How much do you want to add? ");

    if (!read_int(&quantity) || quantity <= 0)
    {
        show_message(warning, "Invalid quantity! It must be a whole number greater than 0.", true, 1, 2);
        wait_for_enter();
        return;
    }

    if (quantity > MAX_QUANTITY - product.quantity)
    {
        show_message(warning, "That is more stock than a product can have!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // proceed updating stock
    product.quantity += quantity;

    if (replace_products(&product, 1))
    {
        show_message(success, "Stock updated successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Couldn't update stock!", true, 1, 2);
    }

    wait_for_enter();
}

// show sold products
void show_sold_products()
{
    int product_count = 0;

    Product product;

    FILE *fp = fopen(SOLD_PRODUCTS_FILE, "rb");

    common_header();

    printf("SOLD PRODUCTS\n\n");

    if (!fp)
    {
        show_message(info, "No record found!", true, 0, 2);
        wait_for_enter();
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

    wait_for_enter();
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

        choice = read_menu_choice();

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
            wait_for_enter();
        }
    }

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
    
    if (!read_int(&id))
    {
        show_message(warning, "Invalid product ID!", true, 1, 2);
        wait_for_enter();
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

    wait_for_enter();
}

// search product
void search_product_by_name()
{
    int i, count = 0, product_count;
    char name[30];
    bool product_found = false;

    Product *products = NULL;

    common_header();

    printf("SEARCH PRODUCT BY NAME\n\n");

    // fetch all products
    product_count = fetch_products(&products);

    if (product_count == 0)
    {
        show_message(info, "No product has been added yet!", true, 0, 2);
        wait_for_enter();
        return;
    }

    // get product name
    printf("Enter the product name : ");
    read_line(name, sizeof(name));

    strlwr(name); // convert string into lowercase

    if (name[0] == '\0')
    {
        show_message(warning, "Product name can't be empty!", true, 1, 2);
        free(products);
        wait_for_enter();
        return;
    }

    common_header();

    printf("Searching for %s.\n\n", name);

    printf("----------------------------------------------------------------------------------------\n");
    printf("%-8s %-8s %-24s %-9s %-7s %-13s %s\n", "S.N.", "ID", "Name", "Price", "Qty.", "Total Price", "Is Available");
    printf("----------------------------------------------------------------------------------------\n");

    // search product
    for (i = 0; i < product_count; i++)
    {
        if (strstr(strlwr(products[i].name), name)) // partial match, e.g. "rice" finds "basmati rice"
        {
            product_found = true;
            get_word_case(products[i].name);
            printf("%-8d %-8d %-24s %-9.2f %-7d %-13.2f %s\n", ++count, products[i].id, products[i].name, products[i].price, products[i].quantity, products[i].price * products[i].quantity, products[i].is_available ? "Yes" : "No");
        }
    }

    printf("----------------------------------------------------------------------------------------\n");

    if (!product_found)
    {
        show_message(warning, "Couldn't find the product!", true, 1, 2);
    }
    else
    {
        printf("\nPress enter key to continue.");
    }

    free(products);

    wait_for_enter();
}

// fetch product details
bool fetch_product_details(int id, Product *product)
{
    bool product_found = false;

    Product existing_product;

    FILE *fp = fopen(PRODUCTS_FILE, "rb");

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

    FILE *fp = fopen(PRODUCTS_FILE, "rb");

    *products = NULL;

    if (!fp)
    {
        return 0;
    }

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
    int product_count;

    Product *temp;

    FILE *fp = fopen(PRODUCTS_FILE, "rb");

    *products = NULL;

    if (!fp)
    {
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    rewind(fp);

    product_count = file_size > 0 ? (int)(file_size / (long)sizeof(Product)) : 0;

    if (product_count == 0)
    {
        fclose(fp);
        return 0;
    }

    temp = malloc(product_count * sizeof(Product));

    if (!temp)
    {
        fclose(fp);
        return 0;
    }

    product_count = (int)fread(temp, sizeof(Product), product_count, fp);

    fclose(fp);

    if (product_count == 0)
    {
        free(temp);
        return 0;
    }

    *products = temp;

    return product_count;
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

    double total = 0.0;

    Product *products;

    common_header();

    all ? printf("ALL PRODUCTS\n\n") : printf("AVAILABLE PRODUCTS\n\n");

    product_count = all ? fetch_products(&products) : fetch_available_products(&products); // fetch products

    if (product_count == 0)
    {
        show_message(info, "No product has been added yet!", true, 0, 2);
        wait_for_enter();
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

    wait_for_enter();
}

// view out of stock products
void view_out_of_stock_products()
{
    Product product;
    FILE *fp;

    int product_count = 0, out_of_stock_count = 0;

    common_header();

    printf("OUT OF STOCK PRODUCTS\n\n");

    fp = fopen(PRODUCTS_FILE, "rb");

    if (!fp)
    {
        show_message(info, "No product found!", true, 0, 2);
        wait_for_enter();
        return;
    }

    // header
    printf("-------------------------------------------------------\n");
    printf("%-7s %-8s %-27s %9s\n", "S.N.", "ID", "Name", "Price");
    printf("-------------------------------------------------------\n");

    while (fread(&product, sizeof(Product), 1, fp))
    {
        product_count++;

        if (product.is_available && product.quantity <= 0) // removed products aren't "out of stock"
        {
            out_of_stock_count++;
            get_word_case(product.name);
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
            show_message(success, "All the products are in stock!", true, 1, 2);
        }
        else
        {
            printf("-------------------------------------------------------\n\n");
            printf("Press enter key to continue.");
        }
    }

    wait_for_enter();
}

// remove product :: the product is kept on file (old invoices refer to it) but marked unavailable
void remove_product()
{
    int product_id;

    Product product;

    common_header();

    printf("REMOVE PRODUCT\n\n");

    // get product id
    printf("Enter the product ID to remove : ");

    if (!read_int(&product_id))
    {
        show_message(warning, "Invalid product ID!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // search product
    if (!fetch_product_details(product_id, &product)) // fetch product details
    {
        show_message(warning, "No product found with this ID!", true, 1, 2);
        wait_for_enter();
        return;
    }

    if (!product.is_available)
    {
        show_message(info, "This product has already been removed!", true, 1, 2);
        wait_for_enter();
        return;
    }

    common_header();
    printf("PRODUCT DETAILS\n\n");

    view_product_details(false, &product); // view product details

    if (!confirm("Are you sure you want to remove this product"))
    {
        show_message(info, "Product removal cancelled!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // proceed product removal
    product.is_available = false;

    if (replace_products(&product, 1))
    {
        show_message(success, "Product removed successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Product couldn't be removed!", true, 1, 2);
    }

    wait_for_enter();
}

// generate sales id
int generate_sales_id()
{
    int max_sales_id = 0;

    Sales sales;
    Product product;

    FILE *fp = fopen(SALES_FILE, "rb");

    if (fp)
    {
        while (fread(&sales, sizeof(Sales), 1, fp))
        {
            if (sales.sales_id > max_sales_id)
            {
                max_sales_id = sales.sales_id;
            }
        }

        fclose(fp);
    }

    // a sale that failed half way can leave sold products behind; never reuse its id
    fp = fopen(SOLD_PRODUCTS_FILE, "rb");

    if (fp)
    {
        while (fread(&product, sizeof(Product), 1, fp))
        {
            if (product.sales_id > max_sales_id)
            {
                max_sales_id = product.sales_id;
            }
        }

        fclose(fp);
    }

    return max_sales_id + 1;
}

// show all sales
void show_all_sales()
{
    double total_gross = 0.0, total_net = 0.0;
    int i, sales_count;

    Sales *sales = NULL;

    sales_count = fetch_all_sales_report(&sales);

    common_header();

    printf("ALL SALES\n\n");

    if (sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 0, 2);
        wait_for_enter();
        return;
    }

    show_sales_report_header(); // header

    for (i = 0; i < sales_count; i++)
    {
        total_gross += sales[i].gross_amount;
        total_net += sales[i].net_amount;

        print_sales_row(i + 1, &sales[i]);
    }

    show_sales_report_footer(total_gross, total_net); // footer

    free(sales);

    printf("\nPress enter key to continue.");

    wait_for_enter();
}

// header
void show_sales_report_header()
{
    printf("--------------------------------------------------------------------------------------------------------------------\n");
    printf("%-6s %-10s %-12s %13s %12s %10s %13s %10s %10s %10s\n", "S.N.", "Sales ID", "Employee ID", "Date", "Time", "GROSS", "Discount(%)", "NET", "TENDER", "CHANGE");
    printf("--------------------------------------------------------------------------------------------------------------------\n");
}

// one row of a sales report
void print_sales_row(int serial_number, Sales *sales)
{
    char formatted_date[20], formatted_time[15];

    get_formatted_date(sales->date_time, formatted_date);
    get_formatted_time(sales->date_time, formatted_time);

    printf("%-6d %-10d %-12d %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", serial_number, sales->sales_id, sales->employee_id, formatted_date, formatted_time, sales->gross_amount, sales->discount, sales->net_amount, sales->tender, sales->change);
}

// footer
void show_sales_report_footer(double total_gross, double total_net)
{
    printf("--------------------------------------------------------------------------------------------------------------------\n");
    printf("%-57s %10.2f %13s %10.2f\n", "Total", total_gross, "", total_net);
    printf("%-57s %10s %13.2f\n", "Total Discount Given", "", total_gross - total_net);
    printf("--------------------------------------------------------------------------------------------------------------------\n");
}

// fetch all sales report
int fetch_all_sales_report(Sales **reports)
{
    long file_size;
    int sales_count, read_count;

    Sales *temp;

    FILE *fp = fopen(SALES_FILE, "rb");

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

    rewind(fp);

    sales_count = file_size > 0 ? (int)(file_size / (long)sizeof(Sales)) : 0;

    if (sales_count == 0) // empty file
    {
        fclose(fp);
        return 0;
    }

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

    FILE *fp = fopen(SALES_FILE, "rb");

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
    char formatted_date[20];
    double total_gross = 0.0, total_net = 0.0;

    Sales *sales = NULL;
    DateTime today;

    total_sales_count = fetch_all_sales_report(&sales); // fetch all sales

    common_header();

    today = get_current_datetime();                    // get current date
    get_formatted_date(today, formatted_date);         // get formatted date
    printf("TODAY'S SALES :: %s\n\n", formatted_date); // show current date

    if (total_sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 0, 2);
        wait_for_enter();
        return;
    }

    show_sales_report_header(); // sales header

    for (i = 0; i < total_sales_count; i++)
    {
        if (sales[i].date_time.year == today.year && sales[i].date_time.month == today.month && sales[i].date_time.day == today.day)
        {
            total_gross += sales[i].gross_amount;
            total_net += sales[i].net_amount;

            print_sales_row(++sales_count, &sales[i]);
        }
    }

    if (sales_count == 0)
    {
        show_message(info, "No sales made today!", true, 1, 2);
    }
    else
    {
        show_sales_report_footer(total_gross, total_net);
        printf("\nPress enter key to continue.");
    }

    free(sales);

    wait_for_enter();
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

        printf("SEARCH SALES REPORT MENU\n\n");

        for (i = 0; i < 6; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        printf("Your choice [1-6] : ");
        choice = read_menu_choice();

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
            wait_for_enter();
        }
    }
}

// search annual sales repost
void search_annual_sales_report()
{
    int i, year, all_sales_count, sales_count = 0;
    double total_gross = 0.0, total_net = 0.0;

    Sales *all_sales = NULL;

    common_header();

    printf("SEARCH ANNUAL SALES REPORT\n\n");

    printf("Enter year to search :: ");
    
    if (!read_int(&year))
    {
        show_message(warning, "Invalid year!", true, 1, 2);
        wait_for_enter();
        return;
    }

    all_sales_count = fetch_all_sales_report(&all_sales); // fetch all sales

    if (all_sales_count == 0)
    {
        show_message(warning, "No sales report found!", true, 1, 2);
        wait_for_enter();
        return;
    }

    common_header();

    printf("SALES REPORT OF :: %d\n\n", year);

    show_sales_report_header();

    for (i = 0; i < all_sales_count; i++)
    {
        if (all_sales[i].date_time.year == year)
        {
            total_gross += all_sales[i].gross_amount;
            total_net += all_sales[i].net_amount;

            print_sales_row(++sales_count, &all_sales[i]);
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
    wait_for_enter();
}

// search monthly sales report
void search_monthly_sales_report()
{
    int i, year, month, all_sales_count, sales_count = 0;
    double total_gross = 0.0, total_net = 0.0;
    char month_name[10];

    Sales *all_sales = NULL;

    common_header();

    printf("SEARCH MONTHLY SALES REPORT\n\n");

    // get year
    printf("Enter year to search :: ");
    
    if (!read_int(&year))
    {
        show_message(warning, "Invalid year!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // get month
    printf("\nEnter month to search [1-12] :: ");
    
    if (!read_int(&month))
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // check for the valididy of the month
    if (month <= 0 || month > 12)
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        wait_for_enter();
        return;
    }

    all_sales_count = fetch_all_sales_report(&all_sales); // fetch all sales

    if (all_sales_count == 0)
    {
        show_message(warning, "No sales report found!", true, 1, 2);
        wait_for_enter();
        return;
    }

    common_header();

    get_month_name(month, true, month_name); // get month name

    printf("SALES REPORT OF :: %s %d\n\n", month_name, year);

    show_sales_report_header(); // header

    for (i = 0; i < all_sales_count; i++)
    {
        if (all_sales[i].date_time.year == year && all_sales[i].date_time.month == month)
        {
            total_gross += all_sales[i].gross_amount;
            total_net += all_sales[i].net_amount;

            print_sales_row(++sales_count, &all_sales[i]);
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

    wait_for_enter();
}

// search daily sales report
void search_daily_sales_report()
{
    int i, year, month, day, all_sales_count, sales_count = 0;
    double total_gross = 0.0, total_net = 0.0;
    char formatted_date[20];

    DateTime search_date;
    Sales *all_sales = NULL;

    common_header();

    printf("SEARCH DAILY SALES REPORT\n\n");

    // get year
    printf("Enter year to search :: ");
    
    if (!read_int(&year))
    {
        show_message(warning, "Invalid year!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // get month
    printf("\nEnter month to search [1-12] :: ");
    
    if (!read_int(&month))
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // check for the valididy of the month
    if (month <= 0 || month > 12)
    {
        show_message(warning, "Invalid month!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // get day
    printf("\nEnter day to search [1-%d] :: ", days_in_month(year, month));
    
    if (!read_int(&day))
    {
        show_message(warning, "Invalid day!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // check for the validity of the day for that month (leap years included)
    if (day <= 0 || day > days_in_month(year, month))
    {
        show_message(warning, "Invalid day!", true, 1, 2);
        wait_for_enter();
        return;
    }

    all_sales_count = fetch_all_sales_report(&all_sales); // fetch all sales

    if (all_sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 1, 2);
        wait_for_enter();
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
            total_gross += all_sales[i].gross_amount;
            total_net += all_sales[i].net_amount;

            print_sales_row(++sales_count, &all_sales[i]);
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

    wait_for_enter();
}

// search sales id using sales id
void search_sales_by_id()
{
    int i, id, all_sales_count;
    bool sales_record_found = false;
    char currency[5], formatted_date[20], formatted_time[15];

    Sales *all_sales = NULL;

    all_sales_count = fetch_all_sales_report(&all_sales);

    common_header();

    if (all_sales_count == 0)
    {
        show_message(info, "No sales report found!", true, 0, 2);
        wait_for_enter();
        return;
    }

    // get sales ID
    printf("Enter the sales ID : ");
    
    if (!read_int(&id))
    {
        show_message(warning, "Invalid ID!", true, 1, 2);
        free(all_sales);
        wait_for_enter();
        return;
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
            printf("Gross Amount      ::   %s %.2f\n\n", currency, all_sales[i].gross_amount);
            printf("Discount          ::   %.2f%%\n\n", all_sales[i].discount);
            printf("Net Amount        ::   %s %.2f\n\n", currency, all_sales[i].net_amount);
            printf("Tender            ::   %s %.2f\n\n", currency, all_sales[i].tender);
            printf("Change            ::   %s %.2f\n\n", currency, all_sales[i].change);

            printf("Press enter key to continue.");

            break;
        }
    }

    if (!sales_record_found)
    {
        show_message(info, "Couldn't find the sales record!", true, 1, 2);
    }

    free(all_sales);

    wait_for_enter();
}

// search sales by customer name
void search_sales_by_customer_name()
{
    Sales *all_sales = NULL;
    Customer customer, *all_customers = NULL;

    int i, j, all_customer_count, all_sales_count, sales_count = 0;
    char formatted_date[20], formatted_time[15], full_name[61];
    bool first_matches, last_matches;

    // fetch all sales report
    all_sales_count = fetch_all_sales_report(&all_sales);

    // fetch all customer
    all_customer_count = fetch_customers(&all_customers);

    common_header();

    printf("SEARCH SALES REPORT BY CUSTOMER NAME\n\n");

    if (all_sales_count == 0 || all_customer_count == 0)
    {
        show_message(info, all_sales_count == 0 ? "No sales report found!" : "No customer found!", true, 0, 2);
        free(all_sales);
        free(all_customers);
        wait_for_enter();
        return;
    }

    show_message(info, "Leave a name blank to match any.", false, 0, 2);

    printf("Enter first name : ");
    read_line(buffer, sizeof(buffer));
    customer.first[0] = '\0';
    sscanf(buffer, "%29s", customer.first);

    printf("\nEnter last name  : ");
    read_line(buffer, sizeof(buffer));
    customer.last[0] = '\0';
    sscanf(buffer, "%29s", customer.last);

    if (customer.first[0] == '\0' && customer.last[0] == '\0')
    {
        show_message(warning, "Enter at least a first or a last name!", true, 1, 2);
        free(all_sales);
        free(all_customers);
        wait_for_enter();
        return;
    }

    // names are stored in lowercase
    strlwr(customer.first);
    strlwr(customer.last);

    common_header();

    sprintf(full_name, "%s %s", customer.first[0] ? customer.first : "*", customer.last[0] ? customer.last : "*");
    get_word_case(full_name);
    printf("Searching sales reports of %s.\n\n", full_name);

    // header
    printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("%-6s %-10s %-12s %-20s %13s %12s %10s %13s %10s %10s %10s\n", "S.N.", "Sales ID", "Employee ID", "Customer Name", "Date", "Time", "GROSS", "Discount(%)", "NET", "TENDER", "CHANGE");
    printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");

    // every customer row is one sale; match the name, then find its sale
    for (i = 0; i < all_customer_count; i++)
    {
        first_matches = customer.first[0] == '\0' || strcmp(all_customers[i].first, customer.first) == 0;
        last_matches = customer.last[0] == '\0' || strcmp(all_customers[i].last, customer.last) == 0;

        if (!first_matches || !last_matches)
        {
            continue;
        }

        for (j = 0; j < all_sales_count; j++)
        {
            if (all_sales[j].sales_id == all_customers[i].sales_id)
            {
                get_formatted_date(all_sales[j].date_time, formatted_date);
                get_formatted_time(all_sales[j].date_time, formatted_time);

                sprintf(full_name, "%s %s", all_customers[i].first, all_customers[i].last);
                get_word_case(full_name);

                printf("%-6d %-10d %-12d %-20s %13s %12s %10.2f %13.2f %10.2f %10.2f %10.2f\n", ++sales_count, all_sales[j].sales_id, all_sales[j].employee_id, full_name, formatted_date, formatted_time, all_sales[j].gross_amount, all_sales[j].discount, all_sales[j].net_amount, all_sales[j].tender, all_sales[j].change);
                break;
            }
        }
    }

    printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");

    if (sales_count == 0)
    {
        show_message(info, "No sales record found!", true, 1, 2);
    }
    else
    {
        printf("\nPress enter key to continue.");
    }

    free(all_sales);
    free(all_customers);

    wait_for_enter();
}

// view product list
void view_product_list(int product_count, Product *products)
{
    int i;
    double amt;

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
    char formatted_date[20], formatted_time[15];

    if (!fetch_shop_details(&shop)) // get shop details
    {
        memset(&shop, 0, sizeof(Shop));
        strcpy(shop.name, "-");
    }

    // shop details
    get_word_case(shop.name);
    get_word_case(shop.tole_village);
    get_word_case(shop.vdc_municipality);
    get_word_case(shop.district);

    printf("%s\n", shop.name);
    printf("%s, %s - %d, %s\n", shop.tole_village, shop.vdc_municipality, shop.ward, shop.district);
    printf("PAN: %s\n", shop.pan);
    printf("Phone No: %s\n", shop.contact_number);

    // bill details
    get_formatted_date(sales.date_time, formatted_date);
    get_formatted_time(sales.date_time, formatted_time);

    printf("\nBill Number   : %d", sales.sales_id);
    printf("\nDate          : %s %s", formatted_date, formatted_time);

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
    Product *products = NULL;
    Customer customer;

    common_header();

    printf("SEARCH INVOICE\n\n");

    printf("Enter sales ID : ");
    
    if (!read_int(&sales_id))
    {
        show_message(warning, "Invalid ID!", true, 1, 2);
        wait_for_enter();
        return;
    }

    sales_exists = fetch_sales_report(sales_id, &sales); // fetch sales report

    if (!sales_exists)
    {
        show_message(warning, "Couldn't find the invoice!", true, 1, 2);
        wait_for_enter();
        return;
    }

    customer_exists = fetch_customer_by_sales_id(sales_id, &customer); // fetch customer by sales id

    if (!customer_exists)
    {
        show_message(warning, "Couldn't find the customer details!", true, 1, 2);
        wait_for_enter();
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

    free(products);

    wait_for_enter();
}

// fetch sold products by sales id
int fetch_sold_products_by_sales_id(int sales_id, Product **products)
{
    int product_count = 0;

    Product product, *temp = NULL, *grown;

    FILE *fp = fopen(SOLD_PRODUCTS_FILE, "rb");

    *products = NULL;

    if (!fp)
    {
        return 0;
    }

    while (fread(&product, sizeof(product), 1, fp))
    {
        if (product.sales_id == sales_id)
        {
            grown = realloc(temp, (product_count + 1) * sizeof(Product));

            if (!grown)
            {
                free(temp);
                fclose(fp);
                return 0;
            }

            temp = grown;
            temp[product_count++] = product;
        }
    }

    fclose(fp);

    *products = temp;

    return product_count;
}

// find a product by id in a list; returns its index or -1
int find_product_index(int id, Product *products, int product_count)
{
    int i;

    for (i = 0; i < product_count; i++)
    {
        if (products[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// add records to the end of a data file
static bool append_records(const char *path, const void *records, size_t size, size_t count)
{
    bool saved;

    FILE *fp = fopen(path, "ab");

    if (!fp)
    {
        return false;
    }

    saved = fwrite(records, size, count, fp) == count;

    return fclose(fp) == 0 && saved;
}

// save a completed sale :: inventory first, so nothing is recorded if stock can't be updated;
// if a later step fails, the stock is put back
bool save_sale(Sales *sales, Customer *customer, Product *cart, int cart_count)
{
    int i;
    bool saved;

    Product *updates;

    updates = malloc(cart_count * sizeof(Product));

    if (!updates)
    {
        return false;
    }

    // re-read each product so the stock is current, then take the sold quantity off
    for (i = 0; i < cart_count; i++)
    {
        if (!fetch_product_details(cart[i].id, &updates[i]) || !updates[i].is_available || updates[i].quantity < cart[i].quantity)
        {
            free(updates);
            return false;
        }

        updates[i].quantity -= cart[i].quantity;
    }

    if (!replace_products(updates, cart_count))
    {
        free(updates);
        return false;
    }

    // the sales log is last: a sale only counts once it is there
    saved = append_records(SOLD_PRODUCTS_FILE, cart, sizeof(Product), cart_count) &&
            add_customer(*customer) &&
            append_records(SALES_FILE, sales, sizeof(Sales), 1);

    if (!saved)
    {
        for (i = 0; i < cart_count; i++)
        {
            updates[i].quantity += cart[i].quantity;
        }

        replace_products(updates, cart_count);
    }

    free(updates);

    return saved;
}

// sell product
void sell_product(int employee_id)
{
    int i, id, quantity, remaining, index, cart_index, available_count, cart_count = 0;

    Product *available = NULL, *cart = NULL;
    Sales sales = {0}; // no leftover memory is written to the files
    Customer customer = {0};

    common_header();
    printf("SELL PRODUCT\n");

    available_count = fetch_available_products(&available); // fetch available products

    if (available_count == 0)
    {
        show_message(info, "No product has been added yet!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // a cart can't hold more distinct items than there are products
    cart = malloc(available_count * sizeof(Product));

    if (!cart)
    {
        free(available);
        show_message(failure, "An error occurred!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // fill the cart
    while (1)
    {
        common_header();
        printf("SELL PRODUCT\n\n");

        printf("-------------------------------------------------------\n");
        printf("%-8s %-27s %10s %6s\n", "ID", "Item", "Rate", "Stock");
        printf("-------------------------------------------------------\n");

        for (i = 0; i < available_count; i++)
        {
            // stock left after what is already in the cart
            cart_index = find_product_index(available[i].id, cart, cart_count);
            remaining = available[i].quantity - (cart_index >= 0 ? cart[cart_index].quantity : 0);

            get_word_case(available[i].name);
            printf("%-8d %-27s %10.2f %6d\n", available[i].id, available[i].name, available[i].price, remaining);
        }

        printf("-------------------------------------------------------\n");

        if (cart_count > 0)
        {
            printf("Items in cart : %d\n", cart_count);
        }

        // get product id
        printf("\nEnter product ID to sell (0 to finish) : ");

        if (!read_int(&id))
        {
            show_message(warning, "Invalid ID!", false, 1, 2);

            if (!confirm("Do you want to try again"))
            {
                break;
            }
            continue;
        }

        if (id == 0)
        {
            break;
        }

        index = find_product_index(id, available, available_count);

        if (index < 0)
        {
            show_message(warning, "Product not found or not available for sale!", false, 1, 2);

            if (!confirm("Do you want to try again"))
            {
                break;
            }
            continue;
        }

        cart_index = find_product_index(id, cart, cart_count);
        remaining = available[index].quantity - (cart_index >= 0 ? cart[cart_index].quantity : 0);

        if (remaining <= 0)
        {
            show_message(warning, available[index].quantity <= 0 ? "Sorry! this product is out of stock!" : "All the remaining stock of this product is already in the cart!", false, 1, 2);

            if (!confirm("Do you want to try again"))
            {
                break;
            }
            continue;
        }

        // get quantity :: 1 up to what's left
        printf("\nEnter quantity [1-%d] : ", remaining);

        if (!read_int(&quantity) || quantity <= 0 || quantity > remaining)
        {
            printf("\n");
            show_message(warning, "Invalid quantity! ", false, 0, 0);
            printf("Only %d %s %s left.\n\n", remaining, available[index].name, remaining == 1 ? "is" : "are");

            if (!confirm("Do you want to try again"))
            {
                break;
            }
            continue;
        }

        // add to cart, or add to the quantity already in it
        if (cart_index >= 0)
        {
            cart[cart_index].quantity += quantity;
        }
        else
        {
            cart[cart_count] = available[index];
            cart[cart_count].quantity = quantity;
            cart_count++;
        }

        if (!confirm("\nDo you want to sell another product"))
        {
            break;
        }
    }

    free(available);

    if (cart_count == 0)
    {
        free(cart);
        show_message(info, "No product selected. Sales cancelled.", true, 1, 2);
        wait_for_enter();
        return;
    }

    // calculate gross amount
    sales.gross_amount = 0;
    for (i = 0; i < cart_count; i++)
    {
        sales.gross_amount += cart[i].price * cart[i].quantity;
    }
    sales.gross_amount = round_money(sales.gross_amount);

    common_header();
    printf("PRODUCT LIST\n");

    view_product_list(cart_count, cart);

    printf("\n%36s %-13s %9.2f", " ", "Gross Amount", sales.gross_amount);
    draw_separator(true, true);
    common_new_line(1);

    if (!confirm("Do you want to proceed to checkout"))
    {
        free(cart);
        show_message(warning, "Sales cancelled!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // get discount :: 0 - 100 %
    while (1)
    {
        printf("\nEnter discount (%%) to offer [0-100] : ");

        if (read_decimal(&sales.discount) && sales.discount >= 0 && sales.discount <= 100)
        {
            break;
        }

        show_message(warning, "Invalid discount! It must be between 0 and 100.", false, 1, 0);
    }

    sales.net_amount = round_money(sales.gross_amount - (sales.discount / 100) * sales.gross_amount); // calculate net amount

    draw_separator(true, false);
    printf("\n%36s %-13s %9.2f", " ", "Gross Amount", sales.gross_amount);
    printf("\n%36s %-13s %8.2f%%", " ", "Discount", sales.discount);
    printf("\n%36s %-13s %9.2f", " ", "Net Amount", sales.net_amount);
    draw_separator(true, true);

    // get tender :: must cover the net amount
    while (1)
    {
        printf("\nEnter tender amount : ");

        if (!read_decimal(&sales.tender))
        {
            show_message(warning, "Invalid amount!", false, 1, 0);
        }
        else if ((sales.tender = round_money(sales.tender)) < sales.net_amount)
        {
            show_message(warning, "Insufficient amount!", false, 1, 0);
        }
        else
        {
            break;
        }
    }

    sales.change = round_money(sales.tender - sales.net_amount); // calculate change
    sales.date_time = get_current_datetime();       // current date & time
    sales.sales_id = generate_sales_id();           // generate sales id
    sales.employee_id = employee_id;                // assign employee id

    // assign sales id to each product
    for (i = 0; i < cart_count; i++)
    {
        cart[i].sales_id = sales.sales_id;
    }

    get_customer_details(&customer); // get customer details
    customer.sales_id = sales.sales_id;

    if (!save_sale(&sales, &customer, cart, cart_count))
    {
        free(cart);
        show_message(failure, "Sales couldn't be completed! Stock may have changed, please try again.", true, 2, 2);
        wait_for_enter();
        return;
    }

    // show invoice
    common_header();
    generate_invoice(sales, customer, cart_count, cart); // generate invoice

    free(cart);

    show_message(success, "Sales successful!", true, 2, 2);

    wait_for_enter();
}

