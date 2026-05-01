#include <stdio.h>
#include <string.h>

#define MAX 100

// Stacks
char backStack[MAX][100];
char forwardStack[MAX][100];
int backTop = -1, forwardTop = -1;

// Current page
char current[100] = "Home";

// Push function
void push(char stack[MAX][100], int *top, char url[]) {
    if (*top < MAX - 1) {
        (*top)++;
        strcpy(stack[*top], url);
    }
}

// Pop function
void pop(char stack[MAX][100], int *top, char url[]) {
    if (*top >= 0) {
        strcpy(url, stack[*top]);
        (*top)--;
    }
}

// Visit new page
void visit(char url[]) {
    push(backStack, &backTop, current);
    strcpy(current, url);

    // Clear forward stack
    forwardTop = -1;

    printf("Visited: %s\n", current);
}

// Go Back
void goBack() {
    if (backTop == -1) {
        printf("No pages in back history\n");
        return;
    }

    push(forwardStack, &forwardTop, current);
    pop(backStack, &backTop, current);

    printf("Back to: %s\n", current);
}

// Go Forward
void goForward() {
    if (forwardTop == -1) {
        printf("No pages in forward history\n");
        return;
    }

    push(backStack, &backTop, current);
    pop(forwardStack, &forwardTop, current);

    printf("Forward to: %s\n", current);
}

// Display current page
void display() {
    printf("Current Page: %s\n", current);
}

int main() {
    int choice;
    char url[100];

    while (1) {
        printf("\n--- Browsing History Simulation ---\n");
        printf("1. Visit New Page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Current Page\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter URL: ");
                scanf("%s", url);
                visit(url);
                break;

            case 2:
                goBack();
                break;

            case 3:
                goForward();
                break;

            case 4:
                display();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
