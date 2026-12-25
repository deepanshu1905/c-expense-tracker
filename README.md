# CLI Expense Tracker in C

A lightweight, persistent command-line expense tracker built in C. It uses dynamic memory allocation, modular multi-file architecture, and CSV file storage to help you record, view, categorize, and manage daily expenses directly from the terminal.

## Features
- **Add Expenses:** Record date, category, optional notes, and amount with auto-incrementing IDs.
- **Formatted Table View:** Display all saved expenses in clean, aligned columns.
- **Category Summary:** Automatically group expenses by category and calculate total spending.
- **Safe Deletion:** Preview expenses with IDs before deleting, with an option to cancel.
- **CSV Persistence:** Automatically loads from and saves to `data/expenses.csv` (compatible with Excel & Google Sheets).
- **Safe Input Handling:** Uses `fgets`, `strtol`, and `strtod` to prevent buffer overflows and infinite loops on invalid input.

## Project Structure
```text
c-expense-tracker/
├── data/
│   └── expenses.csv     # Auto-generated on save
├── src/
│   ├── expense.h        # Struct definitions & function prototypes
│   ├── expense.c        # Core logic, dynamic array, and CSV I/O
│   └── main.c           # CLI menu and safe input helpers
├── .gitignore
└── README.md