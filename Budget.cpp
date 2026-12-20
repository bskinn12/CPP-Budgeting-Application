#include "Budget.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <cmath>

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

// Saves income and expenses to an external text file
void Budget::SaveData() const {
   try {
      ofstream outFile("data.txt");

      if (!outFile.is_open()) {
         throw runtime_error("Unable to open data file.");
      }

      // Saves the monthly income
      outFile << setprecision(17);
      outFile << monthlyIncome.GetAmount() << endl;

      // Saves each expense from the vector
      for (const auto& expense : expenses) {
         outFile << expense.GetAmount() << " "
                 << quoted(expense.GetCategory()) << " "
                 << quoted(expense.GetDescription()) << endl;
      }

      outFile.close();

      if (outFile.fail()) {
         throw runtime_error("Unable to save budget data.");
      }

      cout << "Budget data successfully saved." << endl;
   }
   catch (const exception& excpt) {
      cout << "Error saving data: " << excpt.what() << endl;
   }
}

// Loads previously saved income and expenses
void Budget::LoadData() {
   try {
      ifstream inFile("data.txt");

      if (!inFile.is_open()) {
         throw runtime_error("Unable to open data file.");
      }

      double amount;
      string category;
      string description;
      string line;

      Income savedIncome;
      vector<Expense> savedExpenses;

      // Loads the monthly income
      if (!(inFile >> amount) || !isfinite(amount) || amount < 0) {
         throw runtime_error("Invalid saved income.");
      }

      savedIncome.SetAmount(amount);
      savedIncome.SetDescription("Monthly Income");

      getline(inFile, line);

      // Reads and validates each saved expense
      while (getline(inFile, line)) {
         istringstream expenseData(line);

         if (!(expenseData >> amount >> quoted(category)
                           >> quoted(description))) {
            throw runtime_error("Invalid saved expense.");
         }

         if (!isfinite(amount) || amount <= 0) {
            throw runtime_error("Invalid expense amount.");
         }

         if (category != "Needs" && category != "Wants"
             && category != "Savings") {
            throw runtime_error("Invalid expense category.");
         }

         Expense savedExpense;

         savedExpense.SetAmount(amount);
         savedExpense.SetCategory(category);
         savedExpense.SetDescription(description);

         savedExpenses.push_back(savedExpense);
      }

      if (inFile.bad()) {
         throw runtime_error("Unable to read budget data.");
      }

      // Replaces the current budget after successful loading
      monthlyIncome = savedIncome;
      expenses = savedExpenses;

      cout << "Budget data successfully loaded." << endl;
   }
   catch (const exception& excpt) {
      cout << "Error loading data: " << excpt.what() << endl;
   }
}
