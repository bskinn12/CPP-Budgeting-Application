#include "Budget.h"
#include <iostream>
#include <iomanip>

// Sets the user's monthly income
void Budget::SetIncome(const Income& userIncome) {
   monthlyIncome = userIncome;
}

// Adds an expense to the vector
void Budget::AddExpense(const Expense& userExpense) {
   expenses.push_back(userExpense);
}

// Calculates the total amount of all expenses
double Budget::GetTotalExpenses() const {
   double total = 0.0;

   for (int i = 0; i < expenses.size(); ++i) {
      total += expenses.at(i).GetAmount();
   }

   return total;
}

// Calculates total spending for a specific category
double Budget::GetCategoryTotal(string category) const {
   double total = 0.0;

   for (int i = 0; i < expenses.size(); ++i) {
      if (expenses.at(i).GetCategory() == category) {
         total += expenses.at(i).GetAmount();
      }
   }

   return total;
}

// Calculates how much money is remaining
double Budget::GetRemainingBalance() const {
   return monthlyIncome.GetAmount() - GetTotalExpenses();
}

// Displays income and all recorded expenses
void Budget::PrintTransactions() const {
   cout << "\n===== Transactions =====" << endl;

   monthlyIncome.PrintInfo();

   for (int i = 0; i < expenses.size(); ++i) {
      cout << endl;
      expenses.at(i).PrintInfo();
   }
}

// Displays the recommended budget and actual spending
void Budget::PrintSummary() const {
   double income = monthlyIncome.GetAmount();

   // Calculates the recommended budget for each category
   double needsBudget = income * 0.50;
   double wantsBudget = income * 0.30;
   double savingsBudget = income * 0.20;

   cout << fixed << setprecision(2);

   cout << "\n===== Budget Summary =====" << endl;
   cout << "Monthly Income: $" << income << endl;

   // Displays the recommended budget
   cout << "\nRecommended Budget:" << endl;
   cout << "Needs: $" << needsBudget << endl;
   cout << "Wants: $" << wantsBudget << endl;
   cout << "Savings: $" << savingsBudget << endl;

   // Displays actual spending and savings allocations
   cout << "\nActual Allocations:" << endl;
   cout << "Needs: $" << GetCategoryTotal("Needs") << endl;
   cout << "Wants: $" << GetCategoryTotal("Wants") << endl;
   cout << "Savings: $" << GetCategoryTotal("Savings") << endl;

   // Displays totals and remaining balance
   cout << "\nTotal Allocated: $" << GetTotalExpenses() << endl;
   cout << "Remaining Balance: $" << GetRemainingBalance() << endl;
}
