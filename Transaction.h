#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

// Base class for income and expenses
class Transaction {
   private:
      // Stores information about the transaction
      double amount = 0.0;
      string description;

   public:
      // Setter functions to assign transaction information
      void SetAmount(double userAmount);
      void SetDescription(string userDescription);

      // Getter functions to retrieve transaction information
      double GetAmount() const;
      string GetDescription() const;
};

#endif
