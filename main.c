#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <math.h>

#define MAX_PRODUCTS 50
#define TEXT_SIZE 50
#define LOW_STOCK_THRESHOLD 5

/* Parallel arrays store one complete stock item at the same array index. */
char productNames[MAX_PRODUCTS][TEXT_SIZE];
char productCategories[MAX_PRODUCTS][TEXT_SIZE];
int productQuantities[MAX_PRODUCTS];
double productPrices[MAX_PRODUCTS];
int productCount = 0;
int inputEnded = 0;

void displayMenu(void);
void addStockItem(void);
void viewAllStockItems(void);
void updateStockItem(void);
void viewLowStockItems(void);
void viewStockValueSummary(void);
void deleteStockItem(void);
void searchStockItem(void);
int readLine(char *text, int size);
int readInteger(int *value);
int readQuantity(int *value);
int readPrice(double *value);
void discardExtraInput(void);
void toLowerText(char *text);
int isEmptyText(const char *text);

int main(void) {
    int choice = 0;

    do {
        displayMenu();

        if (!readInteger(&choice)) {
            if (inputEnded) {
                printf("\nUnexpected end of input.\n");
                printf("Thank you for using Crochet Creation Stock Management System.\n");
                printf("Goodbye!\n");
                return 0;
            }
            choice = 0;
        }

        switch (choice) {
            case 1:
                addStockItem();
                break;
            case 2:
                viewAllStockItems();
                break;
            case 3:
                updateStockItem();
                break;
            case 4:
                viewLowStockItems();
                break;
            case 5:
                viewStockValueSummary();
                break;
            case 6:
                printf("\nThank you for using Crochet Creation Stock Management System.\n");
                printf("Goodbye!\n");
                break;
            case 7:
                deleteStockItem();
                break;
            case 8:
                searchStockItem();
                break;
            default:
                printf("\nInvalid menu option.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}

void displayMenu(void) {
    printf("\n==================================================\n");
    printf("                 CROCHET CREATION\n");
    printf("              STOCK MANAGEMENT SYSTEM\n");
    printf("==================================================\n");
    printf("1. Add Stock Item\n");
    printf("2. View All Stock Items\n");
    printf("3. Update Stock by Item Number\n");
    printf("4. View Low-Stock Items\n");
    printf("5. View Stock Value Summary\n");
    printf("6. Exit\n");
    printf("7. Delete Stock Item\n");
    printf("8. Search Stock Item\n");
    printf("==================================================\n");
    printf("Enter your choice: ");
}

int readLine(char *text, int size) {
    int character;

    if (fgets(text, size, stdin) == NULL) {
        inputEnded = 1;
        text[0] = '\0';
        return 0;
    }

    if (strchr(text, '\n') == NULL) {
        character = getchar();
        if (character != '\n' && character != EOF) {
            while (character != '\n' && character != EOF) {
                character = getchar();
            }
            if (character == EOF) {
                inputEnded = 1;
            }
            printf("Input is too long.\n");
            text[0] = '\0';
            return 0;
        }
        if (character == EOF) {
            inputEnded = 1;
        }
    }
    text[strcspn(text, "\n")] = '\0';
    return 1;
}

int isEmptyText(const char *text) {
    while (*text != '\0') {
        if (!isspace((unsigned char)*text)) {
            return 0;
        }
        text++;
    }
    return 1;
}

void discardExtraInput(void) {
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
    if (character == EOF) {
        inputEnded = 1;
    }
}

int readInteger(int *value) {
    char line[100];
    char *end;
    long number;

    if (!readLine(line, sizeof(line))) {
        return 0;
    }

    errno = 0;
    end = line;
    number = strtol(line, &end, 10);
    if (errno == ERANGE || end == line || *end != '\0' ||
        number < -2147483647L - 1L || number > 2147483647L) {
        printf("Invalid numeric input.\n");
        return 0;
    }

    *value = (int)number;
    return 1;
}

int readQuantity(int *value) {
    int number;
    if (!readInteger(&number)) {
        return 0;
    }
    if (number < 0) {
        printf("Invalid quantity. Quantity cannot be negative.\n");
        return 0;
    }
    *value = number;
    return 1;
}

int readPrice(double *value) {
    char line[100];
    char *end;
    double number;

    if (!readLine(line, sizeof(line))) {
        return 0;
    }

    errno = 0;
    end = line;
    number = strtod(line, &end);
    if (errno == ERANGE || end == line || *end != '\0' ||
        number < 0.0 || !isfinite(number)) {
        printf("Invalid price.\n");
        return 0;
    }

    *value = number;
    return 1;
}

void addStockItem(void) {
    char name[TEXT_SIZE];
    char category[TEXT_SIZE];
    int quantity;
    double price;

    if (productCount >= MAX_PRODUCTS) {
        printf("\nMaximum stock capacity reached.\n");
        return;
    }

    printf("\nEnter product name: ");
    if (!readLine(name, sizeof(name))) {
        if (inputEnded) {
            printf("Unexpected end of input.\n");
        }
        return;
    }
    if (isEmptyText(name)) {
        printf("Product name cannot be empty.\n");
        return;
    }

    printf("Enter category: ");
    if (!readLine(category, sizeof(category))) {
        if (inputEnded) {
            printf("Unexpected end of input.\n");
        }
        return;
    }
    if (isEmptyText(category)) {
        printf("Category cannot be empty.\n");
        return;
    }

    printf("Enter quantity: ");
    if (!readQuantity(&quantity)) {
        return;
    }

    printf("Enter unit price (GBP): ");
    if (!readPrice(&price)) {
        return;
    }

    strcpy(productNames[productCount], name);
    strcpy(productCategories[productCount], category);
    productQuantities[productCount] = quantity;
    productPrices[productCount] = price;
    productCount++;

    printf("\nStock item added successfully.\n");
}

void viewAllStockItems(void) {
    int i;

    if (productCount == 0) {
        printf("\nNo stock items available.\n");
        return;
    }

    printf("\n==================== STOCK LIST ====================\n");
    printf("No.  %-20s %-14s %5s %10s\n", "Product Name", "Category", "Qty", "Price");
    printf("----------------------------------------------------\n");
    for (i = 0; i < productCount; i++) {
        printf("%-4d %-20s %-14s %5d GBP %7.2f\n",
               i + 1, productNames[i], productCategories[i],
               productQuantities[i], productPrices[i]);
    }
    printf("----------------------------------------------------\n");
    printf("Total product records: %d\n", productCount);
}

void viewLowStockItems(void) {
    int i;
    int lowStockCount = 0;

    if (productCount == 0) {
        printf("\nNo low-stock items found.\n");
        return;
    }

    printf("\n================ LOW-STOCK REPORT ================\n");
    /* The quantity must be strictly less than 5 to be low stock. */
    for (i = 0; i < productCount; i++) {
        if (productQuantities[i] < LOW_STOCK_THRESHOLD) {
            printf("Warning: %s is low in stock.\n", productNames[i]);
            printf("Current quantity: %d\n", productQuantities[i]);
            lowStockCount++;
        }
    }
    if (lowStockCount == 0) {
        printf("No low-stock items found.\n");
    } else {
        printf("Total low-stock products: %d\n", lowStockCount);
    }
}

void updateStockItem(void) {
    int itemNumber;
    int choice;
    int index;
    int quantity;
    double price;

    if (productCount == 0) {
        printf("\nNo stock items available.\n");
        return;
    }

    viewAllStockItems();
    printf("\nEnter item number to update: ");
    if (!readInteger(&itemNumber)) {
        return;
    }
    if (itemNumber < 1 || itemNumber > productCount) {
        printf("Item not found\n");
        return;
    }

    index = itemNumber - 1;
    printf("\n1. Update Quantity\n");
    printf("2. Update Unit Price\n");
    printf("3. Cancel\n");
    printf("Enter your choice: ");
    if (!readInteger(&choice)) {
        return;
    }

    if (choice == 1) {
        printf("Enter new quantity: ");
        if (!readQuantity(&quantity)) {
            return;
        }
        productQuantities[index] = quantity;
        printf("\nStock updated successfully\n");
    } else if (choice == 2) {
        printf("Enter new unit price (GBP): ");
        if (!readPrice(&price)) {
            return;
        }
        productPrices[index] = price;
        printf("\nStock updated successfully\n");
    } else if (choice == 3) {
        printf("Update cancelled.\n");
    } else {
        printf("Invalid menu option.\n");
    }
}

void viewStockValueSummary(void) {
    int i;
    int totalQuantity = 0;
    int lowStockCount = 0;
    double itemValue;
    double totalValue = 0.0;

    if (productCount == 0) {
        printf("\nNo stock items available.\n");
        return;
    }

    printf("\n================ STOCK VALUE SUMMARY ================\n");
    for (i = 0; i < productCount; i++) {
        itemValue = productQuantities[i] * productPrices[i];
        totalValue += itemValue;
        totalQuantity += productQuantities[i];
        if (productQuantities[i] < LOW_STOCK_THRESHOLD) {
            lowStockCount++;
        }
        printf("%-20s GBP %.2f\n", productNames[i], itemValue);
    }
    printf("\n------------------------------------------------------\n");
    printf("Total product records: %d\n", productCount);
    printf("Total stock quantity: %d\n", totalQuantity);
    printf("Low-stock products: %d\n", lowStockCount);
    printf("Total stock value: GBP %.2f\n", totalValue);
    printf("------------------------------------------------------\n");
}

void deleteStockItem(void) {
    char confirmation[10];
    int itemNumber;
    int index;
    int i;

    if (productCount == 0) {
        printf("\nNo stock items available.\n");
        return;
    }

    viewAllStockItems();
    printf("\nEnter item number to delete: ");
    if (!readInteger(&itemNumber)) {
        return;
    }
    if (itemNumber < 1 || itemNumber > productCount) {
        printf("Item not found\n");
        return;
    }

    index = itemNumber - 1;
    printf("Delete %s? (y/n): ", productNames[index]);
    if (!readLine(confirmation, sizeof(confirmation))) {
        return;
    }
    if (strcmp(confirmation, "n") == 0 || strcmp(confirmation, "N") == 0) {
        printf("Deletion cancelled.\n");
        return;
    }
    if (strcmp(confirmation, "y") != 0 && strcmp(confirmation, "Y") != 0) {
        printf("Invalid confirmation.\n");
        return;
    }

    for (i = index; i < productCount - 1; i++) {
        strcpy(productNames[i], productNames[i + 1]);
        strcpy(productCategories[i], productCategories[i + 1]);
        productQuantities[i] = productQuantities[i + 1];
        productPrices[i] = productPrices[i + 1];
    }
    productCount--;
    printf("\nStock item deleted successfully.\n");
}

void toLowerText(char *text) {
    while (*text != '\0') {
        *text = (char)tolower((unsigned char)*text);
        text++;
    }
}

void searchStockItem(void) {
    char searchText[TEXT_SIZE];
    char nameLower[TEXT_SIZE];
    char searchLower[TEXT_SIZE];
    int itemNumber;
    int choice;
    int index;
    int i;
    int found = 0;

    if (productCount == 0) {
        printf("\nNo stock items available.\n");
        return;
    }

    printf("\n1. Search by Product Name\n");
    printf("2. Search by Item Number\n");
    printf("3. Cancel\n");
    printf("Enter your choice: ");
    if (!readInteger(&choice)) {
        return;
    }

    if (choice == 1) {
        printf("Enter product name: ");
        if (!readLine(searchText, sizeof(searchText))) {
            return;
        }
        if (isEmptyText(searchText)) {
            printf("Item not found\n");
            return;
        }

        strcpy(searchLower, searchText);
        toLowerText(searchLower);
        printf("\nSearch results:\n");
        for (i = 0; i < productCount; i++) {
            strcpy(nameLower, productNames[i]);
            toLowerText(nameLower);
            if (strstr(nameLower, searchLower) != NULL) {
                printf("Item %d: %s | Category: %s | Quantity: %d | Unit Price: GBP %.2f\n",
                       i + 1, productNames[i], productCategories[i],
                       productQuantities[i], productPrices[i]);
                found = 1;
            }
        }
        if (!found) {
            printf("Item not found\n");
        }
    } else if (choice == 2) {
        printf("Enter item number: ");
        if (!readInteger(&itemNumber)) {
            return;
        }
        if (itemNumber < 1 || itemNumber > productCount) {
            printf("Item not found\n");
            return;
        }
        index = itemNumber - 1;
        printf("Item %d: %s | Category: %s | Quantity: %d | Unit Price: GBP %.2f\n",
               itemNumber, productNames[index], productCategories[index],
               productQuantities[index], productPrices[index]);
    } else if (choice == 3) {
        printf("Search cancelled.\n");
    } else {
        printf("Invalid menu option.\n");
    }
}
