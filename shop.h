#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

// user-defined header files
#include "common_functions.h"

#ifndef SHOP_H
#define SHOP_H

char buffer[50];

// variables
typedef struct
{
    char name[40], contact_number[15], currency[5], pan[20];
    struct Address
    {
        int ward;
        char tole_village[20], vdc_municipality[20], district[20];
    };
} Shop;

// main functions
void shop_menu();                // shop menu
bool check_shop_registration();  // check for shop registration
bool register_shop();            // shop registration
void show_shop_details();        // show shop details
void update_shop_details();      // update shop details
void get_shop_details(Shop *);   // get shop details
bool fetch_shop_details(Shop *); // fetch shop details
void view_shop_details(Shop *);  // view shop details
bool get_currency(char *);       // get currency

// shop menu
void shop_menu()
{
    int i;
    char choice;
    char options[3][20] = {
        "Show Details",
        "Update Details",
        "Go back",
    };

    while (1)
    {
        common_header();

        printf("SHOP MENU\n\n");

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
            show_shop_details(); // show shop details
            break;
        case '2':
            update_shop_details(); // update shop details
            break;
        case '3':
            return;
        default:
            show_message(warning, "Invalid choice!", true, 1, 2);
            getchar();
        }
    }
}

// check shop registration
bool check_shop_registration()
{
    bool is_shop_registered = false;

    Shop shop;

    FILE *fp = fopen("shop.txt", "rb");

    if (fp)
    {
        if (fread(&shop, sizeof(Shop), 1, fp))
        {
            is_shop_registered = true;
        }
        fclose(fp);
    }

    return is_shop_registered;
}

// register shop
bool register_shop()
{
    FILE *fp;
    Shop shop;

    bool shop_registered = false;

    common_header();

    show_message(info, "Shop has not been registered yet!", false, 0, 2);

    printf("SHOP REGISTRATION\n");

    get_shop_details(&shop); // get shop details

    // save shop details in a file
    fp = fopen("shop.txt", "wb");

    if (!fp)
    {
        show_message(failure, "Shop registration failed!", true, 1, 2);
        getchar();
        return false;
    }

    if (fwrite(&shop, sizeof(Shop), 1, fp))
    {
        shop_registered = true;
        show_message(success, "Shop registered successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Shop registration failed!", true, 1, 2);
    }

    fclose(fp);

    getchar();

    return shop_registered;
}

// show shop details
void show_shop_details()
{
    Shop shop;

    bool status = fetch_shop_details(&shop); // fetch shop details

    common_header();

    printf("SHOP DETAILS\n\n");

    if (!status)
    {
        show_message(warning, "Shop details not found!", true, 1, 2);
    }
    else
    {
        view_shop_details(&shop); // view shop details
        printf("\nPress enter key to continue.");
    }

    getchar();
}

// update shop detail
void update_shop_details()
{
    char choice;

    FILE *fp;
    Shop shop;

    // show shop's old details
    common_header();
    fetch_shop_details(&shop); // fetch shop details

    printf("SHOP'S OLD DETAILS\n\n");

    view_shop_details(&shop); // view shop details

    // get shop's new details
    printf("\nGETTING SHOP'S NEW DETAILS\n");
    get_shop_details(&shop); // get shop's new details

    // show shop's new details
    common_header();
    printf("SHOP'S NEW DETAILS\n\n");
    view_shop_details(&shop); // view shop's new details

    // ask user for updation confirmation
    printf("Are you sure you want to update the shop details [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Shop details updation cancelled!", true, 1, 2);
        getchar();
        return;
    }

    // proceed shop detail updation
    fp = fopen("shop.txt", "wb");

    if (!fp)
    {
        show_message(failure, "Shop detail updation failed!", true, 1, 2);
    }
    else
    {
        if (fwrite(&shop, sizeof(Shop), 1, fp))
        {
            show_message(success, "Shop details updated successfully!", true, 1, 2);
        }
        else
        {
            show_message(failure, "Shop details updation failed!", true, 1, 2);
        }
        fclose(fp);
    }

    getchar();
}

// get shop details
void get_shop_details(Shop *ptr)
{
    int i;
    bool valid_pan;

    // name
    printf("\nName                : ");
    fgets(ptr->name, sizeof(ptr->name), stdin);
    ptr->name[strcspn(ptr->name, "\n")] = '\0';
    strlwr(ptr->name);

    // address :: tole/village
    printf("\nTole/Village        : ");
    fgets(ptr->tole_village, sizeof(ptr->tole_village), stdin);
    ptr->tole_village[strcspn(ptr->tole_village, "\n")] = '\0';
    strlwr(ptr->tole_village);

    // address :: municipality
    printf("\nVDC/Municipality    : ");
    fgets(ptr->vdc_municipality, sizeof(ptr->vdc_municipality), stdin);
    ptr->vdc_municipality[strcspn(ptr->vdc_municipality, "\n")] = '\0';
    strlwr(ptr->vdc_municipality); // convert to lowercase

    // address :: ward
    while (1)
    {
        printf("\nWard                : ");
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%d", &ptr->ward))
        {
            break;
        }
        else
        {
            show_message(warning, "Invalid ward number! Enter again.", false, 1, 1);
        }
    }

    // address :: district
    printf("\nDistrict            : ");
    fgets(ptr->district, sizeof(ptr->district), stdin);
    ptr->district[strcspn(ptr->district, "\n")] = '\0';
    strlwr(ptr->district); // convert to lowercase

    // pan
    valid_pan = false;

    while (!valid_pan)
    {
        valid_pan = true;

        printf("\nPAN                 : ");
        fgets(buffer, sizeof(buffer), stdin);

        buffer[strcspn(buffer, "\n")] = '\0'; // remove trailing newline

        for (i = 0; buffer[i] != '\0'; i++)
        {
            if (!isdigit(buffer[i]))
            {
                valid_pan = false;
                break;
            }
        }

        if (valid_pan)
        {
            sscanf(buffer, "%s", ptr->pan);
            break;
        }
        else
        {
            show_message(warning, "Invalid Number! Enter again.", false, 1, 1);
        }
    }

    // address :: contact number
    printf("\nContact Number      : ");
    fgets(ptr->contact_number, sizeof(ptr->contact_number), stdin);
    ptr->contact_number[strcspn(ptr->contact_number, "\n")] = '\0';

    // address :: currency
    printf("\nCurrency            : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", ptr->currency);
    ptr->currency[strcspn(ptr->currency, "\n")] = '\0';
    strupr(ptr->currency);
}

// fetch shop details
bool fetch_shop_details(Shop *ptr)
{
    bool shop_fetched = false;

    FILE *fp = fopen("shop.txt", "rb");

    if (fp)
    {
        if (fread(ptr, sizeof(Shop), 1, fp))
        {
            shop_fetched = true;
        }
        fclose(fp);
    }

    return shop_fetched;
}

// view shop details
void view_shop_details(Shop *shop)
{
    capitalize_first_character(shop->tole_village);
    capitalize_first_character(shop->vdc_municipality);
    capitalize_first_character(shop->district);

    get_word_case(shop->name);

    printf("Name               :: %s\n\n", shop->name);
    printf("Address            :: %s, %s - %d, %s\n\n", shop->tole_village, shop->vdc_municipality, shop->ward, shop->district);
    printf("PAN                :: %s\n\n", shop->pan);
    printf("Contact Number     :: %s\n\n", shop->contact_number);
    printf("Currency           :: %s\n\n", shop->currency);
}

// get currency
bool get_currency(char *currency)
{
    Shop shop;

    FILE *fp = fopen("shop.txt", "rb");

    if (!fp)
    {
        strcpy(currency, "-");
        return false;
    }

    if (!fread(&shop, sizeof(Shop), 1, fp))
    {
        strcpy(currency, "-");
        fclose(fp);
        return false;
    }

    strcpy(currency, shop.currency);

    fclose(fp);

    return true;
}

#endif