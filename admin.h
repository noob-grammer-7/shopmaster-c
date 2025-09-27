#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>

// user defined header files
#include "common_functions.h"

#ifndef ADMIN_H
#define ADMIN_H

// variables
char buffer[50];

typedef struct
{
    char username[30];
    char password[50];
    struct Name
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
void update_admin_details();  // show admin details
void update_admin_password(); // show admin details

// supporting functions
bool check_admin_registration();       // check if admin has been registered
void get_admin_credentials(Admin *);   // get admin credentials
bool fetch_admin_credentials(Admin *); // fetch admin credentials
void view_admin_details(Admin *);      // view admin details

// register admin
bool register_admin()
{
    bool registration_status = false;

    Admin admin;

    FILE *fp = fopen("admin.txt", "wb");

    common_header();

    if (!fp)
    {
        show_message(failure, "Couldn't register admin!", true, 0, 2);
        return registration_status;
    }

    show_message(info, "Admin has not been registered yet!", false, 0, 2);

    printf("ADMIN REGISTRATION\n\n");

    get_admin_credentials(&admin); // get username and password

    // get first name
    printf("\nFirst name : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin.first);

    // get first name
    printf("\nLast name  : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin.last);

    // conver to lower case
    strlwr(admin.first);
    strlwr(admin.last);

    registration_status = fwrite(&admin, sizeof(admin), 1, fp) == 1 ? true : false; // write to the file

    fclose(fp);

    return registration_status;
}

// login
bool log_in_admin()
{
    int try_count = 0;
    char choice;
    bool login_status = false, admin_exists;

    Admin admin, existing_admin;

    // fetch existing admin's credentials
    admin_exists = fetch_admin_credentials(&existing_admin);

    if (!admin_exists)
    {
        show_message(info, "Admin has not been registered yet!", true, 0, 2);
        getchar();
        return login_status;
    }

    while (try_count < 3)
    {
        try_count++;

        common_header();
        printf("ADMIN LOGIN\n\n");

        get_admin_credentials(&admin); // get admin credentials

        if (strcmp(admin.username, existing_admin.username) == 0 && strcmp(admin.password, existing_admin.password) == 0)
        {
            login_status = true;
            break;
        }

        if (try_count < 3)
        {
            show_message(failure, "Invalid credentials!", false, 1, 2);
            printf("Do you want to try again [y/n]? ");

            fgets(buffer, sizeof(buffer), stdin);
            sscanf(buffer, " %c", &choice);

            if (choice != 'y' && choice != 'Y')
            {
                break;
            }
        }
    }

    return login_status;
}

// profile menu || admin menu
void admin_profile_menu()
{
    int i;
    char choice;
    char options[4][16] = {
        "Show Details",
        "Update Details",
        "Update Password",
        "Go Back",
    };

    while (1)
    {
        common_header();

        printf("ADMIN PROFILE MENU\n\n");

        for (i = 0; i < 4; i++)
        {
            common_show_option(i + 1, options[i]);
        }

        // get user choice
        printf("\nYour choice [1-4] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        switch (choice)
        {
        case '1':
            show_admin_details(); // show admin details
            break;
        case '2':
            update_admin_details(); // update admin details
            break;
        case '3':
            update_admin_password(); // update admin password
            break;
        case '4':
            return;
        default:
            show_message(warning, "Invalid choice!", true, 1, 2);
            getchar();
        }
    }
}

// show admin details
void show_admin_details()
{
    Admin admin;

    bool admin_exists = fetch_admin_credentials(&admin);

    common_header();

    if (admin_exists)
    {
        printf("ADMIN DETAILS\n\n");
        view_admin_details(&admin); // view admin details
        printf("Press any key to continue.");
    }
    else
    {
        show_message(warning, "Couldn't find admin details!", true, 1, 2);
    }

    getchar();
}

// update admin account details
void update_admin_details()
{
    FILE *fp;
    Admin admin;

    char choice;

    fetch_admin_credentials(&admin); // fetch admin's old details

    common_header();

    printf("ADMIN DETAILS\n\n");

    view_admin_details(&admin); // show old details

    printf("\nGETTING ADMIN'S NEW DETAILS\n\n");

    // get new details
    // username
    printf("Username   : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin.username);

    // first name
    printf("\nFirst name : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin.first);

    // lastname
    printf("\nLast name  : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin.last);

    // convert to lowercase
    strlwr(admin.first);
    strlwr(admin.last);

    common_header();
    printf("NEW DETAILS\n\n");

    view_admin_details(&admin); // view admin's new details

    // ask user for confirmation
    printf("Are you sure you want to update your details [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Admin details updation cancelled!", true, 1, 2);
    }
    else
    {
        fp = fopen("admin.txt", "wb");

        if (!fp)
        {
            show_message(failure, "Couldn't update account details!", true, 1, 2);
        }
        else
        {
            if (fwrite(&admin, sizeof(Admin), 1, fp))
            {
                show_message(success, "Admin details updated successfully!", true, 1, 2);
            }
            else
            {
                show_message(failure, "Couldn't update account details!", true, 1, 2);
            }
        }

        fclose(fp);
    }

    getchar();
}

// update admin password
void update_admin_password()
{
    FILE *fp;
    Admin admin;

    bool adminExists;
    char password[50], password_confirmation[50];

    common_header();

    printf("UPDATE ADMIN PASSWORD\n\n");

    // get old password
    printf("Enter old password : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", password);

    // fetch old credentails
    adminExists = fetch_admin_credentials(&admin);

    if (!adminExists)
    {
        show_message(failure, "Couldn't find admin account!", true, 1, 2);
        getchar();
        return;
    }

    // compare old password
    if (strcmp(password, admin.password) != 0)
    {
        show_message(failure, "Invalid old password!", true, 1, 2);
        getchar();
        return;
    }

    common_header();
    printf("UPDATE ADMIN PASSWORD\n\n");

    // get new password
    printf("Enter new password       : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", password);

    // get new password for confirmation
    printf("\nEnter new password again : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", password_confirmation);

    // check if new & old passwords are same
    if (strcmp(password, admin.password) == 0)
    {
        show_message(failure, "You entered new password same as old one!", true, 1, 2);
        getchar();
        return;
    }

    // new passwords must be same
    if (strcmp(password, password_confirmation) != 0)
    {
        show_message(failure, "New passwords must be same!", true, 1, 2);
        getchar();
        return;
    }

    // update password
    strcpy(admin.password, password);

    fp = fopen("admin.txt", "wb");

    if (!fp)
    {
        show_message(failure, "Password could't be updated!", true, 1, 2);
    }
    else
    {
        if (fwrite(&admin, sizeof(Admin), 1, fp) == 1)
        {
            show_message(success, "Password updated successfully.", true, 1, 2);
        }
        else
        {
            show_message(failure, "Password couldn't be updated.", true, 1, 2);
        }
    }

    fclose(fp);

    getchar();
}

// supporting functions
// check if admin has been registered
bool check_admin_registration()
{
    bool admin_registration = false;

    Admin admin;

    FILE *fp = fopen("admin.txt", "rb");

    if (!fp)
    {
        fp = fopen("admin.txt", "wb");
    }
    else
    {
        if (fread(&admin, sizeof(admin), 1, fp))
        {
            admin_registration = true;
        }
    }

    fclose(fp);

    return admin_registration;
}

// get admin credentials
void get_admin_credentials(Admin *admin)
{
    // username
    printf("Username   : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin->username);

    // password
    printf("\nPassword   : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin->password);
}

// fetch admin credentials
bool fetch_admin_credentials(Admin *admin)
{
    bool adminExists;

    FILE *fp = fopen("admin.txt", "rb");

    if (fp)
    {
        adminExists = fread(admin, sizeof(Admin), 1, fp) ? true : false;
        fclose(fp);
    }

    return adminExists;
}

// view admin details
void view_admin_details(Admin *admin)
{
    printf("Username    :: %s\n\n", admin->username);
    printf("Password    :: %s\n\n", admin->password);

    capitalize_first_character(admin->first);
    capitalize_first_character(admin->last);

    printf("Name        :: %s %s\n\n", admin->first, admin->last);
}

#endif