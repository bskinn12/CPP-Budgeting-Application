#include "Income.h"
#include <iostream>
#include <iomanip>

// Displays the income description and amount
void Income::PrintInfo() const {
   cout << "Income: " << GetDescription() << endl;
   cout << "Amount: $" << fixed << setprecision(2)
        << GetAmount() << endl;
}
