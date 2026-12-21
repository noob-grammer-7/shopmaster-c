#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stddef.h>

// data files :: all binary, kept in the data folder (run the programs from the project root)
#define DATA_DIR "data/"
#define ADMIN_FILE DATA_DIR "admin.dat"
#define SHOP_FILE DATA_DIR "shop.dat"
#define EMPLOYEES_FILE DATA_DIR "employees.dat"
#define PRODUCTS_FILE DATA_DIR "products.dat"
#define SOLD_PRODUCTS_FILE DATA_DIR "sold_products.dat"
#define SALES_FILE DATA_DIR "sales_log.dat"
#define CUSTOMERS_FILE DATA_DIR "customers.dat"

// temporary files used while rewriting a data file
#define ADMIN_TEMP_FILE DATA_DIR "admin.tmp"
#define SHOP_TEMP_FILE DATA_DIR "shop.tmp"
#define EMPLOYEES_TEMP_FILE DATA_DIR "employees.tmp"
#define PRODUCTS_TEMP_FILE DATA_DIR "products.tmp"
#define CUSTOMERS_TEMP_FILE DATA_DIR "customers.tmp"

#define BUFFER_SIZE 50

extern const char app_name[];   // application name shown in the header
extern char buffer[BUFFER_SIZE]; // shared console input buffer

enum MessageType
{
    info = 1,
    success = 2,
    failure = 4,
    warning = 6,
    standard = 7,
};

// screen
void common_clear_screen();                                  // clear screen
void common_new_line(int);                                   // new line
void common_header();                                        // common header
void common_show_option(int, const char *);                  // show a menu option
void show_message(enum MessageType, char *, bool, int, int); // show coloured message

// text
void capitalize_first_character(char *); // capitalize first character
void get_word_case(char *);              // capitalize every word

// input
void read_line(char *, int); // read a line without the newline; ends the program if input is closed
bool read_int(int *);        // read a whole number
bool read_decimal(double *); // read a decimal number
char read_menu_choice();     // read a one-character menu choice
void wait_for_enter();       // wait for the enter key

// money
double round_money(double); // round to 2 decimals
bool confirm(const char *);  // ask a yes/no question
void read_password(char *, int); // read a password, showing * for each character

// storage
bool ensure_data_dir();                              // create the data folder if missing
bool replace_file(const char *temp, const char *path); // swap a rewritten temp file into place

// passwords :: stored encrypted, decrypted only after reading
void encrypt_password(char *, size_t); // encrypt a password field in place
void decrypt_password(char *, size_t); // decrypt a password field in place

#endif
