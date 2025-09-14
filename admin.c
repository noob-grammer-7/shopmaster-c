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

void main_menu(); // main menu

// inventory management
void inventory_management_menu(); // inventory management menu
void add_product();               // add new product
void restock_product();           // restock product
void remove_product();            // remove product
void update_product();            // update product
void view_products();             // view products
void search_product();            // search product

// // supporting functions
void fetch_all_products();                  // fetch all products
void get_product_details(Product *);        // get product details
int generate_product_id();                  // generate product id
bool fetch_product_details(int, Product *); // fetch product details
void view_product_details(bool, Product *); // view product details

// sales management
void sales_management_menu(); // sales management menu
void billing_and_invoices();  // billing and invoices

// employee management
void employee_management_menu();              // employee management menu
void add_employee();                          // add employee
void search_employee();                       // search employee
void remove_employee();                       // remove employee
void view_employees();                        // view employees
void view_employee_details(bool, Employee *); // view employee
void update_employee_details();               // update employee's details
void update_employee_password();              // update employee's password

// // supporting functions
bool fetch_employee(int, Employee *);       // fetch employee
int fetch_employees(Employee **);           // fetch employees
int generate_employee_id();                 // generate employee id
void get_employee_details(Employee *);      // get employee details
bool employee_username_existence(char[30]); // check for the existence employee username
bool employee_id_existence(int id);         // check for the existence employee id

// finance & reporting
void finance_and_reporting_menu(); // finance & reporting menu
void sales_reporting();            // sales reporting

// security & settings
bool login();                      // admin login
bool register_admin();             // admin registration
void security_and_settings_menu(); // security and settings menu

// // admin
void admin_menu();            // admin profile
void show_admin_details();    // show admin details
void update_admin_details();  // show admin details
void update_admin_password(); // show admin details

// // // supporting functions
void get_admin_credentials(struct Admin *);   // get admin credentials
void fetch_admin_credentials(struct Admin *); // fetch admin credentials
bool check_admin_registration();              // check if admin has been registered

// // shop
void shop_menu();           // shop menu
void show_shop_details();   // show shop details
void update_shop_details(); // update shop details

// // // supporting functions
bool register_shop();            // shop registration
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
    int i;
    char choice;
    char options[6][21] = {
        "Inventory Management",
        "Sales Management",
        "Employee Management",
        "Finance & Reporting",
        "Security & Settings",
        "Exit",
    };

    while (1)
    {
        c_header();

        printf("MAIN MENU\n\n");

        for (i = 0; i < 6; i++)
        {
            c_show_option(i + 1, options[i]);
        }

        // get user input
        printf("\nWhat do you want to do ? [1-6] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            inventory_management_menu();
            break;
        case '2':
            sales_management_menu();
            break;
        case '3':
            employee_management_menu();
            break;
        case '4':
            finance_and_reporting_menu();
            break;
        case '5':
            security_and_settings_menu();
            break;
        case '6':
            exit(1);
        default:
            printf("\nInvalid choice! Press any key to try again");
            getch();
        }
    }
}

// profile menu || admin menu
void admin_menu()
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

// employee menu
void employee_menu()
{
    char choice;

    while (1)
    {
        c_header();

        c_show_option(1, "View Employees");
        c_show_option(2, "Create New Employee Account");
        c_show_option(3, "Remove Employee");
        c_show_option(4, "Change Employee Password");
        c_show_option(5, "Go Back");
        c_new_line(1);

        printf("What do you want to do ? [1-5] : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            view_employees();
            break;
        case '2':
            add_employee();
            break;
        case '3':
            remove_employee();
            break;
        case '4':
            update_employee_password();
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

    printf("Username : %s\n\n", admin.username);
    printf("Password : %s\n\n", admin.password);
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
        printf("Currency       : %s\n\n", shop.currency);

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
    printf("Currency       : %s\n\n", shop.currency);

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
    
    printf("\nCurrency            : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", ptr->currency);
    ptr->currency[strcspn(ptr->currency, "\n")] = '\0';
}

// inventory management functions
void inventory_management_menu()
{
    int i;
    char choice;
    char options[7][18] = {
        "Add Product",
        "View All Products",
        "Search Product",
        "Restock Product",
        "Update Product",
        "Remove Product",
        "Go back",
    };

    while (1)
    {
        c_header();
        printf("INVENTORY MANAGEMENT MENU\n\n");

        for (i = 0; i < 7; i++)
        {
            c_show_option(i + 1, options[i]);
        }

        printf("\nWhat do you want to do [1-5]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            add_product();
            break;
        case '2':
            view_products();
            break;
        case '3':
            search_product();
            break;
        case '4':
            restock_product();
            break;
        case '5':
            update_product();
            break;
        case '6':
            remove_product();
            break;
        case '7':
            return;
        default:
            printf("\nInvalid choice. Press any key to try again.");
            getch();
        }
    }
}

// view all products
void view_products()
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

// view product details
void view_product_details(bool isNew, Product *pro)
{
    if (!isNew)
    {
        printf("ID       : %d\n\n", pro->id);
    }
    printf("Name     : %s\n\n", pro->name);
    printf("Price    : %0.2f\n\n", pro->price);
    printf("Quantity : %d\n\n", pro->quantity);
}

// add new product
// TODO :: add multiple product
void add_product()
{
    FILE *fp;
    char choice;
    Product product;

    c_header();

    printf("ADD NEW PRODUCT\n\n");

    get_product_details(&product);

    c_header();

    printf("PRODUCT DETAILS\n\n");
    view_product_details(true, &product);

    printf("Are you sure you want to add this product [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%c", &choice);

    if (choice == 'y' || choice == 'Y') // add product
    {
        // generate random product id
        product.id = generate_product_id();

        fp = fopen("products.txt", "ab");

        if (!fp)
        {
            printf("Product couldn't be added. Press any key to go back.");
            getch();
            return;
        }

        if (fwrite(&product, sizeof(Product), 1, fp) == 1)
        {
            printf("\nProduct added successfully!");
        }
        else
        {
            printf("\nProduct couldn't be added. Press any key to go back.");
        }
        fclose(fp);
    }
    else
    {
        printf("\nProduct addition cancelled. Press any key to go back.");
    }
    getch();
}

// generate product id
int generate_product_id()
{
    FILE *fp;
    Product product;
    int id;
    bool id_generated = false;

    fp = fopen("products.txt", "rb");

    if (!fp)
    {
        id = rand() % 37768 + 1;
    }
    else
    {
        while (!id_generated)
        {
            id_generated = true;
            id = rand() % 37768 + 1;
            while (fread(&product, sizeof(Product), 1, fp) == 1)
            {
                if (product.id == id)
                {
                    id_generated = false;
                }
            }
        }
    }
    fclose(fp);
    return id;
}

// restock product
void restock_product()
{
    FILE *fp_read, *fp_write;
    int id, quantity;
    bool product_found;
    Product product, existing_product;

    c_header();

    printf("RESTOCK PRODUCT\n\n");

    printf("Enter product ID : ");

    // get product details
    fgets(buffer, sizeof(buffer), stdin); // get product id
    if (sscanf(buffer, "%d", &id) != 1)
    {
        printf("\nInvalid product ID.");
    }
    else
    {
        product_found = fetch_product_details(id, &product); // search for product

        if (!product_found)
        {
            printf("\nProduct not found with this ID. Press any key to continue.");
        }
        else
        {
            // show product details
            c_header();

            printf("PRODUCT DETAILS\n\n");
            view_product_details(false, &product);

            // get how much quantity to be added to stock
            printf("How much do you want to add? ");
            fgets(buffer, sizeof(buffer), stdin);
            if (sscanf(buffer, "%d", &quantity) != 1)
            {
                printf("\nInvalid quantity. Press any key to go back.");
            }
            else
            {
                // stock must be greater than 0
                if (quantity <= 0)
                {
                    printf("\nInvalid product quantity. Press any key to go back");
                }
                else
                {
                    product.quantity += quantity;

                    // update
                    fp_read = fopen("products.txt", "rb");
                    fp_write = fopen("new_products.txt", "wb");

                    if (!fp_read || !fp_write)
                    {
                        perror("An error occurred!");
                        getch();
                        return;
                    }

                    while (fread(&existing_product, sizeof(Product), 1, fp_read) == 1)
                    {
                        fwrite(id == existing_product.id ? &product : &existing_product, sizeof(Product), 1, fp_write);
                    }

                    fclose(fp_read);
                    fclose(fp_write);

                    if (remove("products.txt") == 0) // remove old file
                    {
                        if (rename("new_products.txt", "products.txt") == 0) // rename new file
                        {
                            printf("\nStock updated successfully!");
                        }
                        else
                        {
                            perror("Rename");
                        }
                    }
                    else
                    {
                        perror("Remove");
                        remove("new_products.txt");
                    }
                }
            }
        }
    }

    getch();
}

// fetch product details
bool fetch_product_details(int id, Product *product)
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

// update product
void update_product()
{
    FILE *fp_read, *fp_write;
    Product product, update_product;
    int product_id;
    char choice;
    bool product_found;

    c_header();

    printf("Enter the product ID to update : ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%d", &product_id) != 1)
    {
        printf("\nInvalid product ID. Enter any key to continue.");
    }
    else
    {
        product_found = fetch_product_details(product_id, &update_product); // search product

        if (!product_found)
        {
            printf("\nNo product found with this ID. Press any key to go back.");
        }
        else
        {
            // show product details
            c_header();

            printf("PRODUCT DETAILS\n\n");

            view_product_details(false, &update_product);

            printf("GETTING NEW DETAILS\n\n");
            get_product_details(&update_product);

            // show new details
            c_header();

            printf("PRODUCT'S UPDATED DETAILS\n\n");

            view_product_details(false, &update_product);

            printf("Are you sure you want to update this product [y/n]? ");
            fgets(buffer, sizeof(buffer), stdin);
            if (sscanf(buffer, "%c", &choice) != 1)
            {
                printf("\nInvalid choice. Press any key to continue..");
            }
            else // update product
            {
                fp_read = fopen("products.txt", "rb");
                fp_write = fopen("updated_products.txt", "wb");

                if (!fp_read || !fp_write)
                {
                    printf("\nAn error occurred. Press any key to continue.");
                }
                else
                {
                    while (fread(&product, sizeof(Product), 1, fp_read) == 1)
                    {
                        fwrite(product.id == product_id ? &update_product : &product, sizeof(Product), 1, fp_write);
                    }

                    fclose(fp_read);
                    fclose(fp_write);

                    // remove olf file
                    if (remove("products.txt") == 0)
                    {
                        if (rename("updated_products.txt", "products.txt") == 0)
                        {
                            printf("\nProduct updated successfully. Press any key to continue.");
                        }
                        else
                        {
                            printf("\nCouldn't update product details. Press any key to go back.");
                        }
                    }
                    else
                    {
                        printf("\nCouldn't update product details. Press any key to go back.");
                    }
                }
            }
        }
    }

    getch();
}

// search product
void search_product()
{
    Product product;
    int id;
    bool product_found = false;

    c_header();

    printf("Enter the product ID : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (sscanf(buffer, "%d", &id) != 1)
    {
        perror("Invalid product ID. Press any key to go back.");
        getch();
        return;
    }

    product_found = fetch_product_details(id, &product);

    if (!product_found)
    {
        printf("\nCouldn't find the product with the ID : %d. Press any key to go back.", id);
    }
    else
    {
        c_header();
        printf("PRODUCT DETAILS\n\n");

        view_product_details(false, &product);

        printf("Press any key to continue.");
    }
    getch();
}

// remove product
void remove_product()
{
    FILE *fp_read, *fp_write;
    Product product;
    int product_id;
    char choice;
    bool product_found;

    c_header();

    printf("Enter the product ID to remove : ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%d", &product_id) != 1)
    {
        printf("\nInvalid product ID. Enter any key to continue.");
    }
    else
    {
        // search product
        product_found = fetch_product_details(product_id, &product);

        if (!product_found)
        {
            printf("\nNo product found with this ID. Press any key to go back.");
        }
        else
        {
            c_header();

            printf("PRODUCT DETAILS\n\n");

            view_product_details(false, &product);

            printf("Are you sure you want to remove this product [y/n]? ");
            fgets(buffer, sizeof(buffer), stdin);
            sscanf(buffer, "%c", &choice);

            if (choice == 'y' || choice == 'Y')
            {
                // proceed product removal
                fp_read = fopen("products.txt", "rb");
                fp_write = fopen("new_products.txt", "wb");

                while (fread(&product, sizeof(Product), 1, fp_read) == 1)
                {
                    if (product.id != product_id)
                    {
                        fwrite(&product, sizeof(Product), 1, fp_write);
                    }
                }

                fclose(fp_read);
                fclose(fp_write);

                // remove old file
                if (remove("products.txt") != 0)
                {
                    perror("Couldn't remove product.");
                }
                else
                {
                    // rename new file
                    if (rename("new_products.txt", "products.txt") == 0)
                    {
                        printf("\nProduct removed successfully. Press any key to continue.");
                    }
                    else
                    {
                        perror("\nProduct couldn't be removed.");
                    }
                }
            }
            else
            {
                printf("\nProduct removal cancelled. Press any key to continue.");
            }
        }
    }

    getch();
}

// get product details
void get_product_details(Product *ptr)
{
    bool valid;

    printf("Name      : ");
    fgets(ptr->name, sizeof(ptr->name), stdin);
    ptr->name[strcspn(ptr->name, "\n")] = '\0';

    do
    {
        valid = false;
        printf("\nPrice     : ");

        if (fgets(buffer, sizeof(buffer), stdin))
        {
            if (sscanf(buffer, "%f", &ptr->price) == 1)
            {
                valid = true;
            }
            else
            {
                printf("\nInvalid product price !\n");
            }
        }
    } while (!valid);

    do
    {
        valid = false;
        printf("\nQuantity  : ");
        if (fgets(buffer, sizeof(buffer), stdin))
        {
            if (sscanf(buffer, "%d", &ptr->quantity) == 1)
            {
                valid = true;
            }
            else
            {
                printf("\nInvalid product quantity!\n");
            }
        }
    } while (!valid);
}

// Sales Management function
void sales_management_menu()
{
    int i;
    char choice;
    char options[3][20] = {
        "Billing & Invoices",
        "Go Back",
    };

    while (1)
    {

        c_header();

        printf("SALES MANAGEMENT MENU\n\n");

        for (i = 0; i < 2; i++)
        {
            c_show_option(i + 1, options[i]);
        }

        printf("\nWhat do you want to do [1-5]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            // billing_and_invoices();
            break;
        case '2':
            return;
        default:
            printf("\nInvalid choice. Press any key to try again.");
            getch();
        }
    }
}

// Employee Management
void employee_management_menu()
{
    int i;
    char choice;
    char options[7][25] = {
        "Add Employee",
        "View Employees",
        "Search Employee",
        "Update Employee Details",
        "Update Employee Password",
        "Remove Employee",
        "Go Back",
    };

    while (1)
    {
        c_header();

        printf("EMPLOYEE MANAGEMENT MENU\n\n");
        for (i = 0; i < 7; i++)
        {
            c_show_option(i + 1, options[i]);
        }

        printf("\nWhat do you want to do [1-6]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            add_employee();
            break;
        case '2':
            view_employees();
            break;
        case '3':
            search_employee();
            break;
        case '4':
            update_employee_details();
            break;
        case '5':
            update_employee_password();
            break;
        case '6':
            remove_employee();
            break;
        case '7':
            return;
            break;
        default:
            printf("\nInvalid choice. Press any key to try again.");
        }
    }
}

// view employees
void view_employees()
{
    int i, employee_count = 0;
    Employee *employees = malloc(sizeof(Employee));

    c_header();

    employee_count = fetch_employees(&employees);

    if (employee_count == 0)
    {
        printf("\nNo employees has been added yet!");
        free(employees);
        getch();
        return;
    }

    printf("S.N.  ID       Name                  Username       Contact Number   Password\n");
    for (i = 0; i < employee_count; i++)
    {
        printf("%-5d %-8d %-10s %-10s %-14s %-16s %s\n", i + 1, employees[i].id, employees[i].first, employees[i].last, employees[i].username, employees[i].contact_number, employees[i].password);
    }

    printf("\nPress any key to go back...");

    free(employees);

    getch();
}

// view employee
void view_employee_details(bool isNew, Employee *emp)
{
    if (!isNew)
    {
        printf("ID             : %d\n\n", emp->id);
    }
    printf("Name           : %s %s\n\n", emp->first, emp->last);
    printf("Username       : %s\n\n", emp->username);
    printf("Password       : %s\n\n", emp->password);
    printf("Contact Number : %s\n\n", emp->contact_number);
}

// get employee details
void get_employee_details(Employee *employee)
{
    printf("\nEnter first name     : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee->first);
    employee->first[strcspn(employee->first, "\n")] = '\0';

    printf("\nEnter last name      : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee->last);
    employee->last[strcspn(employee->last, "\n")] = '\0';

    printf("\nEnter contact number : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee->contact_number);
    employee->contact_number[strcspn(employee->contact_number, "\n")] = '\0';
}

// create new employee account
void add_employee()
{
    FILE *fp;
    Employee employee;

    char choice;
    bool username_exists;

    c_header();

    printf("Enter username       : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee.username);
    employee.username[strcspn(employee.username, "\n")] = '\0';

    username_exists = employee_username_existence(employee.username);

    if (username_exists)
    {
        printf("\n\nSorry, this username is already taken. Press any key to go back.");
        getch();
        return;
    }

    // get password
    printf("\nEnter password       : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee.password);
    employee.password[strcspn(employee.password, "\n")] = '\0';

    get_employee_details(&employee);

    // show employee details
    c_header();

    printf("EMPLOYEE'S DETAILS\n\n");
    printf("Name           : %s %s\n\n", employee.first, employee.last);
    printf("Contact Number : %s\n\n", employee.contact_number);
    printf("Username       : %s\n\n", employee.username);
    printf("Password       : %s\n\n", employee.password);

    // ask for final choice :: add || abort
    printf("\nDo you want to add this employee [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nAdding employee cancelled. Press any key to go back.");
    }
    else
    {
        fp = fopen("employees.txt", "ab");

        if (!fp)
        {
            perror("\nAn error occurred!");
            getch();
            return;
        }

        employee.id = generate_employee_id(); // generating unique employee id

        if (fwrite(&employee, sizeof(Employee), 1, fp) == 1)
        {
            printf("\n\nNew employee account added successfully!");
        }
        else
        {
            perror("\n\nNew employee account couldn't be added!");
        }

        fclose(fp);
    }

    getch();
}

// search employee
void search_employee()
{
    int id;
    bool exmployee_exists;
    Employee employee;

    c_header();

    printf("Enter the employee id to search : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (sscanf(buffer, "%d", &id) != 1)
    {
        printf("\nInvalid product ID. Press any key to go back.");
    }
    else
    {
        exmployee_exists = fetch_employee(id, &employee);

        if (!exmployee_exists)
        {
            printf("\nNo employee found with the ID : %d. Press any key to go back.", id);
        }
        else
        {
            c_header();

            printf("EMPLOYEE DETAILS\n\n");
            view_employee_details(false, &employee);

            printf("Press any key to go back.");
        }
    }

    getch();
}

// update employee details
void update_employee_details()
{
    char choice;
    int i, employee_count, employee_id;
    bool id_exists, username_exists;

    FILE *fp_old, *fp_new;

    Employee old_employee, *employees = NULL;

    employee_count = fetch_employees(&employees);

    c_header();

    if (employee_count == 0)
    {
        printf("No employees has been added yet! Press any key to go back.");
    }
    else
    {
        printf("\nEnter an employee ID to update employee password : ");
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d", &employee_id) != 1)
        {
            printf("\nInvalid product ID. Press any key to go back.");
        }
        else
        {
            // check for the existence of the employee
            id_exists = fetch_employee(employee_id, &old_employee);

            if (!id_exists)
            {
                printf("\n\nCouldn't find employee ID. Press any key to go back.");
            }
            else
            {
                // show employee details
                c_header();

                printf("PRODUCT DETAILS \n\n");
                view_employee_details(false, &old_employee);

                // ask for admin's choice
                printf("Are you sure you want to update the password of this employee [y/n]? ");
                fgets(buffer, sizeof(buffer), stdin);
                sscanf(buffer, "%c", &choice);

                if (choice != 'y' && choice != 'Y')
                {
                    printf("\nEmployee password updation cancelled. Press any key to go back.");
                }
                else
                {
                    // get employee details
                    printf("\nEnter username   : ");
                    fgets(buffer, sizeof(buffer), stdin);
                    sscanf(buffer, "%s", old_employee.username);
                    old_employee.username[strcspn(old_employee.username, "\n")] = '\0';

                    username_exists = employee_username_existence(old_employee.username);

                    if (username_exists)
                    {
                        printf("\nThis username is not available. Press any key to continue.");
                        getch();
                        return;
                    }

                    get_employee_details(&old_employee); // get_employee_details();

                    // ask if the user want to update password
                    printf("\nAre you sure you want to update employee details [y/n]? ");
                    fgets(buffer, sizeof(buffer), stdin);
                    sscanf(buffer, "%c", &choice);

                    if (choice != 'y' && choice != 'Y')
                    {
                        printf("\nEmployee detail updatation cancelled.");
                    }
                    else
                    {
                        fp_old = fopen("employees.txt", "rb");
                        fp_new = fopen("new_employees.txt", "wb");

                        if (!fp_old || !fp_new)
                        {
                            printf("Couldn't update employee password. Press any key to go back.");
                        }
                        else
                        {
                            for (i = 0; i < employee_count; i++)
                            {
                                if (employee_id != (employees + i)->id) // copy only the unmateched employee account
                                {
                                    fwrite(employees + i, sizeof(Employee), 1, fp_new);
                                }
                                else
                                {
                                    // strcpy((employees + i)->password, new_password);
                                    fwrite(employees + i, sizeof(Employee), 1, fp_new);
                                }
                            }

                            fclose(fp_old);
                            fclose(fp_new);

                            if (remove("employees.txt") == 0) // delete old file
                            {
                                // rename new file same as old file
                                if (rename("new_employees.txt", "employees.txt") == 0)
                                {
                                    printf("\nEmployee details updated successfully. Press any key to go back.");
                                }
                                else
                                {
                                    printf("\nEmployee details couldn't be updated. Press any key to continue.");
                                }
                            }
                            else
                            {
                                remove("new_employees.txt"); // remove new file
                                printf("\nEmployee details couldn't be updated. Press any key to continue.");
                            }
                        }
                    }
                }
            }
        }
    }
    getch();
}

// change employee password
void update_employee_password()
{
    char choice, new_password[30];
    int i, employee_count, employee_id;
    bool id_exists = false;

    FILE *fp_old, *fp_new;

    Employee old_employee, *employees = NULL;

    employee_count = fetch_employees(&employees);

    c_header();

    if (employee_count == 0)
    {
        printf("No employees has been added yet! Press any key to go back.");
    }
    else
    {
        printf("\nEnter an employee ID to update employee password : ");
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d", &employee_id) != 1)
        {
            printf("\nInvalid product ID. Press any key to go back.");
        }
        else
        {
            id_exists = fetch_employee(employee_id, &old_employee); // check for the existence of the product

            if (!id_exists)
            {
                printf("\n\nCouldn't find employee ID. Press any key to go back.");
            }
            else
            {
                // show employee details
                c_header();

                printf("PRODUCT DETAILS \n\n");
                view_employee_details(false, &old_employee);

                // ask for user's choice
                printf("Are you sure you want to update the password of this employee [y/n]? ");
                fgets(buffer, sizeof(buffer), stdin);
                sscanf(buffer, "%c", &choice);

                if (choice != 'y' && choice != 'Y')
                {
                    printf("\nEmployee password updation cancelled. Press any key to go back.");
                }
                else
                {
                    // get new password
                    printf("\nEnter new password : ");
                    fgets(buffer, sizeof(buffer), stdin);
                    sscanf(buffer, "%s", new_password);

                    // ask if the user want to update password
                    printf("\nAre you sure you want to update password [y/n]? ");
                    fgets(buffer, sizeof(buffer), stdin);
                    sscanf(buffer, "%c", &choice);

                    if (choice != 'y' && choice != 'Y')
                    {
                        printf("\nEmployee password updation cancelled. Press any key to go back.");
                    }
                    else
                    {
                        fp_old = fopen("employees.txt", "rb");
                        fp_new = fopen("new_employees.txt", "wb");

                        if (!fp_old || !fp_new)
                        {
                            printf("Couldn't update employee password. Press any key to go back.");
                        }
                        else
                        {
                            for (i = 0; i < employee_count; i++)
                            {
                                if (employee_id != (employees + i)->id) // copy only the unmateched employee account
                                {
                                    fwrite(employees + i, sizeof(Employee), 1, fp_new);
                                }
                                else
                                {
                                    strcpy((employees + i)->password, new_password);
                                    fwrite(employees + i, sizeof(Employee), 1, fp_new);
                                }
                            }

                            fclose(fp_old);
                            fclose(fp_new);

                            // delete old file
                            if (remove("employees.txt") != 0)
                            {
                                remove("new_employees.txt"); // remove new file
                                printf("\nEmployee account password couldn't be updated. Press any key to continue.");
                            }
                            else
                            {
                                // rename new file same as old file
                                if (rename("new_employees.txt", "employees.txt") != 0)
                                {
                                    printf("\nEmployee account password couldn't be updated. Press any key to continue.");
                                }
                                else
                                {
                                    printf("\nEmployee account password updated successfully. Press any key to go back.");
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    getch();
}

// remove employee account
void remove_employee()
{
    char choice;
    int i, employee_count, employee_id;
    bool id_exists = false;
    FILE *fp_old, *fp_new;
    Employee employee, *employees = NULL;

    employee_count = fetch_employees(&employees);

    c_header();

    if (employee_count == 0)
    {
        printf("No employees has been added yet! Press any key to go back.");
        getch();
        return;
    }

    printf("\nEnter employee id to remove : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (sscanf(buffer, "%d", &employee_id) != 1)
    {
        printf("\nInvalid employee ID. Press any key to continue.");
    }
    else
    {
        id_exists = fetch_employee(employee_id, &employee);

        if (!id_exists)
        {
            printf("\n\nCouldn't find employee with the provided ID. Press any key to go back.");
            getch();
            return;
        }

        // show employee details
        c_header();

        printf("EMPLOYEE'S DETAILS\n\n");
        printf("Name           : %s %s\n\n", employee.first, employee.last);
        printf("Username       : %s\n\n", employee.username);
        printf("Password       : %s\n\n", employee.password);
        printf("Contact Number : %s\n\n", employee.contact_number);

        printf("Are you sure you want to remove this emplopyee [y/n]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            printf("\nEmployment removal cancelled. Press any key to go back.");
            getch();
            return;
        }

        // delete employee account
        fp_old = fopen("employees.txt", "rb");
        fp_new = fopen("new_employees.txt", "wb");

        if (!fp_old || !fp_new)
        {
            printf("Couldn't remove product.");
        }
        else
        {
            for (i = 0; i < employee_count; i++)
            {
                if (employee_id != (employees + i)->id)
                {
                    fwrite(employees + i, sizeof(Employee), 1, fp_new);
                }
            }

            fclose(fp_old);
            fclose(fp_new);

            // delete old file
            if (remove("employees.txt") == 0)
            {
                // rename new file same as old file
                if (rename("new_employees.txt", "employees.txt") == 0)
                {
                    printf("\nEmployee removed successfully!");
                }
                else
                {
                    printf("\nCouldn't remove an employee.");
                }
            }
            else
            {
                remove("new_employees.txt"); // remove new file
                printf("\nCouldn't remove an employee.");
            }
        }
    }
    getch();
}

// generate unique employee id
int generate_employee_id()
{
    Employee *employees = NULL;

    int i, unique_id = 0, employee_count;
    bool id_exists, unique_id_generated = false;

    // fetch employees
    employee_count = fetch_employees(&employees);

    while (!unique_id_generated)
    {
        id_exists = false;
        unique_id = rand() % 37768 + 1;

        for (i = 0; i < employee_count; i++)
        {
            if (employees[i].id == unique_id)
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

    free(employees);

    return unique_id;
}

// check for the existence of the employee username
bool employee_username_existence(char new_username[30])
{
    Employee *employees;
    bool availability = false;
    int i, employee_count = fetch_employees(&employees);

    if (employee_count > 0)
    {
        for (i = 0; i < employee_count; i++)
        {
            if (strcmp(employees[i].username, new_username) == 0)
            {
                availability = true;
                break;
            }
        }
    }

    return availability;
}

// check for the existence of the employee id
bool employee_id_existence(int id)
{
    Employee *employees;
    bool availability = false;
    int i, employee_count = fetch_employees(&employees);

    if (employee_count > 0)
    {
        for (i = 0; i < employee_count; i++)
        {
            if (employees[i].id == id)
            {
                availability = true;
                break;
            }
        }
    }

    return availability;
}

// fetch all employees
int fetch_employees(Employee **employees)
{
    int employee_count = 0;
    FILE *fp = fopen("employees.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    *employees = NULL; // start with NULL

    while (1)
    {
        Employee *temp = realloc(*employees, (employee_count + 1) * sizeof(Employee));

        if (!temp)
        {
            perror("\nMemory allocation failed!");
            fclose(fp);
            return employee_count;
        }

        *employees = temp;

        if (fread(&(*employees)[employee_count], sizeof(Employee), 1, fp) != 1)
        {
            break; // reached EOF or error
        }

        employee_count++;
    }

    fclose(fp);

    return employee_count;
}

// fetch employee
bool fetch_employee(int id, Employee *emp)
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

// Finance & Reporting
void finance_and_reporting_menu()
{
    int i;
    char choice;
    char options[2][20] = {
        "Show Sales Report",
        "Go Back",
    };

    c_header();

    printf("FINANCE & REPORTING MENU\n\n");

    for (i = 0; i < 2; i++)
    {
        c_show_option(i + 1, options[i]);
    }

    printf("\nYour choice [1-2] : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%c", &choice);

    getch();
}

// Security & Settings
void security_and_settings_menu()
{
    int i;
    char choice;
    char options[3][11] = {
        "My Profile",
        "Shop",
        "Go Back",
    };

    while (1)
    {
        c_header();

        printf("SECURITY & SETTINGS\n\n");

        for (i = 0; i < 3; i++)
        {
            c_show_option(i + 1, options[i]);
        }

        printf("\nWhat do you want to do [1-3]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c", &choice);

        switch (choice)
        {
        case '1':
            admin_menu();
            break;
        case '2':
            shop_menu();
            break;
        case '3':
            return;
        default:
            printf("\nInvalid choice. Press any key to try again!");
        }
    }
}