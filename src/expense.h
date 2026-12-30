#ifndef EXPENSE_H
#define EXPENSE_H

#define MAX_DATE_LEN 11      // "YYYY-MM-DD" + '\0'
#define MAX_CATEGORY_LEN 30
#define MAX_NOTE_LEN 100
#define DATA_FILE "data/expenses.csv"

typedef struct {
    int id;
    char date[MAX_DATE_LEN];
    char category[MAX_CATEGORY_LEN];
    char note[MAX_NOTE_LEN];
    double amount;
} Expense;

typedef struct {
    Expense *items;   // Dynamic array of expenses
    int count;        // Current number of expenses
    int capacity;     // Allocated array size
    int next_id;      // Auto-incrementing ID for new entries
} ExpenseList;

// Memory management
void init_list(ExpenseList *list);
void free_list(ExpenseList *list);

// Core operations
int add_expense(ExpenseList *list, const char *date, const char *category, const char *note, double amount);
void list_expenses(const ExpenseList *list);
int delete_expense(ExpenseList *list, int id);
void show_summary(const ExpenseList *list);
void filter_by_month(const ExpenseList *list, const char *year_month);

// File persistence (CSV)
int load_from_file(ExpenseList *list, const char *filename);
int save_to_file(const ExpenseList *list, const char *filename);

#endif