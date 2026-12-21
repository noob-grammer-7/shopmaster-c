#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "shop.h"
#include "common.h"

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
        choice = read_menu_choice();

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
            wait_for_enter();
        }
    }
}

// check shop registration
bool check_shop_registration()
{
    bool is_shop_registered = false;

    Shop shop;

    FILE *fp = fopen(SHOP_FILE, "rb");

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
    Shop shop = {0}; // no leftover memory is written to the file

    bool shop_registered = false;

    common_header();

    show_message(info, "Shop has not been registered yet!", false, 0, 2);

    printf("SHOP REGISTRATION\n");

    get_shop_details(&shop); // get shop details

    // save shop details in a file
    if (save_shop(&shop))
    {
        shop_registered = true;
        show_message(success, "Shop registered successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Shop registration failed!", true, 1, 2);
    }

    wait_for_enter();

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

    wait_for_enter();
}

// update shop detail
void update_shop_details()
{
    char choice;

    Shop shop;

    // show shop's old details
    common_header();

    if (!fetch_shop_details(&shop)) // fetch shop details
    {
        show_message(warning, "Shop details not found!", true, 0, 2);
        wait_for_enter();
        return;
    }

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
    choice = '\0';
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Shop details updation cancelled!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // proceed shop detail updation
    if (save_shop(&shop))
    {
        show_message(success, "Shop details updated successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Shop details updation failed!", true, 1, 2);
    }

    wait_for_enter();
}

// get shop details
void get_shop_details(Shop *ptr)
{
    int i;
    bool valid_pan;

    // name
    printf("\nName                : ");
    read_line(ptr->name, sizeof(ptr->name));
    strlwr(ptr->name);

    // address :: tole/village
    printf("\nTole/Village        : ");
    read_line(ptr->tole_village, sizeof(ptr->tole_village));
    strlwr(ptr->tole_village);

    // address :: municipality
    printf("\nVDC/Municipality    : ");
    read_line(ptr->vdc_municipality, sizeof(ptr->vdc_municipality));
    strlwr(ptr->vdc_municipality); // convert to lowercase

    // address :: ward
    while (1)
    {
        printf("\nWard                : ");

        if (read_int(&ptr->ward) && ptr->ward > 0)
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
    read_line(ptr->district, sizeof(ptr->district));
    strlwr(ptr->district); // convert to lowercase

    // pan
    valid_pan = false;

    while (!valid_pan)
    {
        valid_pan = true;

        printf("\nPAN                 : ");
        read_line(buffer, sizeof(buffer));

        buffer[strcspn(buffer, "\n")] = '\0'; // remove trailing newline

        if (buffer[0] == '\0' || strlen(buffer) >= sizeof(ptr->pan))
        {
            valid_pan = false;
        }

        for (i = 0; buffer[i] != '\0'; i++)
        {
            if (!isdigit((unsigned char)buffer[i]))
            {
                valid_pan = false;
                break;
            }
        }

        if (valid_pan)
        {
            ptr->pan[0] = '\0';
            sscanf(buffer, "%19s", ptr->pan);
            break;
        }
        else
        {
            show_message(warning, "Invalid Number! Enter again.", false, 1, 1);
        }
    }

    // address :: contact number
    printf("\nContact Number      : ");
    read_line(ptr->contact_number, sizeof(ptr->contact_number));

    // currency :: required, e.g. NPR
    do
    {
        printf("\nCurrency            : ");
        read_line(buffer, sizeof(buffer));
        ptr->currency[0] = '\0';
        sscanf(buffer, "%4s", ptr->currency);

        if (ptr->currency[0] == '\0')
        {
            show_message(warning, "Currency can't be empty! Enter again.", false, 1, 1);
        }
    } while (ptr->currency[0] == '\0');
    strupr(ptr->currency);
}

// fetch shop details
bool fetch_shop_details(Shop *ptr)
{
    bool shop_fetched = false;

    FILE *fp = fopen(SHOP_FILE, "rb");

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

// save shop details
bool save_shop(const Shop *shop)
{
    bool saved;

    FILE *fp = fopen(SHOP_TEMP_FILE, "wb");

    if (!fp)
    {
        return false;
    }

    saved = fwrite(shop, sizeof(Shop), 1, fp) == 1;

    if (fclose(fp) != 0 || !saved)
    {
        remove(SHOP_TEMP_FILE);
        return false;
    }

    return replace_file(SHOP_TEMP_FILE, SHOP_FILE); // the old file is kept if writing fails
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

    FILE *fp = fopen(SHOP_FILE, "rb");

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

