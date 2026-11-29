#ifndef INCOME_H
#define INCOME_H

#include "Transaction.h"

// Derived class that represents income
class Income : public Transaction {
   public:
      void PrintInfo() const;
};

#endif
