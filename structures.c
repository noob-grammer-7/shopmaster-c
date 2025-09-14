#include <stdio.h>

// employee
typedef struct
{
    int id;
    char username[30];
    char password[30];
    char contact_number[15];
    struct // name
    {
        char first[10];
        char last[10];
    };
} Employee;

// shop
typedef struct
{
    char name[40], contact_number[15];
    char currency[5];
    struct Shop
    {
        int ward;
        char tole_village[20], vdc_municipality[20], district[20];
    };
} Shop;

// product
typedef struct
{
    int id, quantity;
    char name[30];
    float price;
} Product;