#include <stdio.h>
#include <string.h>

#define MAX_EXPENSES 100

struct Expense
{
    float amount;
    char category[50];
    char date[20];
};

struct Expense expenses[MAX_EXPENSES];
int expenseCount = 0;

void mainMenu();
void addExpense();
void displayExpenses();
void searchCategory();
void totalSpending();
void monthlyTotal();
void deleteExpense();

int main()
{
    mainMenu();
    return 0;
}

void mainMenu()
{
    int choice;

    do
    {
        printf("\n--- FINANCE TRACKER ---\n");
        printf("1. Add Expense\n");
        printf("2. Show All Expenses\n");
        printf("3. Search by Category\n");
        printf("4. Total Spending\n");
        printf("5. Monthly Total\n");
        printf("6. Delete Expense\n");
        printf("7. Exit\n");
        printf("Choose option: ");

        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addExpense();
            break;
        case 2:
            displayExpenses();
            break;
        case 3:
            searchCategory();
            break;
        case 4:
            totalSpending();
            break;
        case 5:
            monthlyTotal();
            break;
        case 6:
            deleteExpense();
            break;
        }

    } while (choice != 7);
}

void addExpense()
{
    if (expenseCount >= MAX_EXPENSES)
    {
        printf("Limit reached.\n");
        return;
    }

    float amount;
    char category[50];
    char date[20];

    printf("Enter amount: ");
    scanf("%f", &amount);
    getchar();

    printf("Enter category: ");
    fgets(category, sizeof(category), stdin);
    category[strcspn(category, "\n")] = 0;

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%19s", date);

    expenses[expenseCount].amount = amount;
    strcpy(expenses[expenseCount].category, category);
    strcpy(expenses[expenseCount].date, date);

    expenseCount++;

    printf("Expense added.\n");
}

void displayExpenses()
{
    if (expenseCount == 0)
    {
        printf("No expenses yet.\n");
        return;
    }

    printf("\nIdx  Date         Category      Amount\n");
    printf("-----------------------------------------\n");

    for (int i = 0; i < expenseCount; i++)
    {
        printf("%3d  %-12s %-12s PKR%.2f\n",
               i + 1,
               expenses[i].date,
               expenses[i].category,
               expenses[i].amount);
    }
}

void searchCategory()
{
    if (expenseCount == 0)
    {
        printf("No expenses yet.\n");
        return;
    }

    char target[50];
    getchar();
    printf("Enter category to search: ");
    fgets(target, sizeof(target), stdin);
    target[strcspn(target, "\n")] = 0;

    int found = 0;

    printf("\nMatches:\n");
    printf("-----------------------------------------\n");

    for (int i = 0; i < expenseCount; i++)
    {
        if (strcmp(expenses[i].category, target) == 0)
        {
            printf("%-12s %-12s PKR%.2f\n",
                   expenses[i].date,
                   expenses[i].category,
                   expenses[i].amount);
            found = 1;
        }
    }

    if (!found)
        printf("No results.\n");
}

void totalSpending()
{
    float total = 0;

    for (int i = 0; i < expenseCount; i++)
        total += expenses[i].amount;

    printf("Total spent: PKR%.2f\n", total);
}

void monthlyTotal()
{
    if (expenseCount == 0)
    {
        printf("No expenses yet.\n");
        return;
    }

    char month[8];
    printf("Enter month (YYYY-MM): ");
    scanf("%7s", month);

    float total = 0;

    for (int i = 0; i < expenseCount; i++)
    {
        if (strncmp(expenses[i].date, month, 7) == 0)
            total += expenses[i].amount;
    }

    printf("Total for %s: PKR%.2f\n", month, total);
}

void deleteExpense()
{
    if (expenseCount == 0)
    {
        printf("Nothing to delete.\n");
        return;
    }

    int index;
    displayExpenses();
    printf("Enter index to delete: ");
    scanf("%d", &index);

    if (index < 1 || index > expenseCount)
    {
        printf("Invalid index.\n");
        return;
    }

    for (int i = index - 1; i < expenseCount - 1; i++)
        expenses[i] = expenses[i + 1];

    expenseCount--;

    printf("Deleted.\n");
}