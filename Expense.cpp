#include "Expense.h"
#include <iostream>
#include <iomanip>

// Sets the category of the expense
void Expense::SetCategory(string userCategory) {
   category = userCategory;
}

// Returns the category of the expense
string Expense::GetCategory() const {
   return category;
}

// Displays the expense description, amount, and category
void Expense::PrintInfo() const {
   cout << "Expense: " << GetDescription() << endl;
   cout << "Amount: $" << fixed << setprecision(2)
        << GetAmount() << endl;
   cout << "Category: " << category << endl;
}
