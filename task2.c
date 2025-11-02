#include <stdio.h>
#include <string.h>
#include <ctype.h>

void getCustomerDetails(char custName[], char custCNIC[]) {
    printf("\n=== Enter Customer Details ===\n");
    printf("Customer Name: ");
    scanf(" %[^\n]", custName);
    printf("Customer CNIC: ");
    scanf(" %[^\n]", custCNIC);
    printf("Customer details recorded successfully!\n");
    printf("===============================\n");
}


void showProducts(int codes[], int stock[], float priceList[], int totalItems) {
    printf("\n========= Product Inventory =========\n");
    printf("Code\tIn Stock\tUnit Price\n");
    printf("-------------------------------------\n");
    for (int i = 0; i < totalItems; i++) {
        printf("%03d\t%8d\t$%.2f\n", codes[i], stock[i], priceList[i]);
    }
    printf("-------------------------------------\n");
}


void addItemToCart(int codes[], int stock[], float priceList[], int totalItems,
                   int cartCodes[], int cartQty[], float cartPrice[], int currentIndex) {

    int chosenCode, qtyNeeded;
    printf("\n=== Add Item to Cart ===\n");
    showProducts(codes, stock, priceList, totalItems);

    printf("Enter product code: ");
    scanf("%d", &chosenCode);
    printf("Enter quantity: ");
    scanf("%d", &qtyNeeded);

    int foundIndex = -1;
    for (int i = 0; i < totalItems; i++) {
        if (codes[i] == chosenCode) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Error: Product code %03d not found.\n", chosenCode);
        return;
    }

    if (stock[foundIndex] < qtyNeeded) {
        printf("Error: Insufficient quantity available. Only %d in stock.\n", stock[foundIndex]);
        return;
    }

    stock[foundIndex] -= qtyNeeded;
    cartCodes[currentIndex] = codes[foundIndex];
    cartQty[currentIndex] = qtyNeeded;
    cartPrice[currentIndex] = priceList[foundIndex];

    printf("Added %d of product %03d to cart.\n", qtyNeeded, chosenCode);
    printf("Remaining stock: %d\n", stock[foundIndex]);
    printf("==========================\n");
}

void calculateBill(int cartQty[], float cartPrice[], int cartSize,
                   float *grossTotal, float *discount, float *netTotal, int *billFlag) {

    *grossTotal = 0.0;
    *discount = 0.0;
    *netTotal = 0.0;

    for (int i = 0; i < cartSize; i++) {
        *grossTotal += cartQty[i] * cartPrice[i];
    }

    printf("\n=== Bill Summary ===\n");
    printf("Subtotal: $%.2f\n", *grossTotal);

    char response[10];
    char promo[20];
    char validCode[] = "Eid2025";

    printf("Do you have a promo code? (yes/no): ");
    scanf("%s", response);

    for (int i = 0; response[i]; i++)
        response[i] = tolower(response[i]);

    if (strcmp(response, "yes") == 0) {
        printf("Enter promo code: ");
        scanf("%s", promo);

        if (strcmp(promo, validCode) == 0) {
            *discount = *grossTotal * 0.25;
            printf("Promo applied! 25%% discount activated.\n");
        } else {
            printf("Invalid promo code entered.\n");
        }
    }

    *netTotal = *grossTotal - *discount;
    printf("Discount: -$%.2f\n", *discount);
    printf("Total Payable: $%.2f\n", *netTotal);
    printf("=====================\n");
    *billFlag = 1;
}

void printInvoice(char name[], char cnic[], float subtotal, float discount, float payable,
                  int customerAdded, int billDone) {

    printf("\n********** FINAL INVOICE **********\n");

    if (!customerAdded)
        printf("Customer details not entered.\n");
    else {
        printf("Name: %s\n", name);
        printf("CNIC: %s\n", cnic);
    }

    printf("\n------ BILL DETAILS ------\n");
    if (!billDone)
        printf("Bill not calculated yet.\n");
    else {
        printf("Subtotal:\t$%.2f\n", subtotal);
        printf("Discount:\t-$%.2f\n", discount);
        printf("----------------------------\n");
        printf("Amount Due:\t$%.2f\n", payable);
    }

    printf("******************************\n");
    printf("Thank you for shopping!\n");
}

int main() {
    int productCodes[] = {1, 2, 3, 4};
    int productStock[] = {50, 10, 20, 8};
    float productPrices[] = {100.0, 200.0, 300.0, 150.0};
    int totalProducts = 4;

    char custName[100];
    char custCNIC[20];
    int custEntered = 0;

    int cartCodes[50];
    int cartQty[50];
    float cartPrice[50];
    int cartItems = 0;

    float subtotal = 0.0, discount = 0.0, totalPayable = 0.0;
    int billReady = 0;
    int menuChoice;

    do {
        printf("\n========== Supermarket Menu ==========\n");
        printf("1. Enter Customer Info\n");
        printf("2. View Product Inventory\n");
        printf("3. Add Product to Cart\n");
        printf("4. Generate Bill (Apply Promo)\n");
        printf("5. Show Final Invoice\n");
        printf("6. Exit Program\n");
        printf("=====================================\n");
        printf("Enter your choice: ");
        scanf("%d", &menuChoice);

        switch (menuChoice) {
            case 1:
                getCustomerDetails(custName, custCNIC);
                custEntered = 1;
                break;
            case 2:
                showProducts(productCodes, productStock, productPrices, totalProducts);
                break;
            case 3:
                addItemToCart(productCodes, productStock, productPrices, totalProducts,
                              cartCodes, cartQty, cartPrice, cartItems);
                cartItems++;
                break;
            case 4:
                calculateBill(cartQty, cartPrice, cartItems,
                              &subtotal, &discount, &totalPayable, &billReady);
                break;
            case 5:
                printInvoice(custName, custCNIC, subtotal, discount, totalPayable,
                             custEntered, billReady);
                break;
            case 6:
                printf("Exiting program... Goodbye!\n");
                break;
            default:
                printf("Invalid input! Please select between 1–6.\n");
        }

    } while (menuChoice != 6);

    return 0;
}
