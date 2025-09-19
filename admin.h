#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>

#ifndef ADMIN_H
#define ADMIN_H

// variables
char buffer[50];

typedef struct
{
    char username[30];
    char password[50];
    struct name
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
    FILE *fp;
    char buffer[50];
    bool registration_status = false;
    Admin admin;

    fp = fopen("admin.txt", "wb");

    common_header();

    if (!fp)
    {
        printf("\nCouldn't register admin. Press any key to continue.");
        return registration_status;
    }

    printf("ADMIN REGISTRATION\n\n");

    get_admin_credentials(&admin); // get username and password

    printf("\nFirst name : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin.first); // get first name

    printf("\nLast name  : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", admin.last); // get first name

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
        printf("\nAdmin has not been registered yet. Press any key to continue.");
        getch();
        return login_status;
    }

    while (try_count < 3)
    {
        try_count++;

        common_header();

        printf("ADMIN LOGIN\n\n");

        // get admin credentials
        get_admin_credentials(&admin);

        if (strcmp(admin.username, existing_admin.username) == 0 && strcmp(admin.password, existing_admin.password) == 0)
        {
            login_status = true;
            break;
        }

        if (try_count < 3)
        {
            printf("\nInvalid credentials!\n\nDo you want to try again [y/n]? ");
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
    char choice, buffer[50];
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

        printf("\nYour choice [1-4] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            show_admin_details();
            break;
        case '2':
            update_admin_details();
            break;
        case '3':
            update_admin_password();
            break;
        case '4':
            return;
        default:
            printf("\nInvalid choice! Press any key to try again");
            getch();
        }
    }
}

// show admin details
void show_admin_details()
{
    bool admin_exists;
    Admin admin;

    admin_exists = fetch_admin_credentials(&admin);

    common_header();

    if (admin_exists)
    {
        printf("ADMIN DETAILS\n\n");
        view_admin_details(&admin);
    }
    else
    {
        printf("\nCouln't find admin details. ");
    }

    printf("Press any key to go back.");
    getch();
}

// update admin account details
void update_admin_details()
{
    FILE *fp;
    Admin admin;
    char choice, buffer[50];

    fetch_admin_credentials(&admin); // fetch old details

    common_header();

    // show old details
    view_admin_details(&admin);

    // get new details
    printf("\nGETTING ADMIN'S NEW DETAILS\n\n");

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

    // show new details
    common_header();

    printf("NEW DETAILS\n\n");

    view_admin_details(&admin);

    // ask user for confirmation
    printf("Are you sure you want to update your details [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nAdmin details updation cancelled. Press any key to continue.");
    }
    else
    {
        fp = fopen("admin.txt", "wb");

        if (fwrite(&admin, sizeof(Admin), 1, fp) == 1)
        {
            printf("\nAdmin details updated successfully. Press any key to continue.");
        }
        else
        {
            printf("\nCouldn't update account details/ Press any key to continue.");
        }

        fclose(fp);
    }

    getch();
}

// update admin password
void update_admin_password()
{
    FILE *fp;
    Admin admin;
    bool adminExists;
    char buffer[50], password[50], password_confirmation[50];

    common_header();

    // get old password
    printf("Enter old password : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", password);

    // fetch old credentails
    adminExists = fetch_admin_credentials(&admin);

    if (!adminExists)
    {
        printf("\nCouldn't find admin account. Press any key to continue.");
        getch();
        return;
    }

    // compare old password
    if (strcmp(password, admin.password) != 0)
    {
        printf("\nInvalid password. Press any key to continue.");
        getch();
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
        printf("\nYou entered new password same as old one. Press any key to go continue.");
        getch();
        return;
    }

    // new passwords must be same
    if (strcmp(password, password_confirmation) != 0)
    {
        printf("\nNew passwords must be same!");
        getch();
        return;
    }

    // update password
    strcpy(admin.password, password);

    fp = fopen("admin.txt", "wb");

    if (fwrite(&admin, sizeof(Admin), 1, fp) == 1)
    {
        printf("\nPassword updated successfully. Press any key to continue.");
    }
    else
    {
        printf("\nPassword could't be updated. Press any key to continue.");
    }

    fclose(fp);

    getch();
}

// supporting functions
// check if admin has been registered
bool check_admin_registration()
{
    FILE *fp;
    Admin admin;
    bool admin_registration = false;

    fp = fopen("admin.txt", "rb");

    if (!fp)
    {
        fp = fopen("admin.txt", "wb");
    }
    else
    {
        if (fread(&admin, sizeof(admin), 1, fp) == 1)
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
    char buffer[50];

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
    printf("Username : %s\n\n", admin->username);
    printf("Password : %s\n\n", admin->password);
    printf("Name     : %s %s\n\n", admin->first, admin->last);
}

#endif