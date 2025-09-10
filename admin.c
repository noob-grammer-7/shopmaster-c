#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>
#include "common_functions.c"
#include "structures.c"

// global variables
static char buffer[50];

// Admin
struct Admin
{
    struct name
    {
        char first[10];
        char last[10];
    };
    char username[30];
    char password[50];
};

// inventory management functions
void add_new_products(); // add new product
void remove_product();   // remove products
void update_product();   // update product
void set_discount();     // set discounts

// reports & analytics functions
void view_report();         // view reposrts
void stock_alert();         // low inventory alert
void transaction_history(); // show transaction history

// user management functions
void view_cashiers();           // view cashier account
void create_cashier_account();  // create cashier account
void remove_cashier_account();  // remove cashier account
void change_cashier_password(); // change cashier password

// supporting functions for user management
int fetch_cashiers(Cashier **);   // fetch cashiers
int generate_unique_cashier_id(); // generate unique cashier id

// basic functions
// menus
void main_menu();    // main menu
void profile_menu(); // profile menu
void cashier_menu(); // cashier menu

// login & registration
bool login();          // login
bool register_admin(); // user registration

// profile functions
void show_admin_details();    // show admin account details
void update_admin_details();  // update admin account details
void update_admin_password(); // update admin password

void get_admin_credentials(struct Admin *);   // get admin credentials
void fetch_admin_credentials(struct Admin *); // fetch admin credentials
bool check_admin_registration();              // check if admin has been registered

// shop functions
bool register_shop();            // shop registration
void shop_menu();                // shop menu
void show_shop_details();        // shop menu
void update_shop_details();      // update shop details
bool fetch_shop_details(Shop *); // fetch shop details
void get_shop_details(Shop *);   // get shop details
bool check_shop_registration();  // check for shop registration

// main function
int main()
{
    srand(time(NULL));

    if (check_admin_registration()) // check admin registration
    {
    initial_step:
        if (login()) // login
        {
            if (!check_shop_registration()) // check if register shop if has  been registered
            {
                if (!register_shop())
                {
                    exit(0);
                }
            }

            main_menu(); // main menu
        }
        else
        {
            printf("\nLogin failed!\n");
        }
    }
    else
    {
        register_admin() ? printf("\nAdmin registration successful. Press any key to login.") : perror("\nAdmin registration failed!");
        getch();
        goto initial_step;
    }

    return 0;
}

// menus
// main menu
void main_menu()
{
    char choice;

    while (1)
    {
        c_header();
        c_show_option(1, "Add New Product");
        c_show_option(2, "Remove Product");
        c_show_option(3, "Update Product");
        c_show_option(4, "Set Discounts");
        c_show_option(5, "View Reports");
        c_show_option(6, "Cashier Account");
        c_show_option(7, "My Account");
        c_show_option(8, "My Shop");
        c_show_option(9, "Exit");
        c_new_line(1);

        // get user input
        printf("What do you want to do ? [1-9] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            // add_new_products();
            break;
        case '2':
            // remove_product();
            break;
        case '3':
            // update_product();
            break;
        case '4':
            // set_discount();
            break;
        case '5':
            // view_report();
            break;
        case '6':
            cashier_menu();
            break;
        case '7':
            profile_menu();
            break;
        case '8':
            shop_menu();
            break;
        case '9':
            exit(1);
            break;
        default:
            printf("\nInvalid choice! Press any key to try again");
            getch();
        }
    }
}

// profile menu || admin menu
void profile_menu()
{
    char choice;

    while (1)
    {
        c_header();
        c_show_option(1, "Account Details");
        c_show_option(2, "Update Account Details");
        c_show_option(3, "Update Password");
        c_show_option(4, "Go Back");
        c_new_line(1);

        printf("What do you want to do ? [1-4] : ");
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

// cashier menu
void cashier_menu()
{
    char choice;

    while (1)
    {
        c_header();

        c_show_option(1, "Show Cashiers");
        c_show_option(2, "Create New Cashier Account");
        c_show_option(3, "Remove Cashier");
        c_show_option(4, "Change Cashier Password");
        c_show_option(5, "Go Back");
        c_new_line(1);

        printf("What do you want to do ? [1-5] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            view_cashiers();
            break;
        case '2':
            create_cashier_account();
            break;
        case '3':
            remove_cashier_account();
            break;
        case '4':
            change_cashier_password();
            break;
        case '5':
            return;
        default:
            printf("\nInvalid choice! Press any key to try again");
            getch();
        }
    }
}

// check if adamin has been registered
bool check_admin_registration()
{
    FILE *fp;
    struct Admin admin;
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

// register admin
bool register_admin()
{
    FILE *fp;
    bool registration_status;
    struct Admin admin;

    fp = fopen("admin.txt", "wb");

    c_header();

    if (!fp)
    {
        perror("\nAn error occurred!");
        return false;
    }

    printf("ADMIN REGISTRATION\n\n");

    get_admin_credentials(&admin); // get username and password

    printf("\nFirst name : ");
    fgets(admin.first, sizeof(admin.first), stdin); // get first name
    admin.first[strcspn(admin.first, "\n")] = '\0';

    printf("\nLast name  : ");
    fgets(admin.last, sizeof(admin.last), stdin); // get last name
    admin.last[strcspn(admin.last, "\n")] = '\0';

    registration_status = fwrite(&admin, sizeof(admin), 1, fp) == 1 ? true : false; // write to the file

    fclose(fp);

    return registration_status;
}

// get admin credentials
void get_admin_credentials(struct Admin *admin)
{
    printf("Username   : ");
    fgets(admin->username, sizeof(admin->username), stdin);
    admin->username[strcspn(admin->username, "\n")] = '\0';

    c_new_line(1);
    printf("Password   : ");
    fgets(admin->password, sizeof(admin->password), stdin);
    admin->password[strcspn(admin->password, "\n")] = '\0';
}

// fetch admin credentials
void fetch_admin_credentials(struct Admin *admin)
{
    FILE *fp = fopen("admin.txt", "rb");
    if (!fp)
    {
        perror("An error occurred.");
        return;
    }
    fread(admin, sizeof(struct Admin), 1, fp);
    fclose(fp);
}

// login
bool login()
{
    bool login_status = false;
    int try_count = 0;
    struct Admin admin, existing_admin;

    // fetch existing admin's credentials
    fetch_admin_credentials(&existing_admin);

    while (try_count < 3)
    {
        try_count++;

        c_header();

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
            printf("\nInvalid credentials! Press any key to try again.");
            getch();
        }
    }

    return login_status;
}

// admin account section
// show admin account details
void show_admin_details()
{
    struct Admin admin;

    FILE *fp = fopen("admin.txt", "rb");

    c_header();

    if (!fp)
    {
        perror("An error occurred!");
        return;
    }

    fread(&admin, sizeof(struct Admin), 1, fp);

    printf("Username : %s\n", admin.username);
    printf("Password : %s\n", admin.password);
    printf("Name     : %s %s\n\n", admin.first, admin.last);

    printf("Press any key to go back.");
    getch();
}

// update admin account details
void update_admin_details()
{
    FILE *fp;
    struct Admin admin;

    fetch_admin_credentials(&admin); // get old details

    // username
    c_header();
    printf("Enter new username : ");
    fgets(admin.username, sizeof(admin.username), stdin);
    admin.username[strcspn(admin.username, "\n")] = '\0';

    // first name
    printf("\nEnter new first name : ");
    fgets(admin.first, sizeof(admin.first), stdin);
    admin.first[strcspn(admin.first, "\n")] = '\0';

    // lastname
    printf("\nEnter new last name : ");
    fgets(admin.last, sizeof(admin.last), stdin);
    admin.last[strcspn(admin.last, "\n")] = '\0';

    // temporary
    fp = fopen("admin.txt", "wb");

    if (fwrite(&admin, sizeof(struct Admin), 1, fp) == 1)
    {
        printf("\nAccount details updated successfully!");
    }
    else
    {
        printf("\nCouldn't update account details!");
    }

    fclose(fp);

    getch();
}

// update admin password
void update_admin_password()
{
    FILE *fp;
    struct Admin admin;
    char old_password[50], new_password[2][50];

    fetch_admin_credentials(&admin);

    c_header();

    // get old password
    printf("Enter old password : ");
    fgets(old_password, sizeof(old_password), stdin);
    old_password[strcspn(old_password, "\n")] = '\0';

    // compare old password
    if (strcmp(old_password, admin.password) != 0)
    {
        printf("\n\nInvalid Password!");
        getch();
        return;
    }

    // get new password
    printf("\nEnter new password : ");
    fgets(new_password[0], sizeof(new_password[0]), stdin);
    new_password[0][strcspn(new_password[0], "\n")] = '\0';

    printf("\nEnter new password again : ");
    fgets(new_password[1], sizeof(new_password[1]), stdin);
    new_password[1][strcspn(new_password[1], "\n")] = '\0';

    // compare password
    if (strcmp(new_password[0], new_password[1]) != 0)
    {
        printf("\nNew passwords must be same!");
        getch();
        return;
    }

    // check if new & old passwords are same
    if (strcmp(admin.password, new_password[0]) == 0)
    {
        printf("\nYou entered new password same as old one!");
        getch();
        return;
    }

    // update password
    strcpy(admin.password, new_password[0]);

    fp = fopen("admin.txt", "wb");

    if (fwrite(&admin, sizeof(struct Admin), 1, fp) == 1)
    {
        printf("\nPassword updated successfully!");
    }
    else
    {
        printf("\nPassword could't be updated!");
    }

    fclose(fp);

    getch();
}

// cashiers
// view cashiers
void view_cashiers()
{
    int i, cashier_count = 0;
    Cashier *cashiers = malloc(sizeof(Cashier));

    c_header();

    cashier_count = fetch_cashiers(&cashiers);

    if (cashier_count == 0)
    {
        printf("\nNo cashiers has been added yet!");
        free(cashiers);
        getch();
        return;
    }

    printf("S.N.  ID       Name                  Username       Contact Number   Password\n");
    for (i = 0; i < cashier_count; i++)
    {
        printf("%-5d %-8d %-10s %-10s %-14s %-16s %s\n", i + 1, cashiers[i].id, cashiers[i].first, cashiers[i].last, cashiers[i].username, cashiers[i].contact_number, cashiers[i].password);
    }

    printf("\nPress any key to go back...");

    free(cashiers);

    getch();
}

// create new cashier account
void create_cashier_account()
{
    FILE *fp;
    Cashier cashier, *existing_cashiers;

    int i, cashier_count = 0;
    bool valid_username = false;

    existing_cashiers = NULL;

    cashier_count = fetch_cashiers(&existing_cashiers);

    // get cashier details

    // check for the availability of username
    while (!valid_username)
    {
        valid_username = true;
        c_header();

        printf("Enter username       : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%s", cashier.username);
        cashier.username[strcspn(cashier.username, "\n")] = '\0';

        // check if username is already taken
        if (cashier_count != 0)
        {
            for (i = 0; i < cashier_count; i++)
            {
                if (strcmp(cashier.username, existing_cashiers[i].username) == 0)
                {
                    valid_username = false;
                    printf("\n\nThis username is already taken! Press any key to try again.");
                    getch();
                }
            }
        }
    }

    printf("\nEnter password       : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", cashier.password);
    cashier.password[strcspn(cashier.password, "\n")] = '\0';

    printf("\nEnter first name     : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", cashier.first);
    cashier.first[strcspn(cashier.first, "\n")] = '\0';

    printf("\nEnter last name      : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", cashier.last);
    cashier.last[strcspn(cashier.last, "\n")] = '\0';

    printf("\nEnter contact number : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", cashier.contact_number);
    cashier.contact_number[strcspn(cashier.contact_number, "\n")] = '\0';

    fp = fopen("cashiers.txt", "ab");

    if (!fp)
    {
        perror("\nAn error occurred!");
        getch();
        return;
    }

    // generating unique cashier id
    cashier.id = generate_unique_cashier_id();

    if (fwrite(&cashier, sizeof(Cashier), 1, fp) == 1)
    {
        printf("\n\nNew cashier account added successfully!");
    }
    else
    {
        perror("\n\nNew cashier account couldn't be added!");
    }

    fclose(fp);

    getch();
}

// remove cashier account
void remove_cashier_account()
{
    FILE *fp_old, *fp_new;
    Cashier *cashiers = NULL;
    int i, cashier_count, cashier_id;
    bool id_exists = false;

    cashier_count = fetch_cashiers(&cashiers);

    if (cashier_count == 0)
    {
        c_header();
        printf("No cashiers has been added yet! Press any key to go back.");
        getch();
        return;
    }

    while (!id_exists)
    {
        c_header();

        printf("\nEnter cashier id to remove : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%d", &cashier_id);

        id_exists = false;
        for (i = 0; i < cashier_count; i++)
        {
            if (cashier_id == cashiers[i].id)
            {
                id_exists = true;
                break;
            }
        }

        if (!id_exists)
        {
            printf("\n\nCouldn't find sashier ID! Press any key to try again...");
            getch();
        }
    }

    // delete cashier account
    if (id_exists)
    {
        fp_old = fopen("cashiers.txt", "rb");
        fp_new = fopen("new_cashiers.txt", "wb");

        for (i = 0; i < cashier_count; i++)
        {
            if (cashier_id != (cashiers + i)->id)
            { // copy only the unmateched cashier account
                fwrite(cashiers + i, sizeof(Cashier), 1, fp_new);
            }
        }

        fclose(fp_old);
        fclose(fp_new);

        // delete old file
        if (remove("cashiers.txt") == 0)
        {
            // rename new file same as old file
            if (rename("new_cashiers.txt", "cashiers.txt") == 0)
            {
                printf("Cashier account removed successfully!");
                getch();
            }
        }
        else
        {
            remove("new_cashiers.txt"); // remove new file
        }
    }
}

// change cashier account password
void change_cashier_password()
{
    FILE *fp_old, *fp_new;
    char new_password[30];
    Cashier *cashiers = NULL;

    int i, cashier_count, cashier_id;
    bool id_exists = false;

    cashier_count = fetch_cashiers(&cashiers);

    if (cashier_count == 0)
    {
        c_header();
        printf("No cashiers has been added yet! Press any key to go back.");
        getch();
        return;
    }

    while (!id_exists)
    {
        c_header();

        printf("\nEnter cashier id to remove : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%d", &cashier_id);

        id_exists = false;
        for (i = 0; i < cashier_count; i++)
        {
            if (cashier_id == cashiers[i].id)
            {
                id_exists = true;
                break;
            }
        }

        if (!id_exists)
        {
            printf("\n\nCouldn't find cashier ID! Press any key to try again...");
            getch();
        }
    }

    // delete cashier account
    if (id_exists)
    {
        // get new password
        printf("\nEnter new password : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%s", new_password);

        fp_old = fopen("cashiers.txt", "rb");
        fp_new = fopen("new_cashiers.txt", "wb");

        for (i = 0; i < cashier_count; i++)
        {
            if (cashier_id != (cashiers + i)->id)
            { // copy only the unmateched cashier account
                fwrite(cashiers + i, sizeof(Cashier), 1, fp_new);
            }
            else
            {
                strcpy((cashiers + i)->password, new_password);
                fwrite(cashiers + i, sizeof(Cashier), 1, fp_new);
            }
        }

        fclose(fp_old);
        fclose(fp_new);

        // delete old file
        if (remove("cashiers.txt") == 0)
        {
            // rename new file same as old file
            if (rename("new_cashiers.txt", "cashiers.txt") == 0)
            {
                printf("\nCashier account password updated successfully!");
                getch();
            }
        }
        else
        {
            remove("new_cashiers.txt"); // remove new file
        }
    }
}

// generate unique cashier id
int generate_unique_cashier_id()
{
    Cashier *cashiers = NULL;

    int i, unique_id = 0, cashier_count;
    bool id_exists, unique_id_generated = false;

    // fetch cashiers
    cashier_count = fetch_cashiers(&cashiers);

    while (!unique_id_generated)
    {
        id_exists = false;
        unique_id = rand() % 37768 + 1;

        for (i = 0; i < cashier_count; i++)
        {
            if (cashiers[i].id == unique_id)
            {
                id_exists = true;
                break;
            }
        }

        if (!id_exists)
        {
            unique_id_generated = true;
        }
    };

    free(cashiers);

    return unique_id;
}

// fetch all cashiers
int fetch_cashiers(Cashier **cashiers)
{
    int cashier_count = 0;
    FILE *fp = fopen("cashiers.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    *cashiers = NULL; // start with NULL
    Cashier *temp;

    while (1)
    {
        temp = realloc(*cashiers, (cashier_count + 1) * sizeof(Cashier));

        if (!temp)
        {
            perror("\nMemory allocation failed!");
            fclose(fp);
            return cashier_count;
        }

        *cashiers = temp;

        if (fread(&(*cashiers)[cashier_count], sizeof(Cashier), 1, fp) != 1)
        {
            break; // reached EOF or error
        }

        cashier_count++;
    }

    fclose(fp);

    return cashier_count;
}

// shop related functions
// shop menu
void shop_menu()
{
    char choice;

    while (1)
    {
        c_header();
        c_show_option(1, "Show Shop Details");
        c_show_option(2, "Update Shop Details");
        c_show_option(3, "Go Back");

        printf("What do you want to do ? [1-3] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            show_shop_details();
            break;
        case '2':
            update_shop_details();
            break;
        case '3':
            return;
        default:
            printf("Invalid choice. Press any key to try again.");
        }
        getch();
    }
}

// show shop details
void show_shop_details()
{
    Shop shop;
    bool status = fetch_shop_details(&shop); // fetch shop details

    c_header();

    if (!status)
    {
        printf("Shop details not found. Press any key to go back...");
    }
    else
    {
        printf("SHOP DETAILS\n\n");
        printf("Name           : %s\n\n", shop.name);
        printf("Address        : %s, %s - %d, %s\n\n", shop.tole_village, shop.vdc_municipality, shop.ward, shop.district);
        printf("Contact Number : %s\n\n", shop.contact_number);

        printf("Press any key to go back...");
    }
}

// register shop
bool register_shop()
{
    FILE *fp;
    Shop shop;
    bool shop_registered = false;

    c_header();

    printf("SHOP REGISTRATION\n");

    get_shop_details(&shop);

    // save shop details in a file
    fp = fopen("shop.txt", "wb");

    if (!fp)
    {
        printf("\nShop registration failed!");
    }
    else
    {
        if (fwrite(&shop, sizeof(Shop), 1, fp) == 1)
        {
            shop_registered = true;
            printf("\nShop registered successfully. Press any key to continue...");
        }
        else
        {
            printf("\nShop registration failed!");
        }
    }

    getch();

    fclose(fp);

    return shop_registered;
}

// check shop registration
bool check_shop_registration()
{
    FILE *fp;
    Shop shop;
    bool is_shop_registered = false;

    fp = fopen("shop.txt", "rb");

    if (fp)
    {
        if (fread(&shop, sizeof(Shop), 1, fp) == 1)
        {
            is_shop_registered = true;
        }
        fclose(fp);
    }
    return is_shop_registered;
}

// update shop detail
void update_shop_details()
{
    FILE *fp;
    char choice;
    Shop shop;
    c_header();

    // get all detail
    printf("UPDATE SHOP DETAILS\n");

    get_shop_details(&shop);

    c_header();
    printf("NEW DETAILS\n\n");

    printf("Name           : %s\n\n", shop.name);
    printf("Address        : %s, %s - %d, %s\n\n", shop.tole_village, shop.vdc_municipality, shop.ward, shop.district);
    printf("Contact Number : %s\n\n", shop.contact_number);

    printf("Are you sure you want to update the shop details [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%c", &choice);

    if (choice == 'y' || choice == 'Y')
    { // proceed shop detail updation
        fp = fopen("shop.txt", "wb");

        if (!fp)
        {
            printf("Shop detal updation failed. Press any key to go back.");
        }
        else
        {
            if (fwrite(&shop, sizeof(Shop), 1, fp))
            {
                printf("\nShop details updated successfully. Press any key to go back.");
            }
            else
            {
                printf("\nShop details updation failed. Press any key to go back.");
            }
        }
        fclose(fp);
    }
    else
    {
        printf("Shop details updation cancelled. Press any key to go back...");
    }
}

// fetch shop details
bool fetch_shop_details(Shop *ptr)
{
    FILE *fp;
    bool shop_fetched = false;

    fp = fopen("shop.txt", "rb");

    if (fp) // file not found
    {
        shop_fetched = fread(ptr, sizeof(Shop), 1, fp) == 1 ? true : false;
    }
    return shop_fetched;
}

// get shop details
void get_shop_details(Shop *ptr)
{
    printf("\nName                : ");
    fgets(ptr->name, sizeof(ptr->name), stdin);
    ptr->name[strcspn(ptr->name, "\n")] = '\0';

    printf("\nTole/Village        : ");
    fgets(ptr->tole_village, sizeof(ptr->tole_village), stdin);
    ptr->tole_village[strcspn(ptr->tole_village, "\n")] = '\0';

    printf("\nVDC/Municipality    : ");
    fgets(ptr->vdc_municipality, sizeof(ptr->vdc_municipality), stdin);
    ptr->vdc_municipality[strcspn(ptr->vdc_municipality, "\n")] = '\0';

    printf("\nWard                : ");
    if (fgets(buffer, sizeof(buffer), stdin))
    {
        if (sscanf(buffer, "%d", &ptr->ward) != 1)
        {
            printf("\nInvalid ward number!\n");
            ptr->ward = 0;
        }
    }

    printf("\nDistrict            : ");
    fgets(ptr->district, sizeof(ptr->district), stdin);
    ptr->district[strcspn(ptr->district, "\n")] = '\0';

    printf("\nContact Number      : ");
    fgets(ptr->contact_number, sizeof(ptr->contact_number), stdin);
    ptr->contact_number[strcspn(ptr->contact_number, "\n")] = '\0';
}