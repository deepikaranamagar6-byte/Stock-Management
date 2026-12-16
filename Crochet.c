#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 50

char itemName[MAX_ITEMS][30];
char category[MAX_ITEMS][20];
int quantity[MAX_ITEMS];
float price[MAX_ITEMS];
int itemCount = 0;

void addItem(void);
void viewItems(void);
void updateItem(void);
void viewlowItem(void);
void viewItemsummary(void);
void deleteItem(void);

int main(void) {
    int choice;
    do {
        printf("\n---Crochet Creation---\n");
        printf("1. Add Stock\n");
        printf("2. View Stock\n");
        printf("3. Update Stock\n");
        printf("4. View Low-Stock Items\n");
        printf("5. View Stock Value Summary\n");
        printf("6. Delete Stock Item\n");
        printf("7. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            choice = 0;
        }

        switch (choice) {
            case 1:
                addItem();
                break;
            case 2:
                viewItems();
                break;
            case 3:
                updateItem();
                break;
            case 4:
                viewlowItem();
                break;
            case 5:
                viewItemsummary();
                break;
            case 6:
                deleteItem();
                break;
            case 7:
                printf("Goodbye\n");
                break;
            default:
                printf("Not on the menu\n");
        }
    } while (choice != 7);

    return 0;
}

void addItem(void) {
    if (itemCount >= MAX_ITEMS) {
        printf("Stock is full\n");
        return;
    }

    printf("Enter item name: ");
    scanf("%29s", itemName[itemCount]);

    printf("Enter category: ");
    scanf("%19s", category[itemCount]);

    printf("Enter quantity: ");
    if (scanf("%d", &quantity[itemCount]) != 1 || quantity[itemCount] < 0) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid quantity\n");
        return;
    }

    printf("Enter unit price: ");
    if (scanf("%f", &price[itemCount]) != 1 || price[itemCount] < 0) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid price\n");
        return;
    }

    itemCount++;
    printf("Item added successfully\n");
}

void viewItems(void) {
    if (itemCount == 0) {
        printf("No items in stock\n");
        return;
    }

    printf("\n---CROCHET CREATION STOCK---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. Item Name: %s | Category: %s | Quantity: %d | Price: %.2f\n",
               i + 1, itemName[i], category[i], quantity[i], price[i]);
    }
}

void updateItem(void) {
    if (itemCount == 0) {
        printf("No items in stock\n");
        return;
    }

    int itemNum;
    printf("Enter item number to update (1 to %d): ", itemCount);
    if (scanf("%d", &itemNum) != 1 || itemNum < 1 || itemNum > itemCount) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Item not found\n");
        return;
    }

    int idx = itemNum - 1;
    int newQty;
    float newPrice;

    printf("Enter new quantity: ");
    if (scanf("%d", &newQty) != 1 || newQty < 0) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid quantity\n");
        return;
    }

    printf("Enter new unit price: ");
    if (scanf("%f", &newPrice) != 1 || newPrice < 0) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Invalid price\n");
        return;
    }

    quantity[idx] = newQty;
    price[idx] = newPrice;
    printf("Stock updated successfully\n");
}

void viewlowItem(void) {
    if (itemCount == 0) {
        printf("No items in stock\n");
        return;
    }

    int found = 0;
    printf("\n--- LOW-STOCK ITEMS (Below 5) ---\n");
    for (int i = 0; i < itemCount; i++) {
        if (quantity[i] < 5) {
            printf("Warning: %s is low in stock (Quantity: %d)\n", itemName[i], quantity[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No low-stock items found\n");
    }
}

void viewItemsummary(void) {
    if (itemCount == 0) {
        printf("No items in stock\n");
        return;
    }

    float totalValue = 0.0f;
    int lowStockCount = 0;

    printf("\n--- STOCK VALUE SUMMARY ---\n");
    for (int i = 0; i < itemCount; i++) {
        float itemValue = quantity[i] * price[i];
        totalValue += itemValue;
        if (quantity[i] < 5) {
            lowStockCount++;
        }
        printf("%d. %s - Value: %.2f\n", i + 1, itemName[i], itemValue);
    }

    printf("Total stock items: %d\n", itemCount);
    printf("Low-stock items: %d\n", lowStockCount);
    printf("Total stock value: %.2f\n", totalValue);
}

void deleteItem(void) {
    if (itemCount == 0) {
        printf("No items in stock\n");
        return;
    }

    int itemNum;
    printf("Enter item number to delete (1 to %d): ", itemCount);
    if (scanf("%d", &itemNum) != 1 || itemNum < 1 || itemNum > itemCount) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        printf("Item not found\n");
        return;
    }

    int idx = itemNum - 1;
    for (int i = idx; i < itemCount - 1; i++) {
        strcpy(itemName[i], itemName[i + 1]);
        strcpy(category[i], category[i + 1]);
        quantity[i] = quantity[i + 1];
        price[i] = price[i + 1];
    }

    itemCount--;
    printf("Item deleted successfully\n");
}