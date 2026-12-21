#ifndef SHOP_H
#define SHOP_H

#include <stdbool.h>

typedef struct
{
    char name[40], contact_number[15], currency[5], pan[20];
    struct
    {
        int ward;
        char tole_village[20], vdc_municipality[20], district[20];
    };
} Shop;

void shop_menu();                // shop menu
bool check_shop_registration();  // check for shop registration
bool register_shop();            // shop registration
void show_shop_details();        // show shop details
void update_shop_details();      // update shop details
void get_shop_details(Shop *);   // get shop details
bool fetch_shop_details(Shop *); // fetch shop details
bool save_shop(const Shop *);    // save shop details
void view_shop_details(Shop *);  // view shop details
bool get_currency(char *);       // get currency

#endif
