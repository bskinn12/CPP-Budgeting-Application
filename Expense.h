#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transaction.h"

// Derived class that represents expenses
class Expense : public Transaction {
   private:
      // Stores the spending category
      string category;

   public:
      // Setter and getter for the expense category
      void SetCategory(string userCategory);
      string GetCategory() const;

      // Displays the expense information
      void PrintInfo() const;
};

#endif
