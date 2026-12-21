#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "employee.h"
#include "common.h"

// add employee
void add_employee()
{
    char choice;
    bool username_exists;

    Employee employee = {0}; // no leftover memory is written to the file

    common_header();

    printf("ADD NEW EMPLOYEE\n\n");

    // get username
    printf("Enter username       : ");
    read_line(buffer, sizeof(buffer));
    employee.username[0] = '\0';
    sscanf(buffer, "%29s", employee.username);

    if (employee.username[0] == '\0')
    {
        show_message(warning, "Username can't be empty!", true, 1, 2);
        wait_for_enter();
        return;
    }

    username_exists = employee_username_existence(employee.username); // check for the existence of the username

    if (username_exists)
    {
        show_message(failure, "Sorry, this username is already taken!", true, 1, 2);
        wait_for_enter();
        return;
    }

    // get password
    printf("\nEnter password       : ");
    read_password(employee.password, sizeof(employee.password));

    if (employee.password[0] == '\0')
    {
        show_message(warning, "Password can't be empty!", true, 1, 2);
        wait_for_enter();
        return;
    }

    get_employee_details(&employee); // get other details

    common_header();
    printf("EMPLOYEE'S DETAILS\n\n");
    view_employee_details(true, &employee); // show employee details

    // ask for final choice :: add || abort
    printf("Do you want to add this employee [y/n]? ");
    choice = '\0';
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Adding employee cancelled.", true, 1, 2);
        wait_for_enter();
        return;
    }

    employee.id = generate_employee_id(); // generate unique employee id
    employee.isActive = true;

    if (append_employee(&employee))
    {
        show_message(success, "New employee added successfully.", true, 1, 2);
    }
    else
    {
        show_message(failure, "Employee couldn't be added!", true, 1, 2);
    }

    wait_for_enter();
}

// get employee details
void get_employee_details(Employee *employee)
{
    // first name
    printf("\nEnter first name     : ");
    read_line(buffer, sizeof(buffer));
    employee->first[0] = '\0';
    sscanf(buffer, "%9s", employee->first);
    strlwr(employee->first);

    // last name
    printf("\nEnter last name      : ");
    read_line(buffer, sizeof(buffer));
    employee->last[0] = '\0';
    sscanf(buffer, "%9s", employee->last);
    strlwr(employee->last);

    // contact number
    printf("\nEnter contact number : ");
    read_line(employee->contact_number, sizeof(employee->contact_number));
}

// check for the existence of the employee username
bool employee_username_existence(char *new_username)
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

    Employee employee, *employees = NULL;

    employees_count = fetch_employees(&employees); // fetch all employees

    if (employees_count == 0)
    {
        common_header();
        show_message(warning, "System has not been set yet!", true, 1, 2);
        wait_for_enter();
        return id;
    }

    while (try_count < 3)
    {
        try_count++;
        common_header();

        printf("EMPLOYEE LOGIN\n\n");

        // get username
        printf("Username : ");
        read_line(buffer, sizeof(buffer));
        employee.username[0] = '\0';
        sscanf(buffer, "%29s", employee.username);
        employee.username[strcspn(employee.username, "\n")] = '\0';

        // get password
        printf("\nPassword : ");
        read_password(employee.password, sizeof(employee.password));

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
            show_message(failure, "Invalid Credentials!", false, 1, 2);

            if (try_count < 3)
            {
                printf("Do you want to try again [y/n]? ");
                choice = '\0';
                read_line(buffer, sizeof(buffer));
                sscanf(buffer, " %c", &choice);

                if (choice != 'y' && choice != 'Y')
                {
                    break;
                }
            }
            else
            {
                show_message(failure, "You entered your credentials incorrectly 3 times.", false, 1, 2);
                show_message(info, "Exiting the program.", true, 1, 2);
                free(employees);
                wait_for_enter();
                exit(1);
            }
        }
    }

    free(employees);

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
    
    if (!read_int(&emp_id))
    {
        show_message(warning, "Invalid employee ID!", true, 1, 2);
    }
    else
    {
        exmployee_exists = fetch_employee(emp_id, &employee); // check the existence of the employee id

        if (!exmployee_exists)
        {
            show_message(warning, "Couldn't find employee with this ID.", true, 1, 2);
        }
        else
        {
            common_header();

            printf("EMPLOYEE DETAILS\n\n");
            view_employee_details(false, &employee); // view employee details

            printf("\nPress enter key to continue.");
        }
    }

    wait_for_enter();
}

// remove employee account
void remove_employee()
{
    char choice;
    int i, j, employee_count, employee_id;
    bool id_exists = false;

    Employee employee, *employees = NULL;

    employee_count = fetch_employees(&employees);

    common_header();

    printf("REMOVE EMPLOYEE\n");

    if (employee_count == 0)
    {
        show_message(info, "No employee has been added yet!", true, 1, 2);
        wait_for_enter();
        return;
    }

    printf("\nEnter employee id to remove : ");
    
    if (!read_int(&employee_id))
    {
        show_message(failure, "Invalid employee ID!", true, 1, 2);
    }
    else
    {
        id_exists = fetch_employee(employee_id, &employee); // fetch employee if exists

        if (!id_exists)
        {
            show_message(warning, "Couldn't find employee with the provided ID!", true, 1, 2);
            free(employees);
            wait_for_enter();
            return;
        }

        // show employee details
        common_header();

        printf("EMPLOYEE'S DETAILS\n\n");
        view_employee_details(false, &employee);

        printf("Are you sure you want to remove this emplopyee [y/n]? ");
        choice = '\0';
        read_line(buffer, sizeof(buffer));
        sscanf(buffer, " %c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            show_message(warning, "Employment removal cancelled!", true, 1, 2);
            free(employees);
            wait_for_enter();
            return;
        }

        // delete employee account :: drop it from the list, then save the list
        for (i = 0, j = 0; i < employee_count; i++)
        {
            if (employees[i].id != employee_id)
            {
                employees[j++] = employees[i];
            }
        }

        if (save_employees(employees, j))
        {
            show_message(success, "Employee removed successfully!", true, 1, 2);
        }
        else
        {
            show_message(failure, "Couldn't remove an employee!", true, 1, 2);
        }
    }

    free(employees);

    wait_for_enter();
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
        printf("\nPress enter key to continue.");
    }
    else
    {
        show_message(warning, "Couldn't find your details!", true, 1, 2);
    }

    wait_for_enter();
}

// view employee
void view_employee_details(bool isNew, Employee *emp)
{
    if (!isNew)
    {
        printf("ID                :: %d\n\n", emp->id);
    }

    capitalize_first_character(emp->first);
    capitalize_first_character(emp->last);

    printf("Name              :: %s %s\n\n", emp->first, emp->last);
    printf("Username          :: %s\n\n", emp->username);
    printf("Password          :: %s\n\n", emp->password);
    printf("Contact Number    :: %s\n\n", emp->contact_number);
}

// update employee details
void update_employee_details()
{
    char choice;
    int i, employee_count, employee_id;
    bool id_exists, username_exists;

    Employee old_employee, *employees = NULL;

    employee_count = fetch_employees(&employees); // fetch all employees and count the number

    common_header();

    printf("UPDATE EMPLOYEE DETAILS\n");

    if (employee_count == 0)
    {
        show_message(info, "No employees has been added yet!", true, 1, 2);
        wait_for_enter();
        return;
    }

    printf("\nEnter an employee ID to update : ");
    
    if (!read_int(&employee_id))
    {
        show_message(warning, "Invalid employee ID!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    // check for the existence of the employee
    id_exists = fetch_employee(employee_id, &old_employee);

    if (!id_exists)
    {
        show_message(warning, "Couldn't find employee ID!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    // show employee details
    common_header();

    printf("EMPLOYEE DETAILS \n\n");
    view_employee_details(false, &old_employee); // view employee's old details

    // ask for admin's choice
    printf("Are you sure you want to update the details of this employee [y/n]? ");
    choice = '\0';
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Employee detail updation cancelled!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    printf("\nGETTING NEW DETAILS\n\n");

    // get employee details :: blank username keeps the current one
    printf("Enter username [%s] : ", old_employee.username);
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, "%29s", old_employee.username); // left unchanged on blank input

    // only a username taken by *another* employee is a conflict
    username_exists = false;
    for (i = 0; i < employee_count; i++)
    {
        if (employees[i].id != employee_id && strcmp(employees[i].username, old_employee.username) == 0)
        {
            username_exists = true;
            break;
        }
    }

    if (username_exists)
    {
        show_message(failure, "This username is not available.", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    get_employee_details(&old_employee); // get employee details

    // ask if the user want to update password
    printf("\nAre you sure you want to update employee details [y/n]? ");
    choice = '\0';
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Employee detail updatation cancelled.", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    // proceed detail updation
    for (i = 0; i < employee_count; i++)
    {
        if (employees[i].id == employee_id)
        {
            employees[i] = old_employee;
            break;
        }
    }

    if (save_employees(employees, employee_count))
    {
        show_message(success, "Employee details updated successfully.", true, 1, 2);
    }
    else
    {
        show_message(failure, "Employee details couldn't be updated!", true, 1, 2);
    }

    free(employees);

    wait_for_enter();
}

// change employee password
void update_employee_password()
{
    char choice, new_password[30];
    int i, employee_count, employee_id;
    bool id_exists = false;

    Employee old_employee, *employees = NULL;

    employee_count = fetch_employees(&employees); // fetch all employees and count the number

    common_header();

    printf("UPDATE EMPLOYEE PASSWORD\n");

    if (employee_count == 0)
    {
        show_message(warning, "No employees has been added yet!", true, 1, 2);
        wait_for_enter();
        return;
    }

    printf("\nEnter an employee ID to update : ");
    
    if (!read_int(&employee_id))
    {
        show_message(warning, "Invalid employee ID!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    id_exists = fetch_employee(employee_id, &old_employee); // check for the existence of the product

    if (!id_exists)
    {
        show_message(warning, "Couldn't find employee with this ID!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    // show employee details
    common_header();

    printf("EMPLOYEE DETAILS \n\n");
    view_employee_details(false, &old_employee); // view employee details

    // ask for user's choice
    printf("Are you sure you want to update the password of this employee [y/n]? ");
    choice = '\0';
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(info, "Employee password updation cancelled!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    printf("\nGETTING NEW DETAILS \n");

    // get new password
    printf("\nEnter new password : ");
    read_password(new_password, sizeof(new_password));

    if (new_password[0] == '\0')
    {
        show_message(warning, "Password can't be empty!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    // ask if the user want to update password
    printf("\nAre you sure you want to update password [y/n]? ");
    choice = '\0';
    read_line(buffer, sizeof(buffer));
    sscanf(buffer, " %c", &choice);

    if (choice != 'y' && choice != 'Y')
    {
        show_message(warning, "Employee password updation cancelled!", true, 1, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    // proceed password updation
    for (i = 0; i < employee_count; i++)
    {
        if (employees[i].id == employee_id)
        {
            strcpy(employees[i].password, new_password); // copy new password
            break;
        }
    }

    if (save_employees(employees, employee_count))
    {
        show_message(success, "Employee account password updated successfully.", true, 1, 2);
    }
    else
    {
        show_message(failure, "Employee account password couldn't be updated!", true, 1, 2);
    }

    free(employees);

    wait_for_enter();
}

// fetch employee
bool fetch_employee(int id, Employee *emp)
{
    bool employee_found = false;

    Employee temp;

    FILE *fp = fopen(EMPLOYEES_FILE, "rb");

    if (!fp)
    {
        return employee_found;
    }

    while (fread(&temp, sizeof(Employee), 1, fp))
    {
        if (temp.id == id)
        {
            employee_found = true;
            decrypt_password(temp.password, sizeof(temp.password));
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
    long file_size;
    int i, employee_count;

    Employee *temp;

    FILE *fp = fopen(EMPLOYEES_FILE, "rb");

    *employees = NULL;

    if (!fp)
    {
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    rewind(fp);

    employee_count = file_size > 0 ? (int)(file_size / (long)sizeof(Employee)) : 0;

    if (employee_count == 0)
    {
        fclose(fp);
        return 0;
    }

    temp = malloc(employee_count * sizeof(Employee));

    if (!temp)
    {
        fclose(fp);
        return 0;
    }

    employee_count = (int)fread(temp, sizeof(Employee), employee_count, fp);

    fclose(fp);

    if (employee_count == 0)
    {
        free(temp);
        return 0;
    }

    for (i = 0; i < employee_count; i++)
    {
        decrypt_password(temp[i].password, sizeof(temp[i].password));
    }

    *employees = temp;

    return employee_count;
}

// write one employee record (password encrypted) to a file
static bool write_employee(const Employee *employee, FILE *fp)
{
    Employee record = *employee;

    encrypt_password(record.password, sizeof(record.password));

    return fwrite(&record, sizeof(Employee), 1, fp) == 1;
}

// add an employee record to the end of the employee file
bool append_employee(const Employee *employee)
{
    bool saved;

    FILE *fp = fopen(EMPLOYEES_FILE, "ab");

    if (!fp)
    {
        return false;
    }

    saved = write_employee(employee, fp);

    return fclose(fp) == 0 && saved;
}

// rewrite the employee file with exactly these employees
bool save_employees(const Employee *employees, int employee_count)
{
    int i;
    bool saved = true;

    FILE *fp = fopen(EMPLOYEES_TEMP_FILE, "wb");

    if (!fp)
    {
        return false;
    }

    for (i = 0; i < employee_count && saved; i++)
    {
        saved = write_employee(&employees[i], fp);
    }

    if (fclose(fp) != 0 || !saved)
    {
        remove(EMPLOYEES_TEMP_FILE);
        return false;
    }

    return replace_file(EMPLOYEES_TEMP_FILE, EMPLOYEES_FILE);
}

// view employees
void view_employees()
{
    char full_name[22];

    int i, employee_count = 0;

    Employee *employees = NULL;

    common_header();

    employee_count = fetch_employees(&employees);

    printf("ALL EMPLOYEES\n\n");

    if (employee_count == 0)
    {
        show_message(info, "No employees has been added yet!", true, 0, 2);
        free(employees);
        wait_for_enter();
        return;
    }

    printf("-----------------------------------------------------------------------------\n");
    printf("%-5s %-8s %-20s %-14s %-16s %s\n", "S.N.", "ID", "Name", "Username", "Contact Number", "Password");
    printf("-----------------------------------------------------------------------------\n");

    for (i = 0; i < employee_count; i++)
    {
        capitalize_first_character(employees[i].first);
        capitalize_first_character(employees[i].last);

        strcpy(full_name, employees[i].first);
        strcat(full_name, " ");
        strcat(full_name, employees[i].last);

        printf("%-5d %-8d %-20s %-14s %-16s %s\n", i + 1, employees[i].id, full_name, employees[i].username, employees[i].contact_number, employees[i].password);
    }

    printf("-----------------------------------------------------------------------------\n");

    printf("\nPress enter key to continue.");

    free(employees);

    wait_for_enter();
}

