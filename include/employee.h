#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <stdbool.h>

typedef struct
{
    int id;
    bool isActive;
    char username[30];
    char password[30]; // encrypted on disk
    char contact_number[15];

    struct
    {
        char first[10];
        char last[10];
    };
} Employee;

void add_employee();                          // add employee
void get_employee_details(Employee *);        // get employee details
bool employee_username_existence(char *);     // check for the existence employee username
int generate_employee_id();                   // generate employee id
bool employee_id_existence(int id);           // check for the existence employee id
int log_in_employee();                        // login
void search_employee();                       // search employee
void remove_employee();                       // remove employee
void employee_profile(int);                   // employee profile
void view_employee_details(bool, Employee *); // view employee
void update_employee_details();               // update employee's details
void update_employee_password();              // update employee's password
void view_employees();                        // view employees

// storage :: passwords are decrypted on fetch and encrypted on save
bool fetch_employee(int, Employee *);       // fetch employee
int fetch_employees(Employee **);           // fetch employees
bool append_employee(const Employee *);     // add an employee record
bool save_employees(const Employee *, int); // rewrite the employee file

#endif
