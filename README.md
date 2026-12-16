# Crochet Creation Stock Management System

A beginner-friendly console application written in C for managing the stock of a fictional crochet business. The program stores product information in memory using parallel arrays.

## Features

- Add stock items with a name, category, quantity and unit price
- View all stock items in a formatted list
- Update an item's quantity or unit price
- View items whose quantity is below 5
- Calculate individual and total stock values in GBP
- Delete a stock item
- Search stock items by name or item number
- Validate invalid menu choices, numeric input, item numbers and text input

## Technologies

- C programming language
- Standard C library headers
- GCC compiler
- Console/terminal interface

The project uses variables, constants, parallel arrays, strings, functions, conditions, loops and basic input validation. It does not use a database, GUI, external library or dynamic memory allocation.

## Requirements

- GCC with C11 support
- Windows, Linux or macOS

## Compile and Run

From the project directory on Windows:

```powershell
gcc -std=c11 -Wall -Wextra -O2 main.c -o crochet.exe
.\crochet.exe
```

From the project directory on Linux or macOS:

```bash
gcc -std=c11 -Wall -Wextra -O2 main.c -o crochet
./crochet
```

## Project Structure

- `main.c` - complete stock management application
- `.gitignore` - excludes compiled executables and temporary files

## Main Menu

The application provides menu options for adding, viewing, updating, reporting, summarising, deleting and searching stock items, plus exiting safely.

## Limitations

- The maximum stock capacity is 50 items.
- Product names and categories may contain spaces, but are limited to 49 characters.
- Stock data is stored only while the application is running.
- Closing or exiting the application removes all stock data.
- This project does not permanently save stock information to a file or database.








copy and past the given code into terminal to run the aplication
PS C:\Users\VIVOBOOK\OneDrive\Documents\GitHub\Stock-Management> cd "C:\Users\VIVOBOOK\OneDrive\Documents\GitHub\Stock-Management"
>> gcc -std=c11 -Wall -Wextra -O2 main.c -o crochet.exe
>> .\crochet.exe