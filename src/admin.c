#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "admin.h"
#include "common.h"

// register admin
bool register_admin()
{
    Admin admin = {0}; // no leftover memory is written to the file

    common_header();

    show_message(info, "Admin has not been registered yet!", false, 0, 2);

    printf("ADMIN REGISTRATION\n\n");

    get_admin_credentials(&admin); // get username and password

    if (admin.username[0] == '\0' || admin.password[0] == '\0')
    {
        show_message(warning, "Username and password can't be empty!", false, 1, 0);
        return false;
    }

    // get first name
    printf("\nFirst name : ");
    read_line(buffer, sizeof(buffer));
    admin.first[0] = '\0';
    sscanf(buffer, "%9s", admin.first);

    // get first name
    printf("\nLast name  : ");
    read_line(buffer, sizeof(buffer));
    admin.last[0] = '\0';
    sscanf(buffer, "%9s", admin.last);

    // conver to lower case
    strlwr(admin.first);
    strlwr(admin.last);

    return save_admin(&admin); // write to the file (password encrypted)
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
        wait_for_enter();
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

            choice = '\0';
            read_line(buffer, sizeof(buffer));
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
        choice = read_menu_choice();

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
            wait_for_enter();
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
        printf("Press enter key to continue.");
    }
    else
    {
        show_message(warning, "Couldn't find admin details!", true, 1, 2);
    }

    wait_for_enter();
}

// update admin account details
void update_admin_details()
{
    Admin admin;

    char choice;

    if (!fetch_admin_credentials(&admin)) // fetch admin's old details
    {
        show_message(failure, "Couldn't find admin details!", true, 1, 2);
        wait_for_enter();
        return;
    }

    common_header();

    printf("ADMIN DETAILS\n\n");

    view_admin_details(&admin); // show old details

    printf("\nGETTING ADMIN'S NEW DETAILS\n\n");

    // get new details
    // username :: blank keeps the current one
    printf("Username [%s] : ", admin.username);
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, "%29s", admin.username); // left unchanged on blank input

    // first name
    printf("\nFirst name : ");
    read_line(buffer, sizeof(buffer));
    admin.first[0] = '\0';
    sscanf(buffer, "%9s", admin.first);

    // lastname
    printf("\nLast name  : ");
    read_line(buffer, sizeof(buffer));
    admin.last[0] = '\0';
    sscanf(buffer, "%9s", admin.last);

    // convert to lowercase
    strlwr(admin.first);
    strlwr(admin.last);

    common_header();
    printf("NEW DETAILS\n\n");

    view_admin_details(&admin); // view admin's new details

    // ask user for confirmation
    printf("Are you sure you want to update your details [y/n]? ");
    choice = '\0';
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Admin details updation cancelled!", true, 1, 2);
    }
    else if (save_admin(&admin))
    {
        show_message(success, "Admin details updated successfully!", true, 1, 2);
    }
    else
    {
        show_message(failure, "Couldn't update account details!", true, 1, 2);
    }

    wait_for_enter();
}

// update admin password
void update_admin_password()
{
    Admin admin;

    bool adminExists;
    char password[50], password_confirmation[50];

    common_header();

    printf("UPDATE ADMIN PASSWORD\n\n");

    // get old password
    printf("Enter old password : ");
    read_password(password, sizeof(password));

    // fetch old credentails
    adminExists = fetch_admin_credentials(&admin);

    if (!adminExists)
    {
        show_message(failure, "Couldn't find admin account!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // compare old password
    if (strcmp(password, admin.password) != 0)
    {
        show_message(failure, "Invalid old password!", true, 1, 2);
        wait_for_enter();
        return;
    }

    common_header();
    printf("UPDATE ADMIN PASSWORD\n\n");

    // get new password
    printf("Enter new password       : ");
    read_password(password, sizeof(password));

    // get new password for confirmation
    printf("\nEnter new password again : ");
    read_password(password_confirmation, sizeof(password_confirmation));

    if (password[0] == '\0')
    {
        show_message(failure, "Password can't be empty!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // check if new & old passwords are same
    if (strcmp(password, admin.password) == 0)
    {
        show_message(failure, "You entered new password same as old one!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // new passwords must be same
    if (strcmp(password, password_confirmation) != 0)
    {
        show_message(failure, "New passwords must be same!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // update password
    strcpy(admin.password, password);

    if (save_admin(&admin))
    {
        show_message(success, "Password updated successfully.", true, 1, 2);
    }
    else
    {
        show_message(failure, "Password couldn't be updated.", true, 1, 2);
    }

    wait_for_enter();
}

// supporting functions
// check if admin has been registered
bool check_admin_registration()
{
    Admin admin;

    return fetch_admin_credentials(&admin);
}

// get admin credentials
void get_admin_credentials(Admin *admin)
{
    // username
    printf("Username   : ");
    read_line(buffer, sizeof(buffer));
    admin->username[0] = '\0';
    sscanf(buffer, "%29s", admin->username);

    // password
    printf("\nPassword   : ");
    read_password(admin->password, sizeof(admin->password));
}

// fetch admin credentials
bool fetch_admin_credentials(Admin *admin)
{
    bool adminExists = false;

    FILE *fp = fopen(ADMIN_FILE, "rb");

    if (fp)
    {
        adminExists = fread(admin, sizeof(Admin), 1, fp) == 1;
        fclose(fp);
    }

    if (adminExists)
    {
        decrypt_password(admin->password, sizeof(admin->password));
    }

    return adminExists;
}

// save admin :: the password is encrypted in the copy that is written, never in the caller's
bool save_admin(const Admin *admin)
{
    bool saved;

    Admin record = *admin;

    FILE *fp = fopen(ADMIN_TEMP_FILE, "wb");

    if (!fp)
    {
        return false;
    }

    encrypt_password(record.password, sizeof(record.password));

    saved = fwrite(&record, sizeof(Admin), 1, fp) == 1;

    if (fclose(fp) != 0 || !saved)
    {
        remove(ADMIN_TEMP_FILE);
        return false;
    }

    return replace_file(ADMIN_TEMP_FILE, ADMIN_FILE); // the old file is kept if writing fails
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

