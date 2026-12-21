#ifndef ADMIN_H
#define ADMIN_H

#include <stdbool.h>

typedef struct
{
    char username[30];
    char password[50]; // encrypted on disk
    struct
    {
        char first[10];
        char last[10];
    };
} Admin;

// main functions
bool register_admin();        // admin registration
bool log_in_admin();          // admin login
void admin_profile_menu();    // admin profile
void show_admin_details();    // show admin details
void update_admin_details();  // update admin details
void update_admin_password(); // update admin password

// supporting functions
bool check_admin_registration();       // check if admin has been registered
void get_admin_credentials(Admin *);   // get admin credentials
bool fetch_admin_credentials(Admin *); // fetch admin (password decrypted)
bool save_admin(const Admin *);        // save admin (password encrypted)
void view_admin_details(Admin *);      // view admin details

#endif
