#include "Transaction.h"

// Sets the dollar amount of the transaction
void Transaction::SetAmount(double userAmount) {
   amount = userAmount;
}

// Sets the description of the transaction
void Transaction::SetDescription(string userDescription) {
   description = userDescription;
}

// Returns the dollar amount of the transaction
double Transaction::GetAmount() const {
   return amount;
}

// Returns the description of the transaction
string Transaction::GetDescription() const {
   return description;
}
