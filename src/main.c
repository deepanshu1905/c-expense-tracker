#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "expense.h"

// Helper to safely read a line of text and strip the trailing newline
static void read_line(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin))
    {
        size_t len = strcspn(buffer, "\n");
        if (buffer[len] == '\n')
        {
            buffer[len] = '\0';
        }
        else
        {
            // Clear leftover characters (including '\n') from stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        }
    }
    else
    {
        buffer[0] = '\0';
    }
    // Replace commas with semicolons so CSV formatting never breaks
    for (size_t i = 0; buffer[i] != '\0'; i++)
    {
        if (buffer[i] == ',')
        {
            buffer[i] = ';';
        }
    }
}

// Helper to safely read an integer (prevents infinite loops on bad input)
static int read_int(const char *prompt, int *out_value)
{
    char buf[64];
    char *endptr;
    read_line(prompt, buf, sizeof(buf));
    long val = strtol(buf, &endptr, 10);
    if (endptr == buf || *endptr != '\0')
    {
        return 0;
    }
    *out_value = (int)val;
    return 1;
}

// Helper to safely read a positive decimal amount
static int read_double(const char *prompt, double *out_value)
{
    char buf[64];
    char *endptr;
    read_line(prompt, buf, sizeof(buf));
    double val = strtod(buf, &endptr);
    if (endptr == buf || *endptr != '\0' || val <= 0.0)
    {
        return 0;
    }
    *out_value = val;
    return 1;
}
// Validates YYYY-MM-DD or YYYY MM DD and normalizes it to YYYY-MM-DD
static int normalize_date(char *date)
{
    if (strlen(date) != 10)
        return 0;
    if ((date[4] != '-' && date[4] != ' ') || (date[7] != '-' && date[7] != ' '))
    {
        return 0;
    }

    for (int i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
            continue;
        if (!isdigit((unsigned char)date[i]))
            return 0;
    }

    date[4] = '-';
    date[7] = '-';

    int year = 0, month = 0, day = 0;
    if (sscanf(date, "%4d-%2d-%2d", &year, &month, &day) != 3)
        return 0;
    if (month < 1 || month > 12 || day < 1 || day > 31)
        return 0;

    return 1;
}

// Validates YYYY-MM or YYYY MM and normalizes it to YYYY-MM
static int normalize_month(char *ym)
{
    if (strlen(ym) != 7)
        return 0;
    if (ym[4] != '-' && ym[4] != ' ')
        return 0;

    for (int i = 0; i < 7; i++)
    {
        if (i == 4)
            continue;
        if (!isdigit((unsigned char)ym[i]))
            return 0;
    }

    ym[4] = '-';

    int year = 0, month = 0;
    if (sscanf(ym, "%4d-%2d", &year, &month) != 2)
        return 0;
    if (month < 1 || month > 12)
        return 0;

    return 1;
}

static void print_menu(void)
{
    printf("\n====== CLI Expense Tracker ======\n");
    printf("1. Add Expense\n");
    printf("2. View All Expenses\n");
    printf("3. Category Summary\n");
    printf("4. Delete Expense by ID\n");
    printf("5. Filter by Month (YYYY-MM)\n");
    printf("6. Save & Exit\n");
    printf("=================================\n");
}

int main(void)
{
    ExpenseList list;
    init_list(&list);

    if (load_from_file(&list, DATA_FILE))
    {
        printf("Loaded %d expense(s) from %s.\n", list.count, DATA_FILE);
    }
    else
    {
        printf("Starting fresh (no existing %s found).\n", DATA_FILE);
    }

    int running = 1;
    while (running)
    {
        print_menu();
        int choice = 0;
        if (!read_int("Choose an option (1-6): ", &choice))
        {
            printf("Invalid input. Please enter a number from 1 to 6.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            char date[MAX_DATE_LEN];
            char category[MAX_CATEGORY_LEN];
            char note[MAX_NOTE_LEN];
            double amount = 0.0;

            // Inside case 1:
            read_line("Date (YYYY-MM-DD): ", date, sizeof(date));
            if (!normalize_date(date))
            {
                printf("Invalid date format. Please use YYYY-MM-DD (e.g. 2026-12-30).\n");
                break;
            }
            read_line("Category (e.g. Food, Travel, Books): ", category, sizeof(category));
            read_line("Note (optional): ", note, sizeof(note));

            if (!read_double("Amount: ", &amount))
            {
                printf("Invalid amount. Must be a positive number.\n");
                break;
            }

            if (add_expense(&list, date, category, note, amount))
            {
                printf("Expense added with ID #%d!\n", list.items[list.count - 1].id);
            }
            else
            {
                printf("Error: Could not allocate memory.\n");
            }
            break;
        }
        case 2:
            list_expenses(&list);
            break;

        case 3:
            show_summary(&list);
            break;

        case 4:
        {
            if (list.count == 0)
            {
                printf("\nNo expenses to delete.\n");
                break;
            }
            list_expenses(&list);

            int id = 0;
            if (!read_int("\nEnter Expense ID to delete (0 to cancel): ", &id))
            {
                printf("Invalid ID.\n");
                break;
            }
            if (id == 0)
            {
                printf("Delete cancelled.\n");
                break;
            }
            if (delete_expense(&list, id))
            {
                printf("Expense #%d deleted.\n", id);
            }
            else
            {
                printf("Expense #%d not found.\n", id);
            }
            break;
        }
        case 5:
        {
            if (list.count == 0)
            {
                printf("\nNo expenses recorded yet.\n");
                break;
            }
            char ym[8];
            read_line("Enter month (YYYY-MM): ", ym, sizeof(ym));
            if (!normalize_month(ym))
            {
                printf("Invalid format. Please use YYYY-MM (e.g. 2026-12).\n");
                break;
            }
            filter_by_month(&list, ym);
            break;
        }
        case 6:
            if (save_to_file(&list, DATA_FILE))
            {
                printf("Saved %d expense(s) to %s. Goodbye!\n", list.count, DATA_FILE);
            }
            else
            {
                printf("Error: Could not save to %s (make sure the 'data' folder exists).\n", DATA_FILE);
            }
            running = 0;
            break;

        default:
            printf("Please choose a valid option (1-6).\n");
            break;
        }
    }

    free_list(&list);
    return 0;
}