#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <conio.h>
#include <string.h>

// user define header files
#include "date_time.h"

#ifndef INVENTORY_H
#define INVENTORY_H

// variables
static char buffer[50];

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
    int sales_id;
    float gross_amount, discount, net_amount, tender, change;
    DateTime date_time;
} Sales;

// functions
void add_product();                  // add new product
void get_product_details(Product *); // get product details
int generate_product_id();           // generate product id
void update_product();               // update product
void restock_product();              // restock product

void search_product(); // search product

bool fetch_product_details(int, Product *); // fetch product details
int fetch_available_products(Product **);   // fetch available products
int fetch_products(Product **);             // fetch products

void view_product_details(bool, Product *); // view product details
void view_products(bool);                   // view all products

void remove_product(); // remove product

// sales management
void show_all_sales();           // show all sales
void search_sales_by_id();       // search sales
void view_todays_sales_report(); // view today's sales report

void sell_product();                    // sell product
void view_product_list(int, Product *); // view product list
void draw_separator(bool, bool);        // separator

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

        get_product_details(&product);

        product.sales_id = 0;

        common_header();

        printf("PRODUCT DETAILS\n\n");
        view_product_details(true, &product);

        printf("Are you sure you want to add this product [y/n]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            printf("\nProduct addition cancelled. Press any key to continue.");
            getch();
            return;
        }

        product.is_available = true;
        product.id = generate_product_id(); // generate random product id

        fp = fopen("products.txt", "ab");

        if (!fp)
        {
            printf("\nProduct couldn't be added. Press any key to continue.");
            getch();
            return;
        }

        if (fwrite(&product, sizeof(Product), 1, fp))
        {
            printf("\nProduct added successfully.");
        }
        else
        {
            printf("\nProduct couldn't be added. Press any key to continue.");
            getch();
            return;
        }
        fclose(fp);

        // ask use if they want to add another product
        printf("\n\nDo you want to add another product [y/n]? ");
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

    printf("Name      : ");
    fgets(ptr->name, sizeof(ptr->name), stdin);
    ptr->name[strcspn(ptr->name, "\n")] = '\0';

    do
    {
        valid = false;
        printf("\nPrice     : ");

        if (fgets(buffer, sizeof(buffer), stdin))
        {
            if (sscanf(buffer, "%f", &ptr->price) == 1)
            {
                valid = true;
            }
            else
            {
                printf("\nInvalid product price !\n");
            }
        }
    } while (!valid);

    do
    {
        valid = false;
        printf("\nQuantity  : ");
        if (fgets(buffer, sizeof(buffer), stdin))
        {
            if (sscanf(buffer, "%d", &ptr->quantity) == 1)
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
    FILE *fp;

    long file_size;
    int product_count;

    fp = fopen("products.txt", "rb");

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

    product_count = (size_t)file_size / sizeof(Product);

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

    printf("Enter the product ID to update : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (sscanf(buffer, "%d", &product_id) != 1)
    {
        printf("\nInvalid product ID. Enter any key to continue.");
        getch();
        return;
    }

    product_found = fetch_product_details(product_id, &update_product); // search product

    if (!product_found)
    {
        printf("\nNo product found with this ID. Press any key to continue.");
        getch();
        return;
    }

    // show product details
    common_header();
    printf("PRODUCT DETAILS\n\n");
    view_product_details(false, &update_product);

    // get new details
    printf("GETTING NEW DETAILS\n\n");
    get_product_details(&update_product);

    // show new details
    common_header();
    printf("PRODUCT'S UPDATED DETAILS\n\n");
    view_product_details(false, &update_product);

    printf("Are you sure you want to update this product [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, " %c", &choice))
    {
        printf("\nInvalid choice. Press any key to continue..");
        getch();
        return;
    }

    // update product
    fp_read = fopen("products.txt", "rb");
    fp_write = fopen("updated_products.txt", "wb");

    if (!fp_read || !fp_write)
    {
        printf("\nAn error occurred. Press any key to continue.");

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

        updated ? printf("\nProduct updated successfully. Press any key to continue.") : printf("\nCouldn't update product details. Press any key to continue.");
    }

    getch();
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

    printf("Enter product ID : ");

    // get product details
    fgets(buffer, sizeof(buffer), stdin); // get product id
    if (sscanf(buffer, "%d", &id) != 1)
    {
        printf("\nInvalid product ID.");
        getch();
        return;
    }

    product_found = fetch_product_details(id, &product); // search for product

    if (!product_found)
    {
        printf("\nProduct not found with this ID. Press any key to continue.");
        getch();
        return;
    }

    // show product details
    common_header();

    printf("PRODUCT DETAILS\n\n");
    view_product_details(false, &product);

    // get how much quantity to be added to stock
    printf("How much do you want to add? ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &quantity))
    {
        printf("\nInvalid quantity. Press any key to continue.");
        getch();
        return;
    }

    // stock must be greater than 0
    if (quantity <= 0)
    {
        printf("\nInvalid product quantity. Press any key to continue");
        getch();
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

        printf("\nAn error occurred!");
        getch();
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

    updated ? printf("\nStock updated successfully. Press any key to continue.") : printf("\nCouldn't update stock. Press any key to continue.");

    getch();
}

// search product
void search_product()
{
    int id;
    bool product_found = false;

    Product product;

    common_header();

    printf("Enter the product ID : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (sscanf(buffer, "%d", &id) != 1)
    {
        printf("\nInvalid product ID. Press any key to continue.");
        getch();
        return;
    }

    product_found = fetch_product_details(id, &product);

    if (!product_found)
    {
        printf("\nCouldn't find the product with the ID : %d. Press any key to continue.", id);
    }
    else
    {
        common_header();
        printf("PRODUCT DETAILS\n\n");

        view_product_details(false, &product);

        printf("Press any key to continue.");
    }

    getch();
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

    FILE *fp = fopen("products.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    rewind(fp);

    product_count = (size_t)file_size / sizeof(Product);

    Product *temp = malloc(product_count * sizeof(Product));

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
    if (!isNew)
    {
        printf("ID        : %d\n\n", pro->id);
    }
    printf("Name      : %s\n\n", pro->name);
    printf("Price     : %.2f\n\n", pro->price);
    printf("Quantity  : %d\n\n", pro->quantity);
    printf("Available : %s\n\n", pro->is_available ? "Yes" : "No");
}

// view all products
void view_products(bool all)
{
    Product *products;
    int i, product_count = 0;

    common_header();

    product_count = all ? fetch_products(&products) : fetch_available_products(&products);

    if (product_count == 0)
    {
        printf("No product has been added yet. Press any key to continue.");
        getch();
        return;
    }

    if (all)
    {
        printf("%-8s %-24s %-11s %-9s %s\n", "ID", "Name", "Price", "Qty.", "Is Available");
    }
    else
    {
        printf("%-8s %-24s %-11s %s\n", "ID", "Name", "Price", "Qty.");
    }

    for (i = 0; i < product_count; i++)
    {
        if (all)
        {
            printf("%-8d %-24s %-11.2f %-9d %s\n", products[i].id, products[i].name, products[i].price, products[i].quantity, products[i].is_available ? "Yes" : "No");
        }
        else
        {
            printf("%-8d %-24s %-11.2f %d\n", products[i].id, products[i].name, products[i].price, products[i].quantity);
        }
    }

    printf("\nPress any key to continue.");

    free(products);

    getch();
}

// remove product
void remove_product()
{
    FILE *fp_read, *fp_write;
    Product product;

    int product_id;
    char choice;
    bool product_found, removed = false;

    common_header();

    printf("Enter the product ID to remove : ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%d", &product_id) != 1)
    {
        printf("\nInvalid product ID. Enter any key to continue.");
        getch();
        return;
    }

    // search product
    product_found = fetch_product_details(product_id, &product);

    if (!product_found)
    {
        printf("\nNo product found with this ID. Press any key to continue.");
        getch();
        return;
    }

    common_header();

    printf("PRODUCT DETAILS\n\n");

    view_product_details(false, &product);

    printf("Are you sure you want to remove this product [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nProduct removal cancelled. Press any key to continue.");
        getch();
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

    removed ? printf("\nProduct removed successfully. Press any key to continue.") : printf("\nProduct couldn't be removed. Press any key to continue.");

    getch();
}

// show all sales
void show_all_sales()
{
    int i = 0;
    float total;

    Product product;

    FILE *fp = fopen("sales.txt", "rb");

    common_header();

    if (!fp)
    {
        printf("No sales report found. Press any key to continue.");
        getch();
        return;
    }

    printf("%-6s %-8s %-24s %-8s %-5s %s\n", "S.N.", "ID", "Name", "Price", "Qty.", "Total");
    while (fread(&product, sizeof(Product), 1, fp))
    {
        total = product.price * product.quantity;
        printf("%-6d %-8d %-24s %-8.2f %-5d %.2f", ++i, product.id, product.name, product.price, product.quantity, total);
    }

    fclose(fp);

    printf("\n\nEnter any key to continue.");

    getch();
}

// search search report
void search_sales_by_id()
{
    common_header();

    printf("Search sales report!");

    getch();
}

// today's sales report
void view_todays_sales_report()
{
    common_header();
    printf("TODAY'S SALES REPORT");
    getch();
}

// sell product
void sell_product()
{
    char choice;
    bool product_exists, available_for_sale, valid_quantity, sales_status = false;
    int i, j, id, quantity, existing_product_count, selling_product_count = 0;

    FILE *fp_read, *fp_write;
    Product *existing_products, *selling_products;
    Sales sales;

    common_header();
    printf("SELL PRODUCT\n\n");

    existing_product_count = fetch_available_products(&existing_products);

    if (existing_product_count == 0)
    {
        printf("No product has been added yet. Press any key to continue.");
        getch();
        return;
    }

    selling_products = malloc((selling_product_count + 1) * sizeof(Product));

    while (1)
    {
        common_header();
        printf("%-8s %-24s %-9s\n", "ID", "Item", "Qty.");

        for (i = 0; i < existing_product_count; i++)
        {
            printf("%-8d %-24s %-9d\n", existing_products[i].id, existing_products[i].name, existing_products[i].quantity);
        }

        // get product id
        printf("\nEnter product ID to sell : ");
        fgets(buffer, sizeof(buffer), stdin);

        if (!sscanf(buffer, "%d", &id))
        {
            printf("\nInvalid ID!\n\nDo you want to try again [y/n]? ");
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
                printf("\nProduct not found!\n\nDo you want to try again [y/n]? ");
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
                printf("\nThis product is not available for sale.\n\nDo you want to try again [y/n]? ");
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
                printf("\nEnter quantity    : ");
                fgets(buffer, sizeof(buffer), stdin);

                if (!sscanf(buffer, "%d", &quantity))
                {
                    printf("\nInvalid quantity!\n\nDo you want to try again [y/n]? ");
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
                            printf("\nSorry, only %d %s left.", existing_products[i].quantity, existing_products[i].name);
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
                            // selling_products[i] = existing_products[i];
                            // (selling_products + i)->quantity = quantity;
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
                            perror("\nError occurred!");
                            printf("\nAn error occurred. Press any key to continue.");
                            getch();
                            return;
                        }

                        selling_products = tmp;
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

    view_product_list(selling_product_count, selling_products);

    printf("\n%48s   %.2f", "Gross Amount", sales.gross_amount);
    draw_separator(true, true);

    printf("\nDo you want to proceed to checkout [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nSales cancelled. Press any key to contnue.");
        free(existing_products);
        free(selling_products);
        getch();
        return;
    }

    // temporary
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
            printf("\nInvalid discount. Press any key to try again.\n");
        }
    }

    // calculate net amount
    sales.net_amount = sales.gross_amount - (sales.discount / 100) * sales.gross_amount;

    draw_separator(true, false);
    printf("\n%48s   %.2f", "Gross Amount", sales.gross_amount);
    printf("\n%48s   %.2f%%", "Discount", sales.discount);
    printf("\n%48s   %.2f", "Net Amount", sales.net_amount);
    draw_separator(true, true);

    // get tender
    while (1)
    {
        printf("\nEnter tender amount : ");
        fgets(buffer, sizeof(buffer), stdin);
        if (!sscanf(buffer, "%f", &sales.tender))
        {
            printf("\nInvalid amount!\n");
        }
        else
        {
            if (sales.tender < sales.net_amount)
            {
                printf("\nInsufficient amount!\n");
            }
            else
            {
                break;
            }
        }
    }

    // calculate change
    sales.change = sales.tender - sales.net_amount;

    // get current date time
    DateTime date_time = get_current_datetime();

    // get unique sales id

    // assign sales id to each product

    // get customer details

    view_product_list(selling_product_count, selling_products);
    printf("\n\n%50s %.2f", "Gross Amount      ", sales.gross_amount);
    printf("\n\n%50s %.2f%%", "Discount          ", sales.discount);
    printf("\n\n%50s %.2f", "Net Amount        ", sales.net_amount);
    printf("\n\n%50s %.2f", "Tender            ", sales.tender);
    printf("\n\n%50s %.2f\n", "Change            ", sales.change);
    draw_separator(true, false);
    printf("\nDate Time : %d-%d-%d, %d:%d:%d", date_time.year, date_time.month, date_time.day, date_time.hour, date_time.minuter, date_time.second);
    draw_separator(true, false);

    getch();

    return;

    // update sales log
    fp_write = fopen("sales.txt", "ab");

    if (!fwrite(selling_products, sizeof(Product), selling_product_count, fp_write))
    {
        fclose(fp_write);
        printf("\nAn error occurred. Press any key to continue.");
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
                sales_status = true;
            }
        }
        else
        {
            remove("new_products.txt");
        }

        sales_status ? printf("\nSales completed. Press any key to continue.") : printf("\nAn error occurred. Press any key to continue.");

        // generate bill
    }

    free(existing_products);
    free(selling_products);
    getch();
}

// view product list
void view_product_list(int product_count, Product *products)
{
    int i;
    float amt;

    common_header();

    draw_separator(true, true);
    printf("%-6s %-24s %-10s %-7s %s\n", "S.N.", "Item", "Rate", "Qty.", "Amount");
    draw_separator(false, true);

    for (i = 0; i < product_count; i++)
    {
        amt = products[i].price * products[i].quantity;
        printf("%-6d %-24s %-10.2f %-7d %.2f\n", i + 1, products[i].name, products[i].price, products[i].quantity, amt);
    }
    draw_separator(false, false);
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

#endif