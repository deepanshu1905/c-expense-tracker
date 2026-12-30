#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expense.h"

void init_list(ExpenseList *list)
{
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
    list->next_id = 1;
}

void free_list(ExpenseList *list)
{
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

static int ensure_capacity(ExpenseList *list)
{
    if (list->count < list->capacity)
    {
        return 1;
    }
    int new_capacity = (list->capacity == 0) ? 8 : list->capacity * 2;
    Expense *new_items = realloc(list->items, (size_t)new_capacity * sizeof(Expense));
    if (!new_items)
    {
        return 0; // Memory allocation failed
    }
    list->items = new_items;
    list->capacity = new_capacity;
    return 1;
}

int add_expense(ExpenseList *list, const char *date, const char *category, const char *note, double amount)
{
    if (!ensure_capacity(list))
    {
        return 0;
    }

    Expense *e = &list->items[list->count];
    e->id = list->next_id++;
    snprintf(e->date, MAX_DATE_LEN, "%s", date);
    snprintf(e->category, MAX_CATEGORY_LEN, "%s", (category && category[0] != '\0') ? category : "General");
    snprintf(e->note, MAX_NOTE_LEN, "%s", (note && note[0] != '\0') ? note : "-");
    e->amount = amount;

    list->count++;
    return 1;
}

void list_expenses(const ExpenseList *list)
{
    if (list->count == 0)
    {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    printf("\n%-5s %-12s %-18s %-10s %s\n", "ID", "Date", "Category", "Amount", "Note");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < list->count; i++)
    {
        const Expense *e = &list->items[i];
        printf("%-5d %-12s %-18s %-10.2f %s\n",
               e->id, e->date, e->category, e->amount, e->note);
    }
}

int delete_expense(ExpenseList *list, int id)
{
    int index = -1;
    for (int i = 0; i < list->count; i++)
    {
        if (list->items[i].id == id)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        return 0; // ID not found
    }

    // Shift remaining items left
    for (int i = index; i < list->count - 1; i++)
    {
        list->items[i] = list->items[i + 1];
    }
    list->count--;
    return 1;
}

void show_summary(const ExpenseList *list)
{
    if (list->count == 0)
    {
        printf("\nNo expenses to summarize.\n");
        return;
    }

    double total = 0.0;
    printf("\n--- Category Summary ---\n");

    for (int i = 0; i < list->count; i++)
    {
        total += list->items[i].amount;

        // Check if this category was already printed
        int already_counted = 0;
        for (int j = 0; j < i; j++)
        {
            if (strcmp(list->items[j].category, list->items[i].category) == 0)
            {
                already_counted = 1;
                break;
            }
        }
        if (already_counted)
            continue;

        // Sum all expenses in this category
        double cat_total = 0.0;
        for (int k = i; k < list->count; k++)
        {
            if (strcmp(list->items[k].category, list->items[i].category) == 0)
            {
                cat_total += list->items[k].amount;
            }
        }
        printf("%-18s : %.2f\n", list->items[i].category, cat_total);
    }

    printf("------------------------\n");
    printf("%-18s : %.2f\n", "Total Spent", total);
}

int save_to_file(const ExpenseList *list, const char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        return 0;
    }

    fprintf(fp, "id,date,category,note,amount\n");
    for (int i = 0; i < list->count; i++)
    {
        const Expense *e = &list->items[i];
        fprintf(fp, "%d,%s,%s,%s,%.2f\n",
                e->id, e->date, e->category, e->note, e->amount);
    }

    fclose(fp);
    return 1;
}

int load_from_file(ExpenseList *list, const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        return 0; // File doesn't exist yet (normal on first run)
    }

    char line[256];
    // Skip CSV header line
    if (!fgets(line, sizeof(line), fp))
    {
        fclose(fp);
        return 1;
    }

    while (fgets(line, sizeof(line), fp))
    {
        Expense temp;
        if (sscanf(line, "%d,%10[^,],%29[^,],%99[^,],%lf",
                   &temp.id, temp.date, temp.category, temp.note, &temp.amount) == 5)
        {
            if (strlen(temp.date) == 10 && temp.date[4] == ' ' && temp.date[7] == ' ')
            {
                temp.date[4] = '-';
                temp.date[7] = '-';
            }

            if (!ensure_capacity(list))
            {
                fclose(fp);
                return 0;
            }
            list->items[list->count++] = temp;
            if (temp.id >= list->next_id)
            {
                list->next_id = temp.id + 1;
            }
        }
    }

    fclose(fp);
    return 1;
}
void filter_by_month(const ExpenseList *list, const char *year_month)
{
    int found = 0;
    double total = 0.0;

    printf("\n--- Expenses for %s ---\n", year_month);
    printf("%-5s %-12s %-18s %-10s %s\n", "ID", "Date", "Category", "Amount", "Note");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < list->count; i++)
    {
        const Expense *e = &list->items[i];
        // Compare the first 7 characters (YYYY-MM)
        if (strncmp(e->date, year_month, 7) == 0)
        {
            printf("%-5d %-12s %-18s %-10.2f %s\n",
                   e->id, e->date, e->category, e->amount, e->note);
            total += e->amount;
            found++;
        }
    }

    if (found == 0)
    {
        printf("No expenses found for %s.\n", year_month);
    }
    else
    {
        printf("--------------------------------------------------------------------\n");
        printf("Total for %s (%d item(s)): %.2f\n", year_month, found, total);
    }
}