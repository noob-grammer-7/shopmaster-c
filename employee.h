#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <conio.h>

#ifndef EMPLOYEE_H
#define EMPLOYEE_H

// variables
char buffer[50];

typedef struct
{
    int id;
    bool isActive;
    char username[30];
    char password[30];
    char contact_number[15];

    struct
    {
        char first[10];
        char last[10];
    };
} Employee;

// functions
void add_employee();                          // add employee
void get_employee_details(Employee *);        // get employee details
bool employee_username_existence(char[30]);   // check for the existence employee username
int generate_employee_id();                   // generate employee id
bool employee_id_existence(int id);           // check for the existence employee id
int log_in_employee();                        // login
void search_employee();                       // search employee
void remove_employee();                       // remove employee
void employee_profile(int);                   // employee profile
void view_employee_details(bool, Employee *); // view employee
void update_employee_details();               // update employee's details
void update_employee_password();              // update employee's password
bool fetch_employee(int, Employee *);         // fetch employee
int fetch_employees(Employee **);             // fetch employees
void view_employees();                        // view employees

// add employee
void add_employee()
{
    char choice;
    bool username_exists;

    FILE *fp;
    Employee employee;

    common_header();

    // get username
    printf("Enter username       : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee.username);

    username_exists = employee_username_existence(employee.username); // check for the existence of the username

    if (username_exists)
    {
        printf("\n\nSorry, this username is already taken. Press enter key to continue.");
        getchar();
        return;
    }

    // get password
    printf("\nEnter password       : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee.password);

    get_employee_details(&employee); // get other details

    common_header();
    printf("EMPLOYEE'S DETAILS\n\n");
    view_employee_details(true, &employee); // show employee details

    // ask for final choice :: add || abort
    printf("\nDo you want to add this employee [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nAdding employee cancelled. Press enter key to continue.");
        getchar();
        return;
    }

    fp = fopen("employees.txt", "ab");

    if (!fp)
    {
        perror("\nAn error occurred!");
        getchar();
        return;
    }

    employee.id = generate_employee_id(); // generate unique employee id

    if (fwrite(&employee, sizeof(Employee), 1, fp))
    {
        printf("\n\nNew employee added successfully. Press enter key to continue.");
    }
    else
    {
        printf("\n\nEmployee couldn't be added. Press enter key to contnue.");
    }

    fclose(fp);

    getchar();
}

// get employee details
void get_employee_details(Employee *employee)
{
    // first name
    printf("\nEnter first name     : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee->first);
    strlwr(employee->first);

    // last name
    printf("\nEnter last name      : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", employee->last);
    strlwr(employee->last);

    // contact number
    printf("\nEnter contact number : ");
    fgets(employee->contact_number, sizeof(employee->contact_number), stdin);
    employee->contact_number[strcspn(employee->contact_number, "\n")] = '\0';
}

// check for the existence of the employee username
bool employee_username_existence(char new_username[30])
{
    Employee *employees = NULL;

    bool availability = false;
    int i, employee_count = fetch_employees(&employees); // fetch employees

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
        free(employees);
    }

    return availability;
}

// generate unique employee id
int generate_employee_id()
{
    bool id_generated = false;
    int i, unique_id = 0, employee_count;

    Employee *employees = NULL;

    employee_count = fetch_employees(&employees); // fetch employees

    while (!id_generated)
    {
        id_generated = true;
        unique_id = rand() % 37768 + 1;

        for (i = 0; i < employee_count; i++)
        {
            if (employees[i].id == unique_id)
            {
                id_generated = false;
                break;
            }
        }
    };

    free(employees);

    return unique_id;
}

// check for the existence of the employee id
bool employee_id_existence(int id)
{
    Employee *employees;

    bool availability = false;
    int i, employee_count;

    employee_count = fetch_employees(&employees); // fetch employees & employee count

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
        free(employees);
    }

    return availability;
}

// login
int log_in_employee()
{
    char choice;
    int i, id = 0, try_count = 0, employees_count;
    bool employee_existence = false;

    Employee employee, *employees;

    employees_count = fetch_employees(&employees); // fetch all employees

    if (employees_count == 0)
    {
        printf("\nSystem has not been set yet!\n");
        getchar();
        return id;
    }

    while (try_count < 3)
    {
        try_count++;
        common_header();

        printf("EMPLOYEE LOGIN\n\n");

        // get username
        printf("Username : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%s", employee.username);
        employee.username[strcspn(employee.username, "\n")] = '\0';

        // get password
        printf("\nPassword : ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%s", employee.password);
        employee.password[strcspn(employee.password, "\n")] = '\0';

        for (i = 0; i < employees_count; i++)
        {
            if (strcmp(employees[i].username, employee.username) == 0 && strcmp(employees[i].password, employee.password) == 0)
            {
                id = employees[i].id;
                employee_existence = true;
                break;
            }
        }

        if (employee_existence)
        {
            break;
        }
        else
        {
            printf("\nInvalid Credentials!\n");

            if (try_count < 3)
            {
                printf("\nDo you want to try again [y/n]? ");
                fgets(buffer, sizeof(buffer), stdin);
                sscanf(buffer, " %c", &choice);

                if (choice != 'y' && choice != 'Y')
                {
                    break;
                }
            }
            else
            {
                printf("\nYou entered your credentials incorrectly 3 times.\n\nExiting the program.\n");
                getchar();
                exit(1);
            }
        }
    }

    return id;
}

// search employee
void search_employee()
{
    int emp_id;
    bool exmployee_exists;
    Employee employee;

    common_header();

    printf("SEARCH EMPLOYEE\n\n");

    printf("Enter the employee id to search : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &emp_id))
    {
        printf("\nInvalid product ID. Press enter key to continue.");
    }
    else
    {
        exmployee_exists = fetch_employee(emp_id, &employee); // check the existence of the employee id

        if (!exmployee_exists)
        {
            printf("\nNo employee found with the ID : %d. Press enter key to continue.", emp_id);
        }
        else
        {
            common_header();

            printf("EMPLOYEE DETAILS\n\n");
            view_employee_details(false, &employee); // view employee details

            printf("Press enter key to continue.");
        }
    }

    getchar();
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

    common_header();

    printf("EMPLOYEES\n\n");

    if (employee_count == 0)
    {
        printf("No employee has been added yet. Press enter key to continue.");
        getchar();
        return;
    }

    printf("\nEnter employee id to remove : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &employee_id))
    {
        printf("\nInvalid employee ID. Press enter key to continue.");
    }
    else
    {
        id_exists = fetch_employee(employee_id, &employee); // fetch employee if exists

        if (!id_exists)
        {
            printf("\n\nCouldn't find employee with the provided ID. Press enter key to continue.");
            free(employees);
            getchar();
            return;
        }

        // show employee details
        common_header();

        printf("EMPLOYEE'S DETAILS\n\n");
        view_employee_details(false, &employee);

        printf("Are you sure you want to remove this emplopyee [y/n]? ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, " %c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            printf("\nEmployment removal cancelled. Press enter key to continue.");
            free(employees);
            getchar();
            return;
        }

        // delete employee account
        fp_old = fopen("employees.txt", "rb");
        fp_new = fopen("new_employees.txt", "wb");

        if (!fp_old || !fp_new)
        {
            if (fp_old)
            {
                fclose(fp_old);
            }

            if (fp_new)
            {
                fclose(fp_new);
            }

            printf("Couldn't remove product.");
            free(employees);
            getchar();
            return;
        }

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

        free(employees);
    }

    getchar();
}

// employee profile
void employee_profile(int id)
{
    Employee employee;

    bool employee_exists;

    common_header();

    printf("YOUR DETAILS\n\n");

    employee_exists = fetch_employee(id, &employee); // fetch employee if exists

    if (employee_exists)
    {
        view_employee_details(false, &employee);
        printf("Enter any key to continue.");
    }
    else
    {
        printf("Couldn't find your details. Press enter key to continue.");
    }

    getchar();
}

// view employee
void view_employee_details(bool isNew, Employee *emp)
{
    if (!isNew)
    {
        printf("ID             : %d\n\n", emp->id);
    }

    capitalize_first_character(emp->first);
    capitalize_first_character(emp->last);

    printf("Name           : %s %s\n\n", emp->first, emp->last);
    printf("Username       : %s\n\n", emp->username);
    printf("Password       : %s\n\n", emp->password);
    printf("Contact Number : %s\n\n", emp->contact_number);
}

// update employee details
void update_employee_details()
{
    char choice;
    int i, employee_count, employee_id;
    bool id_exists, username_exists;

    FILE *fp_old, *fp_new;
    Employee old_employee, *employees = NULL;

    employee_count = fetch_employees(&employees); // fetch all employees and count the number

    common_header();

    if (employee_count == 0)
    {
        printf("No employees has been added yet! Press enter key to continue.");
        getchar();
        return;
    }

    printf("\nEnter an employee ID to update employee password : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &employee_id))
    {
        printf("\nInvalid product ID. Press enter key to continue.");
        free(employees);
        getchar();
        return;
    }

    // check for the existence of the employee
    id_exists = fetch_employee(employee_id, &old_employee);

    if (!id_exists)
    {
        printf("\n\nCouldn't find employee ID. Press enter key to continue.");
        free(employees);
        getchar();
        return;
    }

    // show employee details
    common_header();

    printf("PRODUCT DETAILS \n\n");
    view_employee_details(false, &old_employee); // view employee's old details

    // ask for admin's choice
    printf("Are you sure you want to update the password of this employee [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nEmployee password updation cancelled. Press enter key to continue.");
        getchar();
        return;
    }

    // get employee details
    printf("\nEnter username   : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", old_employee.username);
    old_employee.username[strcspn(old_employee.username, "\n")] = '\0';

    username_exists = employee_username_existence(old_employee.username);

    if (username_exists)
    {
        printf("\nThis username is not available. Press enter key to continue.");
        free(employees);
        getchar();
        return;
    }

    get_employee_details(&old_employee); // get employee details

    // ask if the user want to update password
    printf("\nAre you sure you want to update employee details [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nEmployee detail updatation cancelled.");
        free(employees);
        getchar();
        return;
    }

    // proceed detail updation
    fp_old = fopen("employees.txt", "rb");
    fp_new = fopen("new_employees.txt", "wb");

    if (!fp_old || !fp_new)
    {
        if (fp_old)
        {
            fclose(fp_old);
        }

        if (fp_new)
        {
            fclose(fp_new);
        }

        printf("\nCouldn't update employee password. Press enter key to continue.");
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
                fwrite(&old_employee, sizeof(Employee), 1, fp_new);
            }
        }

        fclose(fp_old);
        fclose(fp_new);

        if (remove("employees.txt") == 0) // delete old file
        {
            // rename new file same as old file
            if (rename("new_employees.txt", "employees.txt") == 0)
            {
                printf("\nEmployee details updated successfully. Press enter key to continue.");
            }
            else
            {
                printf("\nEmployee details couldn't be updated. Press enter key to continue.");
            }
        }
        else
        {
            remove("new_employees.txt"); // remove new file
            printf("\nEmployee details couldn't be updated. Press enter key to continue.");
        }
    }

    free(employees);

    getchar();
}

// change employee password
void update_employee_password()
{
    char choice, new_password[30];
    int i, employee_count, employee_id;
    bool id_exists = false;

    FILE *fp_old, *fp_new;

    Employee old_employee, *employees = NULL;

    employee_count = fetch_employees(&employees); // fetch all employees and count the number

    common_header();

    if (employee_count == 0)
    {
        printf("No employees has been added yet! Press enter key to continue.");
        getchar();
        return;
    }

    printf("\nEnter an employee ID to update employee password : ");
    fgets(buffer, sizeof(buffer), stdin);

    if (!sscanf(buffer, "%d", &employee_id))
    {
        printf("\nInvalid product ID. Press enter key to continue.");
        free(employees);
        getchar();
        return;
    }

    id_exists = fetch_employee(employee_id, &old_employee); // check for the existence of the product

    if (!id_exists)
    {
        printf("\n\nCouldn't find employee ID. Press enter key to continue.");
        free(employees);
        getchar();
        return;
    }

    // show employee details
    common_header();

    printf("EMPLOYEE DETAILS \n\n");
    view_employee_details(false, &old_employee); // view employee details

    // ask for user's choice
    printf("Are you sure you want to update the password of this employee [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nEmployee password updation cancelled. Press enter key to continue.");
        free(employees);
        getchar();
        return;
    }

    // get new password
    printf("\nEnter new password : ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%s", new_password);

    // ask if the user want to update password
    printf("\nAre you sure you want to update password [y/n]? ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        printf("\nEmployee password updation cancelled. Press enter key to continue.");
        free(employees);
        getchar();
        return;
    }

    // proceed password updation
    fp_old = fopen("employees.txt", "rb");
    fp_new = fopen("new_employees.txt", "wb");

    if (!fp_old || !fp_new)
    {
        if (fp_old)
        {
            fclose(fp_old);
        }

        if (fp_new)
        {
            fclose(fp_new);
        }

        printf("\nCouldn't update employee password. Press enter key to continue.");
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
                strcpy((employees + i)->password, new_password); // copy new password
                fwrite(employees + i, sizeof(Employee), 1, fp_new);
            }
        }

        fclose(fp_old);
        fclose(fp_new);

        // delete old file
        if (remove("employees.txt") != 0)
        {
            remove("new_employees.txt"); // remove new file
            printf("\nEmployee account password couldn't be updated. Press enter key to continue.");
        }
        else
        {
            // rename new file same as old file
            if (rename("new_employees.txt", "employees.txt") != 0)
            {
                printf("\nEmployee account password couldn't be updated. Press enter key to continue.");
            }
            else
            {
                printf("\nEmployee account password updated successfully. Press enter key to continue.");
            }
        }
    }

    free(employees);

    getchar();
}

// fetch employee
bool fetch_employee(int id, Employee *emp)
{
    bool employee_found = false;

    Employee temp;

    FILE *fp = fopen("employees.txt", "rb");

    if (!fp)
    {
        return employee_found;
    }

    while (fread(&temp, sizeof(Employee), 1, fp))
    {
        if (temp.id == id)
        {
            employee_found = true;
            *emp = temp;
            break;
        }
    }

    fclose(fp);

    return employee_found;
}

// fetch all employee
int fetch_employees(Employee **employees)
{
    int employee_count = 0;

    Employee *tmp;

    FILE *fp = fopen("employees.txt", "rb");

    if (!fp)
    {
        return 0;
    }

    *employees = NULL; // start with NULL

    while (1)
    {
        tmp = realloc(*employees, (employee_count + 1) * sizeof(Employee));

        if (!tmp)
        {
            fclose(fp);
            return 0;
        }

        *employees = tmp;

        if (!fread(&(*employees)[employee_count], sizeof(Employee), 1, fp))
        {
            break; // reached EOF or error
        }

        employee_count++;
    }

    fclose(fp);

    return employee_count;
}

// view employees
void view_employees()
{
    char full_name[22];

    int i, employee_count = 0;

    Employee *employees = NULL;

    common_header();

    employee_count = fetch_employees(&employees);

    if (employee_count == 0)
    {
        printf("\nNo employees has been added yet!");
        free(employees);
        getchar();
        return;
    }

    printf("%-5s %-8s %-20s %-14s %-16s %s\n", "S.N.", "ID", "Name", "Username", "Contact Number", "Password");
    for (i = 0; i < employee_count; i++)
    {
        capitalize_first_character(employees[i].first);
        capitalize_first_character(employees[i].last);

        strcpy(full_name, employees[i].first);
        strcat(full_name, " ");
        strcat(full_name, employees[i].last);

        printf("%-5d %-8d %-20s %-14s %-16s %s\n", i + 1, employees[i].id, full_name, employees[i].username, employees[i].contact_number, employees[i].password);
    }

    printf("\nPress enter key to continue...");

    free(employees);

    getchar();
}

#endif