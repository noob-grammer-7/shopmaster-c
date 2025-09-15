#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>
#include "structures.c"

// variables
static char buffer[50];

// common functions
void c_clear_screen();
void c_new_line();
void c_header();

void c_search_product();                      // search product
void c_view_products();                       // view products
int c_fetch_products(Product **);             // fetch products
bool c_fetch_product_details(int, Product *); // fetch product details
void c_view_product_details(bool, Product *); // view product details
bool c_fetch_employee(int, Employee *);       // fetch employee

// clear screen
void c_clear_screen()
{
    system("cls");
}

// new line
void c_new_line(int count)
{
    for (int i = 0; i < count; i++)
    {
        printf("\n");
    }
}

// header
void c_header()
{
    c_clear_screen();
    printf("------------------------------------------\n");
    printf("       ShopMaster - Shop Management\n");
    printf("------------------------------------------\n\n");
}

// shoe option
void c_show_option(int num, char title[20])
{
    printf("%-38s [%d]\n\n", title, num);
}

// fetch product details
bool c_fetch_product_details(int id, Product *product)
{
    FILE *fp;
    bool product_found = false;
    Product existing_product;

    fp = fopen("products.txt", "rb");

    if (!fp)
    {
        return false;
    }

    while (fread(&existing_product, sizeof(Product), 1, fp) == 1)
    {
        if (existing_product.id == id)
        {
            product->id = id;
            strcpy(product->name, existing_product.name);
            product->price = existing_product.price;
            product->quantity = existing_product.quantity;
            product_found = true;
            break;
        }
    }
    fclose(fp);

    return product_found;
}

// search product
void c_search_product()
{
    Product product;
    int id;
    bool product_found = false;

    c_header();

    printf("Enter the product ID : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (sscanf(buffer, "%d", &id) != 1)
    {
        printf("\nInvalid product ID. Press any key to go back.");
        getch();
        return;
    }

    product_found = c_fetch_product_details(id, &product);

    if (!product_found)
    {
        printf("\nCouldn't find the product with the ID : %d. Press any key to go back.", id);
    }
    else
    {
        c_header();
        printf("PRODUCT DETAILS\n\n");

        c_view_product_details(false, &product);

        printf("Press any key to continue.");
    }
    getch();
}

// view product details
void c_view_product_details(bool isNew, Product *pro)
{
    if (!isNew)
    {
        printf("ID       : %d\n\n", pro->id);
    }
    printf("Name     : %s\n\n", pro->name);
    printf("Price    : %0.2f\n\n", pro->price);
    printf("Quantity : %d\n\n", pro->quantity);
}

// view all products
void c_view_products()
{
    FILE *fp;
    Product *product;
    int i, product_count = 0;

    c_header();

    fp = fopen("products.txt", "rb");

    if (!fp)
    {
        printf("No product has been added yet. Press any key to go back.");
        getch();
        return;
    }

    // read file
    product = malloc(sizeof(Product));

    if (!product)
    {
        perror("\nAn error occurred!");
        fclose(fp);
        return;
    }

    while (fread(&product[product_count], sizeof(Product), 1, fp) == 1)
    {
        product_count++;

        Product *tmp = realloc(product, (product_count + 1) * sizeof(Product));

        if (!tmp)
        {
            perror("\nAn error occurred!");
            fclose(fp);
            return;
        }

        product = tmp;
    }

    fclose(fp);

    if (product_count == 0)
    {
        printf("No product has been added yet. Press any key to go back.");
    }
    else
    {
        printf("S.N.   ID       Name                     Price       Qty.\n");
        for (i = 0; i < product_count; i++)
        {
            printf("%-6d %-8d %-24s %-11.2f %-9d\n", i + 1, product[i].id, product[i].name, product[i].price, product[i].quantity);
        }

        printf("\nPress any key to go back.");
    }

    getch();
}

// fetch employee
bool c_fetch_employee(int id, Employee *emp)
{
    FILE *fp;
    Employee temp;
    bool employee_found = false;

    fp = fopen("employees.txt", "rb");

    if (!fp)
    {
        return employee_found;
    }

    while (fread(&temp, sizeof(Employee), 1, fp) == 1)
    {
        if (temp.id == id)
        {
            employee_found = true;
            emp->id = id;
            strcpy(emp->first, temp.first);
            strcpy(emp->last, temp.last);
            strcpy(emp->contact_number, temp.contact_number);
            strcpy(emp->username, temp.username);
            strcpy(emp->password, temp.password);
            break;
        }
    }

    fclose(fp);

    return employee_found;
}

// fetch products
int c_fetch_products(Product **products)
{
    int product_count = 0;

    FILE *fp = fopen("products.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    *products = NULL;

    while (1)
    {
        Product *tmp = realloc(*products, (product_count + 1) * sizeof(Product));

        if (!tmp)
        {
            printf("An error occurrect");
            fclose(fp);
            return product_count;
        }

        *products = tmp;

        if (fread(&(*products)[product_count], sizeof(Product), 1, fp) != 1)
        {
            break;
        }

        product_count++;
    }

    fclose(fp);

    return product_count;
}