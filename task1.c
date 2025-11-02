#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LEN 50

int findBookIndex(int isbns[], int count, int isbn) {
    for (int i = 0; i < count; i++) {
        if (isbns[i] == isbn)
            return i;
    }
    return -1;
}

void addNewBook(int isbns[], char titles[][TITLE_LEN], float prices[], int quantities[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Inventory full. Cannot add more books.\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    if (findBookIndex(isbns, *count, isbn) != -1) {
        printf("Error: A book with this ISBN already exists.\n");
        return;
    }

    isbns[*count] = isbn;

    printf("Enter Title: ");
    getchar(); 
    fgets(titles[*count], TITLE_LEN, stdin);

    
    size_t len = strlen(titles[*count]);
    if (len > 0 && titles[*count][len - 1] == '\n')
        titles[*count][len - 1] = '\0';

    printf("Enter Price: ");
    scanf("%f", &prices[*count]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[*count]);

    (*count)++;
    printf("Book added successfully!\n");
}

void processSale(int isbns[], int quantities[], int count) {
    int isbn, qtySold;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    int index = findBookIndex(isbns, count, isbn);
    if (index == -1) {
        printf("Error: Book not found.\n");
        return;
    }

    printf("Enter number of copies sold: ");
    scanf("%d", &qtySold);

    if (qtySold > quantities[index]) {
        printf("Error: Not enough stock. Available quantity: %d\n", quantities[index]);
    } else {
        quantities[index] -= qtySold;
        printf("Sale processed. Remaining quantity: %d\n", quantities[index]);
    }
}

void generateLowStockReport(int isbns[], char titles[][TITLE_LEN], int quantities[], int count) {
    printf("\n--- Low Stock Report (Quantity < 5) ---\n");
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Quantity: %d\n", isbns[i], titles[i], quantities[i]);
            found = 1;
        }
    }

    if (!found)
        printf("All books are sufficiently stocked.\n");
}

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][TITLE_LEN];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int count = 0;
    int choice;

    do {
        printf("\n=== Liberty Books Inventory System ===\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, &count);
                break;
            case 2:
                processSale(isbns, quantities, count);
                break;
            case 3:
                generateLowStockReport(isbns, titles, quantities, count);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}