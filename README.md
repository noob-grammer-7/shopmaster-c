# ShopMaster - Shop Management

ShopMaster is a console-based shop management system written in C. It handles day-to-day shop work: inventory, billing, sales records, reports, employees and customers.

It is made of two programs that share the same data:

| Program | Used by | What it does |
| --- | --- | --- |
| `admin` | Shop owner | Sets up the shop and manages inventory, reports, employees and customers |
| `employee` | Staff at the counter | Sells products, shows invoices and checks stock and today's sales |

## Features

### Admin program

1. **Inventory Management**
   - Add products
   - View products: available, all, or out of stock
   - Search products by ID, or by name (partial, case-insensitive match)
   - Restock a product
   - Update product details
   - Remove a product. It stays on file so old invoices still show it, but it can no longer be sold.
2. **Reporting & Search**
   - View all sales
   - View today's sales report
   - Search sales reports: annual, monthly, daily, by sales ID, or by customer name
   - View sold products
   - Search for an invoice and show it again
3. **Employee Management**
   - Add, view, search and remove employees
   - Update an employee's details or password
4. **Customer Management**
   - View customers
   - Search a customer by sales ID
5. **My Profile**: view and update the admin's details and password
6. **My Shop**: view and update the shop details printed on invoices

### Employee program

- **Sell products**:
  - Build a cart. Adding the same product again increases its quantity.
  - Apply a discount (0–100%).
  - Take the tender amount; the change is worked out automatically.
  - The invoice is shown on screen once the sale is saved.
- Search and view products
- View today's sales
- View their own account details

### Input checks

- Prices must be from 0.01 to 10,000,000, and are rounded to 2 decimals.
- Stock must be a whole number from 0 to 1,000,000 per product.
- A sale can't take more stock than is available.
- Dates are checked, including leap years.
- Employee usernames must be unique.
- Usernames, passwords, product names, and the shop's ward, PAN and currency are required. Other text fields can be left blank.
- Admin and employee first and last names are cut to 9 characters each.

## Project structure

```
shopmaster/
├── include/              header files: types and function declarations
│   ├── common.h          screen, input, money, file-path and password helpers
│   ├── date_time.h
│   ├── admin.h
│   ├── employee.h
│   ├── customer.h
│   ├── shop.h
│   └── inventory.h       products, sales and invoices
├── src/                  source files: function definitions
│   ├── main_admin.c      entry point of the admin program
│   ├── main_employee.c   entry point of the employee program
│   ├── common.c
│   ├── date_time.c
│   ├── admin.c
│   ├── employee.c
│   ├── customer.c
│   ├── shop.c
│   └── inventory.c
├── data/                 binary data files, created when the programs run
└── README.md
```

## Requirements

- Windows
- GCC (MinGW-w64)

The programs use `strlwr`/`strupr`, which standard Linux and macOS C libraries don't have, so Windows (MinGW) is the supported platform.

## Build

From the project root, in PowerShell:

```powershell
gcc -Iinclude (Get-ChildItem src/*.c -Exclude main_employee.c) -o admin
gcc -Iinclude (Get-ChildItem src/*.c -Exclude main_admin.c) -o employee
```

This creates `admin.exe` and `employee.exe` in the project root. Each command leaves out the other program's main file, because a program can only have one `main()`.

## Run

Always run the programs **from the project root**. They read and write `data/` relative to the folder they are started from.

```powershell
.\admin.exe
.\employee.exe
```

### First-time setup

1. Run the **admin** program. It asks you to register the admin account, log in, and register the shop.
2. Add products under **Inventory Management**.
3. Add employees under **Employee Management**.
4. Employees can now log in to the **employee** program and start selling.

## Data storage

Each record is saved as a fixed-size C struct with binary file handling (`fread`/`fwrite`, files opened in `rb`/`wb`/`ab` mode). All files live in `data/`:

| File | Contents |
| --- | --- |
| `admin.dat` | Admin account |
| `shop.dat` | Shop details |
| `employees.dat` | Employee accounts |
| `products.dat` | Inventory |
| `sold_products.dat` | Line items of every sale |
| `sales_log.dat` | Sales: amounts, discount, tender, change, date and employee |
| `customers.dat` | Customer name for each sale |

When existing records change (for example updating details, restocking, or reducing stock after a sale), the program writes the new version to a temporary `.tmp` file and then swaps it in. If writing fails, the original file is left as it was. New records, such as products, employees and sales, are added to the end of their file.

If a sale can't be saved completely, the stock is put back and the sale isn't counted.

### Passwords

Admin and employee passwords are **encrypted before they are written** to `admin.dat` and `employees.dat`, and decrypted only after they are read back. They never appear as plain text in the data files.

The encryption is a reversible, position-dependent XOR cipher (see `encrypt_password` / `decrypt_password` in `src/common.c`). It is reversible so the admin can still see employee passwords in the program. It keeps passwords from being read by opening the file, but anyone with the source code can decrypt them, so it isn't meant to protect sensitive data.

> **Upgrading from an older version:** older versions saved plain-text passwords in `.txt` files in the project root. Those files aren't read any more. Run the admin program once to set the system up again in `data/`.
