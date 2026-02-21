#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

// --- Global Constants and Parallel Arrays ---
#define MAX_PRODUCTS 50
#define NAME_LENGTH 50
#define CSV_FILENAME "inventory3.csv"
#define USD_RATE 83.0

char currency_symbol[5] = "₹";
char productNames[MAX_PRODUCTS][NAME_LENGTH];
int productQuantities[MAX_PRODUCTS];
float productPrices[MAX_PRODUCTS];
int current_size = 0;

// --- Utility Functions ---
void clearBuffer() {
    while (getchar() != '\n' && getchar() != EOF);
}
void removeNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') str[len - 1] = '\0';
}
void toUppercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

// Finds the index of a product name (case-insensitive check)
int findProductIndex(const char *name) {
    for (int i = 0; i < current_size; i++) {
        if (strlen(name) == strlen(productNames[i])) {
            bool match = true;
            for (int k = 0; name[k] != '\0'; k++) {
                if (tolower(name[k]) != tolower(productNames[i][k])) {
                    match = false;
                    break;
                }
            }
            if (match) return i;
        }
    }
    return -1;
}

// Helper to safely load data from file into parallel arrays at startup
void loadInventory() {
    FILE *fp = fopen(CSV_FILENAME, "r");
    if (fp == NULL) return; 

    current_size = 0;
    
    char header_line[100];
    if (fgets(header_line, sizeof(header_line), fp) == NULL) {
        fclose(fp);
        return;
    }
    
    while (current_size < MAX_PRODUCTS && 
           fscanf(fp, "%[^,],%d,%f\n", 
                  productNames[current_size], 
                  &productQuantities[current_size], 
                  &productPrices[current_size]) == 3) {
        current_size++;
    }

    fclose(fp);
}

// --- Core Inventory Functions ---

void addProduct() {
    char name[NAME_LENGTH];
    int quantity;
    float price;
    int index;

    printf("\nENTER NAME : ");
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    removeNewline(name);
    toUppercase(name); 

    index = findProductIndex(name);

    if (index != -1) {
        printf("PRODUCT ALREADY EXISTS. ADD QUANTITY : ");
        if (scanf("%d", &quantity) != 1) { clearBuffer(); return; }
        productQuantities[index] += quantity;
        printf("PRODUCT '%s' UPDATED !\n", name);
    } else {
        if (current_size >= MAX_PRODUCTS) { printf("Storage full !\n"); return; }

        printf("ENTER QUANTITY AND PRICE : ");
        if (scanf("%d %f", &quantity, &price) != 2) { clearBuffer(); return; }
        
        strcpy(productNames[current_size], name);
        productQuantities[current_size] = quantity;
        productPrices[current_size] = price;
        current_size++;
        printf("Product '%s' added !\n", name);
    }
    clearBuffer();
}
// VIEW INVENTORY
void viewInventory() {
    if (current_size == 0) { 
        printf("\nINVENTORY IS EMPTY...\n"); 
        return; 
    }
    printf("\n====== CURRENT INVENTORY [%d items] ======\n", current_size);
    printf("+---------------------------+------------+------------+\n");
    printf("| %-25s | %-10s | %-10s |\n", "PRODUCT NAME", "QTY", "PRICE");
    printf("+---------------------------+------------+------------+\n");

    for (int i = 0; i < current_size; i++)
     {
        printf("| %-25s | %-10d | %s%-9.2f |\n", 
               productNames[i], productQuantities[i],currency_symbol, productPrices[i]);
    }
    printf("+---------------------------+------------+------------+\n");
}
// UPDATING STOCK
void updateStock() {
    char name[NAME_LENGTH];
    int new_quantity;
    float new_price; 
    int index;

    printf("\nENTER NAME TO UPDATE : ");
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    removeNewline(name);
    toUppercase(name); 

    index = findProductIndex(name);

    if (index != -1) {
        printf("Current Qty: %d, Current Price: $%.2f\n", productQuantities[index], productPrices[index]);
        printf("Enter NEW Quantity and NEW Price: "); 
        if (scanf("%d %f", &new_quantity, &new_price) != 2) 
        { 
          clearBuffer();    
          return; 
        } 
        productQuantities[index] = new_quantity;
        productPrices[index] = new_price;
        
        printf("Stock and Price for '%s' updated!\n", name);
    } else {
        printf("PRODUCT NOT FOUND !\n");
    }
    clearBuffer();
}
// --- Delete Any Product ---
void deleteProduct() {
    char name[NAME_LENGTH];
    int index;

    printf("\nENTER NAME TO DELETE : ");
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    removeNewline(name);
    toUppercase(name); 

    index = findProductIndex(name);

    if (index != -1) {
        for (int i = index; i < current_size - 1; i++) {
            strcpy(productNames[i], productNames[i + 1]);
            productQuantities[i] = productQuantities[i + 1];
            productPrices[i] = productPrices[i + 1];
        }
        current_size--;
        printf("PRODUCT DELETED !\n");
    } else {
        printf("PRODUCT NOT FOUND !\n");
    }
}
// --- Search for a Product ---
void searchProduct() {
    char name[NAME_LENGTH];
    int index;

    printf("\nENTER PRODUCT TO BE SEARCHED : ");
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    removeNewline(name);
    toUppercase(name); 

    index = findProductIndex(name);

    if (index != -1) {
        printf("FOUND : Qty = %d, Price = ₹%.2f\n", productQuantities[index], productPrices[index]);
    } else {
        printf("PRODUCT NOT FOUND !\n");
    }
}

// ---Low Stock Check Function ---
void checkLowStock() {
    int threshold;
    int found_count = 0;

    printf("\n--- LOW STOCK CHECK ---\n");
    printf("Enter minimum stock threshold : ");
    if (scanf("%d", &threshold) != 1) {
     clearBuffer(); 
     return;
     }

    printf("\nProducts below %d units:\n", threshold);
    printf("| %-25s | %-10s |\n", "Product Name", "Quantity");
    printf("+---------------------------+------------+\n");

    for (int i = 0; i < current_size; i++) {
        if (productQuantities[i] < threshold) {
            printf("| %-25s | %-10d |\n", productNames[i], productQuantities[i]);
            found_count++;
        }
    }

    if (found_count == 0) {
        printf("All products meet the minimum stock level.\n");
    }
    printf("+---------------------------+------------+\n");
    clearBuffer();
}

// --- Sort Function ---
void sortInventory(int sort_option) {
    if (current_size <= 1) return;
    
    for (int i = 0; i < current_size - 1; i++) {
        for (int j = 0; j < current_size - 1 - i; j++) {
            bool should_swap = false;
            
            if (sort_option == 1 && strcmp(productNames[j], productNames[j + 1]) > 0) should_swap = true;
            else if (sort_option == 2 && productQuantities[j] < productQuantities[j + 1]) should_swap = true;
            else if (sort_option == 3 && productPrices[j] > productPrices[j + 1]) should_swap = true;
            
            if (should_swap) {
                char temp_name[NAME_LENGTH];
                int temp_qty;
                float temp_price;

                strcpy(temp_name, productNames[j]);
                strcpy(productNames[j], productNames[j + 1]);
                strcpy(productNames[j + 1], temp_name);

                temp_qty = productQuantities[j];
                productQuantities[j] = productQuantities[j + 1];
                productQuantities[j + 1] = temp_qty;

                temp_price = productPrices[j];
                productPrices[j] = productPrices[j + 1];
                productPrices[j + 1] = temp_price;
            }
        }
    }
    printf("\nINVENTORY SORTED SUCCESSFULLY.\n");
}
// Converting Currency
void convertCurrency() {
    int choice;
    
    printf("\n--- INVENTORY CURRENCY CONVERTER (1 USD = %.2f INR) ---\n", USD_RATE);
    printf("WARNING: This will update ALL prices in the system's memory.\n");
    printf("1. Convert ALL Prices from INR to Dollars (USD)\n");
    printf("2. Convert ALL Prices from Dollars (USD) to Rupees (INR)\n");
    printf("Enter choice (1 or 2): ");
    
    if (scanf("%d", &choice) != 1)
     {
        clearBuffer(); 
        printf("Invalid input.\n");
        return;
     }
    clearBuffer();
    if (current_size == 0) {
        printf("Inventory is empty. Nothing to convert.\n");
        return;
    }
    
    printf("\nConversion in Progress...\n");
    
    if (choice == 1) {
        for (int i = 0; i < current_size; i++) 
        {
            productPrices[i] /= USD_RATE;
            strcpy(currency_symbol, "$");
        }
        printf("SUCCESS! All prices converted to USD.\n");
    } else if (choice == 2)
     {
        for (int i = 0; i < current_size; i++)
         {
            productPrices[i] *= USD_RATE;
            strcpy(currency_symbol, "₹");
        }
        printf("SUCCESS! All prices converted to INR.\n");
    } else {
        printf("Invalid conversion choice.\n");
        return;
    }

    printf("Current prices are now updated in memory. Use Option 10 to SAVE changes.\n");
}
void saveAndExit() {
    FILE *fp = fopen(CSV_FILENAME, "w");
    if (fp == NULL) { printf("Error saving file...\n"); exit(1); }
    
    fprintf(fp, "NAME , QANTITY , PRICE \n");
    
    for (int i = 0; i < current_size; i++) {
        fprintf(fp, "%s,%d,%.2f\n", productNames[i], productQuantities[i], productPrices[i]);
    }
    
    fclose(fp);
    printf("Inventory saved to %s\nExiting program...\n", CSV_FILENAME);
    exit(0);
}

// --- Main Function ---

int main() {
    int choice;
    loadInventory(); 

    while (1) {
        printf("\n==== INVENTORY  SYSTEM ====\n___________________________\n1. Add Product\n2. View\n3. Update Stock\n4. Delete an Item\n5. Search Item\n7. Low Stock Check\n8. Sort Inventory\n9. Convert Currency\n10. Save & Exit\n\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            printf("INVALID INPUT...\n");
            clearBuffer();
            continue;
        }
        clearBuffer();

        if (choice == 1) {
            addProduct();
        } else if (choice == 2) {
            viewInventory();
        } else if (choice == 3) {
            updateStock();
        } else if (choice == 4) {
            deleteProduct();
        } else if (choice == 5) {
            searchProduct();
        } else if (choice == 7) {
            checkLowStock();
        } else if (choice == 8) {
            printf("SORTING OPTIONS :\n1. Name (A-Z)\n2. Quantity (High-Low)\n3. Price (Low-High)\nSort Choice (1-3): ");
            if (scanf("%d", &choice) == 1) {
                sortInventory(choice);
            } else {
                clearBuffer();
                printf("Invalid sort choice...\n");
            }
        } 
        else if (choice == 9){
            convertCurrency();
        }
        else if (choice == 10) {
            saveAndExit();
        } 
        else {
            printf("Invalid choice...\n");
        }
    }
    return 0;
}