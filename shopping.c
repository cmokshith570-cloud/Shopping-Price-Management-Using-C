#include <stdio.h>//header file
// #define is used to declare vaciables globally
#define MAX_ITEMS 50
// Stores the details for one product
struct Product {
    int id;
    char name[30];
    float price;
};
int main() {
    struct Product store[MAX_ITEMS];
    int count = 0;
    int choice, i, j, searchId, qty, found;

    // Stores the return value of scanf for input validation
    int inputresult,ch;

    // Stores the quantity of each product added to the customer's bill
    int billQty[MAX_ITEMS] = {0};

    float totalBill, discount, tax, finalAmount;

    while (1) {
        printf("\n=== SHOPPING PRICE MANAGEMENT ===\n");
        printf("1. Add New Product\n");
        printf("2. View All Products\n");
        printf("3. Update Product Price\n");
        printf("4. Sort Products by Price (Low to High)\n");
        printf("5. Generate Customer Bill\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        // Check that the menu choice is a number

        // Stores scanf result to validate the menu input
        inputresult=scanf("%d",&choice);

        if (inputresult != 1) {
            printf("Invalid input. Please enter a number.\n");
            // Clear the invalid input from the input buffer
            while (getchar() != '\n');
            continue;
        }
        switch (choice) {
            case 1:
                if (count >= MAX_ITEMS) {
                    printf("Store inventory is full!\n");
                    break;
                }
                printf("Enter Product ID: ");
                if (scanf("%d", &store[count].id) != 1) {
                    printf("Invalid product ID.\n");
                    while (getchar() != '\n');
                    break;
                }

                // Prevents zero or negative product IDs
                if (store[count].id <= 0) 
                {
                    printf("Product ID must be positive.\n");
                    break;
                }

                // Check whether the product ID already exists
                found = 0;
                for (i = 0; i < count; i++) {
                    if (store[i].id == store[count].id) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    printf("That product ID already exists.\n");
                    break;
                }

                printf("Enter Product Name : ");
                if (scanf(" %[^\n]", store[count].name) != 1) {
                    printf("Invalid product name.\n");
                    break;
                }

                printf("Enter Product Price: ");
                if (scanf("%f", &store[count].price) != 1) {
                    printf("Invalid price.\n");
                    while (getchar() != '\n');
                    break;
                }

                if (store[count].price < 0) {
                    printf("Price cannot be negative.\n");
                    break;
                }

                count++;
                printf("Product added successfully!\n");
                break;

            case 2:
                if (count == 0) {
                    printf("No products available.\n");
                    break;
                }

                printf("\n%s %s %s\n", "ID", "Name", "Price");
                printf("------------------------------------------\n");

                for (i = 0; i < count; i++) {
                    printf("%d %s %.2f\n",
                           store[i].id, store[i].name, store[i].price);
                }
                break;

            case 3:
                printf("Enter Product ID to update price: ");
                if (scanf("%d", &searchId) != 1) {
                    printf("Invalid product ID.\n");
                    while (getchar() != '\n');
                    break;
                }

                found = 0;
                for (i = 0; i < count; i++) {
                    if (store[i].id == searchId) {
                        printf("Current price of %s: %.2f\n",
                               store[i].name, store[i].price);
                        printf("Enter new price: ");

                        if (scanf("%f", &store[i].price) != 1) {
                            printf("Invalid price.\n");
                            while (getchar() != '\n');
                            break;
                        }

                        if (store[i].price < 0) {
                            printf("Price cannot be negative.\n");
                            break;
                        }

                        printf("Price updated!\n");
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf("Product ID not found.\n");
                }
                break;

            case 4:
                // Sort products by price using bubble sort
                for (i = 0; i < count - 1; i++) {
                    for (j = 0; j < count - i - 1; j++) {
                        if (store[j].price > store[j + 1].price) {
                            struct Product temp = store[j];
                            store[j] = store[j + 1];
                            store[j + 1] = temp;
                        }
                    }
                }

                // Displays a confirmation message after sorting
                printf("Products sorted by price (Low to High).\n");

                // Displays the product details in sorted order
                printf("\n%-10s %-20s %-10s\n",
                       "ID", "Name", "Price");

                for (i = 0; i < count; i++) {
                    printf("%-10d %-20s %.2f\n",
                           store[i].id,
                           store[i].name,
                           store[i].price);
                }
                break;

            case 5:
                if (count == 0) {
                    printf("No products in store to bill.\n");
                    break;
                }

                totalBill = 0.0;

                // Resets all product quantities before generating a new bill
                for (i = 0; i < count; i++) 
                {
                    billQty[i] = 0;
                }

                // Add products to the bill until the user enters 0
                while (1) {
                    printf("Enter Product ID to add to bill (0 to finish): ");

                    if (scanf("%d", &searchId) != 1) {
                        printf("Invalid product ID.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    if (searchId == 0) {
                        break;
                    }

                    found = 0;
                    for (i = 0; i < count; i++) {
                        if (store[i].id == searchId) {
                            printf("Enter quantity for %s: ", store[i].name);

                            if (scanf("%d", &qty) != 1) {
                                printf("Invalid quantity.\n");
                                while (getchar() != '\n');
                                found = 1;
                                break;
                            }

                            if (qty <= 0) {
                                printf("Invalid quantity. Skipping item.\n");
                                found = 1;
                                break;
                            }

                            // Adds the purchased quantity to the corresponding product
                            billQty[i] += qty;

                            // Calculates and adds the product amount to the total bill
                            totalBill += store[i].price * qty;

                            printf("Added %.2f to bill.\n",
                                   store[i].price * qty);
                            found = 1;
                            break;
                        }
                    }

                    if (!found) {
                        printf("Product ID not found.\n");
                    }
                }

                // Apply a 10% discount when the subtotal exceeds 1000
                discount = (totalBill > 1000.0) ? totalBill * 0.10 : 0.0;

                // Calculate 5% tax on the discounted subtotal
                tax = (totalBill - discount) * 0.05;
                finalAmount = (totalBill - discount) + tax;

                // Displays the detailed customer invoice
                printf("\n========== FINAL INVOICE ==========\n");

                // Displays the column headings of the invoice
                printf("%-20s %-10s %-10s %-10s\n",
                       "Product", "Price", "Quantity", "Amount");

                // Displays only the products purchased by the customer
                for (i = 0; i < count; i++) 
                {
                    if (billQty[i] > 0) 
                    {
                        printf("%-20s %-10.2f %-10d %-10.2f\n",
                               store[i].name,
                               store[i].price,
                               billQty[i],
                               store[i].price * billQty[i]);
                    }
                }

                // Displays the subtotal, discount, tax and final amount
                printf("-----------------------------------\n");
                printf("Subtotal   : %.2f\n", totalBill);
                printf("Discount   : %.2f\n", discount);
                printf("Tax (5%%)   : %.2f\n", tax);
                printf("Total Due  : %.2f\n", finalAmount);
                printf("===================================\n");
                break;

            case 6:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
