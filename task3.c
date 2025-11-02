#include <stdio.h>

void updateSector(int rows, int cols, int grid[rows][cols]);
void checkSector(int rows, int cols, int grid[rows][cols]);
void systemReport(int rows, int cols, int grid[rows][cols]);

int main() {
    int rows, cols;
    printf("Enter grid rows: ");
    scanf("%d", &rows);
    printf("Enter grid columns: ");
    scanf("%d", &cols);

    if (rows <= 0 || cols <= 0) {
        printf("Invalid grid size.\n");
        return 0;
    }

    int grid[rows][cols];
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            grid[r][c] = 0;

    int choice;
    do {
        printf("\n=== IESCO Grid Control ===\n");
        printf("1. Update Sector Status\n");
        printf("2. View Sector Status\n");
        printf("3. System Diagnostic Report\n");
        printf("0. Exit\n> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: updateSector(rows, cols, grid); break;
            case 2: checkSector(rows, cols, grid); break;
            case 3: systemReport(rows, cols, grid); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}


void updateSector(int rows, int cols, int grid[rows][cols]) {
    int r, c, flag, value;
    printf("Enter sector row (0-%d): ", rows-1);
    scanf("%d", &r);
    printf("Enter sector column (0-%d): ", cols-1);
    scanf("%d", &c);

    if (r < 0 || r >= rows || c < 0 || c >= cols) {
        printf("Invalid sector location.\n");
        return;
    }

    printf("Select flag:\n1. Power (bit0)\n2. Overload (bit1)\n3. Maintenance (bit2)\n> ");
    scanf("%d", &flag);
    printf("Set(1) or Clear(0)? ");
    scanf("%d", &value);

    int bit = flag - 1;
    if (value == 1)
        grid[r][c] |= (1 << bit); 
    else
        grid[r][c] &= ~(1 << bit);  

    printf("Sector [%d,%d] updated successfully.\n", r, c);
}


void checkSector(int rows, int cols, int grid[rows][cols]) {
    int r, c;
    printf("Enter sector row: ");
    scanf("%d", &r);
    printf("Enter sector column: ");
    scanf("%d", &c);

    if (r < 0 || r >= rows || c < 0 || c >= cols) {
        printf("Invalid coordinates.\n");
        return;
    }

    int val = grid[r][c];
    printf("\nStatus for Sector [%d,%d]:\n", r, c);
    printf("Power: %s\n", (val & 1) ? "ON" : "OFF");
    printf("Overload: %s\n", (val & (1 << 1)) ? "YES" : "NO");
    printf("Maintenance: %s\n", (val & (1 << 2)) ? "Required" : "OK");
}


void systemReport(int rows, int cols, int grid[rows][cols]) {
    int overload = 0, maintenance = 0;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] & (1 << 1)) overload++;
            if (grid[r][c] & (1 << 2)) maintenance++;
        }
    }

    printf("\n=== System Diagnostic ===\n");
    printf("Overloaded sectors: %d\n", overload);
    printf("Maintenance required sectors: %d\n", maintenance);
}
