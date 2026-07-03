#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure for doubly linked list
struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
    struct Product *next;
    struct Product *prev;
};

// Global variables for head and tail
struct Product *head = NULL;
struct Product *tail = NULL;

// Function declarations
void addProduct();
void displayProducts();
void searchProduct();
void updateProduct();
void deleteProduct();
void sellProduct();
void saveToFile();
void loadFromFile();

int main() {
    int choice = 0;

    loadFromFile(); // load data if file exists

    // Loop until user exits
    while (choice != 7) {
        printf("\n--- INVENTORY MANAGEMENT SYSTEM ---\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. Sell Product\n");
        printf("7. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                updateProduct();
                break;
            case 5:
                deleteProduct();
                break;
            case 6:
                sellProduct();
                break;
            case 7:
                saveToFile();
                printf("\nData saved. Exiting program...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Function to add a product
void addProduct() {
    struct Product *newNode = (struct Product *)malloc(sizeof(struct Product));
    
    printf("\nEnter Product ID: ");
    scanf("%d", &newNode->id);
    printf("Enter Product Name: ");
    scanf(" %[^\n]", newNode->name); // reads string with spaces
    printf("Enter Quantity: ");
    scanf("%d", &newNode->quantity);
    printf("Enter Price: ");
    scanf("%f", &newNode->price);

    newNode->next = NULL;
    newNode->prev = NULL;

    // Check if list is empty
    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    printf("\nProduct added successfully!\n");
}

// Function to display all products
void displayProducts() {
    struct Product *temp = head;

    if (head == NULL) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\nID\tName\t\tQuantity\tPrice\n");
    printf("--------------------------------------------------\n");

    while (temp != NULL) {
        printf("%d\t%s\t\t%d\t\t%.2f\n", temp->id, temp->name, temp->quantity, temp->price);
        temp = temp->next;
    }
    printf("--------------------------------------------------\n");
}

// Function to search a product by ID
void searchProduct() {
    int searchId;
    struct Product *temp = head;

    if (head == NULL) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    while (temp != NULL) {
        if (temp->id == searchId) {
            printf("\nProduct Found!\n");
            printf("ID: %d\n", temp->id);
            printf("Name: %s\n", temp->name);
            printf("Quantity: %d\n", temp->quantity);
            printf("Price: %.2f\n", temp->price);
            return;
        }
        temp = temp->next;
    }
    printf("\nProduct not found!\n");
}

// Function to update details
void updateProduct() {
    int updateId;
    struct Product *temp = head;

    if (head == NULL) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\nEnter Product ID to update: ");
    scanf("%d", &updateId);

    while (temp != NULL) {
        if (temp->id == updateId) {
            printf("\nEnter New Name: ");
            scanf(" %[^\n]", temp->name);
            printf("Enter New Quantity: ");
            scanf("%d", &temp->quantity);
            printf("Enter New Price: ");
            scanf("%f", &temp->price);

            printf("\nProduct updated successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("\nProduct not found to update!\n");
}

// Function to delete a product
void deleteProduct() {
    int deleteId;
    struct Product *temp = head;

    if (head == NULL) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &deleteId);

    while (temp != NULL) {
        if (temp->id == deleteId) {
            // Case 1: Only one node in the list
            if (head == tail) {
                head = NULL;
                tail = NULL;
            }
            // Case 2: Deleting the first node
            else if (temp == head) {
                head = head->next;
                head->prev = NULL;
            }
            // Case 3: Deleting the last node
            else if (temp == tail) {
                tail = tail->prev;
                tail->next = NULL;
            }
            // Case 4: Deleting a middle node
            else {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
            }

            free(temp);
            printf("\nProduct deleted successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("\nProduct not found!\n");
}

// Function to sell a product
void sellProduct() {
    int sellId, qty;
    struct Product *temp = head;

    if (head == NULL) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\nEnter Product ID to sell: ");
    scanf("%d", &sellId);

    while (temp != NULL) {
        if (temp->id == sellId) {
            printf("Available Stock: %d\n", temp->quantity);
            printf("Enter quantity to sell: ");
            scanf("%d", &qty);

            if (qty > temp->quantity) {
                printf("\nNot enough stock! Sale cancelled.\n");
                return;
            }

            temp->quantity = temp->quantity - qty;
            printf("\nSale successful! Remaining items: %d\n", temp->quantity);
            return;
        }
        temp = temp->next;
    }
    printf("\nProduct not found!\n");
}

// File handling - Save data
void saveToFile() {
    FILE *fp = fopen("inventory.txt", "w");
    if (fp == NULL) {
        printf("Error saving data to file!\n");
        return;
    }

    struct Product *temp = head;
    while (temp != NULL) {
        // Saving fields separated by tabs for simplicity
        fprintf(fp, "%d\t%s\t%d\t%.2f\n", temp->id, temp->name, temp->quantity, temp->price);
        temp = temp->next;
    }
    fclose(fp);
}

// File handling - Load data
void loadFromFile() {
    FILE *fp = fopen("inventory.txt", "r");
    if (fp == NULL) {
        return; // File doesn't exist, skip loading
    }

    int id, qty;
    float price;
    char name[50];

    // Read lines until end of file using basic student file reading style
    while (fscanf(fp, "%d\t%s\t%d\t%f\n", &id, name, &qty, &price) != EOF) {
        struct Product *newNode = (struct Product *)malloc(sizeof(struct Product));
        newNode->id = id;
        strcpy(newNode->name, name);
        newNode->quantity = qty;
        newNode->price = price;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
    fclose(fp);
}