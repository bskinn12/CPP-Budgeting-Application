#include <iostream>
#include <string>
#include <limits>
#include "Budget.h"

using namespace std;

int main() {
   // Creates the budget object
   Budget myBudget;

   int choice = 0;

   // Continues displaying the menu until the user exits
   while (choice != 5) {
      cout << "\n===== 50/30/20 Budgeting Application =====" << endl;
      cout << "1. Enter monthly income" << endl;
      cout << "2. Add expense" << endl;
      cout << "3. View transactions" << endl;
      cout << "4. View budget summary" << endl;
      cout << "5. Exit" << endl;
      cout << "\nEnter your choice: ";
      cin >> choice;

      // Checks for invalid menu input
      if (cin.fail()) {
         cin.clear();
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
         cout << "Invalid choice. Please try again." << endl;
         continue;
      }

      // Allows the user to enter their monthly income
      if (choice == 1) {
         Income userIncome;
         double amount;

         cout << "Enter monthly income: $";
         cin >> amount;

         // Checks that the income is valid
         if (cin.fail() || amount < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid income amount." << endl;
            continue;
         }

         userIncome.SetAmount(amount);
         userIncome.SetDescription("Monthly Income");

         myBudget.SetIncome(userIncome);

         cout << "Income successfully recorded." << endl;
      }

      // Allows the user to record an expense
      else if (choice == 2) {
         Expense userExpense;
         string description;
         double amount;
         int categoryChoice;

         // Collects the expense description
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
         cout << "Enter expense description: ";
         getline(cin, description);

         // Collects the expense amount
         cout << "Enter expense amount: $";
         cin >> amount;

         if (cin.fail() || amount <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid expense amount." << endl;
            continue;
         }

         // Allows the user to categorize the expense
         cout << "\nSelect a category:" << endl;
         cout << "1. Needs" << endl;
         cout << "2. Wants" << endl;
         cout << "3. Savings" << endl;
         cout << "Enter category: ";
         cin >> categoryChoice;

         if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid category." << endl;
            continue;
         }

         if (categoryChoice == 1) {
            userExpense.SetCategory("Needs");
         }
         else if (categoryChoice == 2) {
            userExpense.SetCategory("Wants");
         }
         else if (categoryChoice == 3) {
            userExpense.SetCategory("Savings");
         }
         else {
            cout << "Invalid category." << endl;
            continue;
         }

         // Stores the expense information in the budget
         userExpense.SetDescription(description);
         userExpense.SetAmount(amount);

         myBudget.AddExpense(userExpense);

         cout << "Expense successfully recorded." << endl;
      }

      // Displays all recorded transactions
      else if (choice == 3) {
         myBudget.PrintTransactions();
      }

      // Displays the 50/30/20 budget summary
      else if (choice == 4) {
         myBudget.PrintSummary();
      }

      // Exits the application
      else if (choice == 5) {
         cout << "Thank you for using the budgeting application!"
              << endl;
      }

      // Handles invalid menu choices
      else {
         cout << "Invalid choice. Please try again." << endl;
      }
   }

   return 0;
}
