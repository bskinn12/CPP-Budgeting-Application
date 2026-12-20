#ifndef BUDGET_H
#define BUDGET_H

#include "Income.h"
#include "Expense.h"
#include <vector>

// Class that manages income and expenses
class Budget {
   private:
      // Stores monthly income and a list of expenses
      Income monthlyIncome;
      vector<Expense> expenses;

   public:
      // Functions to assign income and add expenses
      void SetIncome(const Income& userIncome);
      void AddExpense(const Expense& userExpense);

      // Functions to calculate spending
      double GetTotalExpenses() const;
      double GetCategoryTotal(string category) const;
      double GetRemainingBalance() const;

      // Functions to display financial information
      void PrintTransactions() const;
      void PrintSummary() const;

      // Functions to save and load budget information
      void SaveData() const;
      void LoadData();
};

#endif
