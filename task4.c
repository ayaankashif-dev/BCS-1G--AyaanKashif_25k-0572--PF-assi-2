#include <stdio.h>

#define LIMIT 100

void push(int stack[], int *top);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[LIMIT];
    int top = -1;
    int choice;

    printf("=== Stack Operations ===\n");

    do {
        printf("\n1. PUSH\n2. POP\n3. PEEK\n4. DISPLAY\n0. EXIT\n> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: push(stack, &top); 
            break;
            case 2: pop(stack, &top); 
            break;
            case 3: peek(stack, top); 
            break;
            case 4: display(stack, top); 
            break;
            case 0: printf("Closing program...\n");
            break;
            default: printf("Invalid input.\n");
        }
    } while (choice != 0);

    return 0;
}


void push(int stack[], int *top) {
    if (*top == LIMIT - 1) {
        printf("Stack Overflow! Cannot push more.\n");
        return;
    }
    int num;
    printf("Enter value to push: ");
    scanf("%d", &num);
    stack[++(*top)] = num;
    printf("Pushed %d onto stack.\n", num);
}


void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow! Nothing to pop.\n");
        return;
    }
    printf("Popped %d from stack.\n", stack[*top]);
    (*top)--;
}

void peek(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Top element: %d\n", stack[top]);
}

void display(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("\n--- Stack Elements ---\n");
    for (int i = top; i >= 0; i--)
        printf("%d\n", stack[i]);
}
