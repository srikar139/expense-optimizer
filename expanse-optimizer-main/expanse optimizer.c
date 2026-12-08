#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Expense {
    char category[50];  // Fixed: changed from char to char array
    float amount;
    struct Expense* next;
} Expense;

Expense* head = NULL;

void addExpense(const char* category, float amount) {
    Expense* newNode = (Expense*)malloc(sizeof(Expense));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    // Safe copy of category name
    strncpy(newNode->category, category, sizeof(newNode->category) - 1);
    newNode->category[sizeof(newNode->category) - 1] = '\0';

    newNode->amount = amount;
    newNode->next = head;
    head = newNode;
}

float displayAndTotal(void) {
    float total = 0.0f;
    printf("\nYour Expenses:\n");
    for (Expense* p = head; p; p = p->next) {
        printf("Category: %s, Amount: %.2f\n", p->category, p->amount);
        total += p->amount;
    }
    return total;
}

void freeList(void) {
    Expense* p = head;
    while (p) {
        Expense* nxt = p->next;
        free(p);
        p = nxt;
    }
    head = NULL;
}

int main(void) {
    float amount = 0.0f, budget = 0.0f;
    const char* categories[] = {"Food", "Transport", "Entertainment"};

    for (int i = 0; i < 3; i++) {
        printf("Enter %s expense: ", categories[i]);
        if (scanf("%f", &amount) != 1) {
            fprintf(stderr, "Invalid input for amount\n");
            return EXIT_FAILURE;
        }
        addExpense(categories[i], amount);
    }

    printf("Enter your budget: ");
    if (scanf("%f", &budget) != 1) {
        fprintf(stderr, "Invalid input for budget\n");
        freeList();
        return EXIT_FAILURE;
    }

    float total = displayAndTotal();

    if (total <= budget) {
        printf("You're within budget! Total spent: %.2f\n", total);
    } else {
        printf("Over budget by %.2f! Consider reducing spending.\n", total - budget);
    }

    freeList();
    return 0;
}
