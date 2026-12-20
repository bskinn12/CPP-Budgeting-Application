#include <iostream>
#include <string>
#include <limits>
#include <map>
#include <iomanip>
#include <cmath>
#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include "json.hpp"
#include "Budget.h"

using namespace std;

int main() {
   // Creates the budget object
   Budget myBudget;

   int choice = 0;

   // Continues displaying the menu until the user exits
   while (choice != 8) {
      cout << "\n===== 50/30/20 Budgeting Application =====" << endl;
      cout << "1. Enter monthly income" << endl;
      cout << "2. Add expense" << endl;
      cout << "3. View transactions" << endl;
      cout << "4. View budget summary" << endl;
      cout << "5. Convert currency" << endl;
      cout << "6. Save data" << endl;
      cout << "7. Load data" << endl;
      cout << "8. Exit" << endl;
      cout << "\nEnter your choice: ";
      cin >> choice;

      // Prevents an infinite loop if the input stream closes
      if (cin.eof() && cin.fail()) {
         break;
      }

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
         if (cin.fail() || !isfinite(amount) || amount < 0) {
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

         // Checks that the expense amount is valid
         if (cin.fail() || !isfinite(amount) || amount <= 0) {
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

      // Allows the user to convert a budget to another currency
      else if (choice == 5) {
         map<string, double> exchangeRates;
         double budget;
         double rate;
         double convertedBudget;
         string currencyCode;

         // Connects to the exchange rate API
         cout << "Fetching live exchange rates from the web..." << endl;

         httplib::Client client("https://api.frankfurter.dev");

         auto res = client.Get("/v1/latest?base=USD");

         // Checks if the API request was successful
         if (!res) {
            cout << "Error: Unable to connect to the API." << endl;
            continue;
         }
         else if (res->status != 200) {
            cout << "Error: HTTP status code " << res->status << endl;
            continue;
         }

         // Parses the JSON data and stores the rates in a map
         try {
            nlohmann::json data = nlohmann::json::parse(res->body);

            for (auto it = data.at("rates").begin(); it != data.at("rates").end(); ++it) {
               exchangeRates[it.key()] = it.value().get<double>();
            }
         }
         catch (const nlohmann::json::exception& excpt) {
            cout << "Error parsing JSON: " << excpt.what() << endl;
            continue;
         }

         cout << "Success! Data loaded." << endl;

         // Collects the budget amount
         cout << "\nEnter your budget in USD: ";
         cin >> budget;

         // Checks that the budget amount is valid
         if (cin.fail() || !isfinite(budget) || budget < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid budget amount." << endl;
            continue;
         }

         // Collects the desired currency
         cout << "Enter the 3-letter currency code to convert to (e.g., EUR, JPY): ";
         cin >> currencyCode;

         // Checks if the currency exists in the map
         if (cin.fail() || exchangeRates.find(currencyCode) == exchangeRates.end()) {
            cout << "Invalid currency code." << endl;
            continue;
         }

         // Calculates the converted budget
         rate = exchangeRates.at(currencyCode);
         convertedBudget = budget * rate;

         // Displays the results
         cout << fixed << setprecision(2);

         cout << "\nCurrent USD to " << currencyCode
              << " exchange rate: " << rate << endl;

         cout << "Your converted budget is: "
              << convertedBudget << " " << currencyCode << endl;
      }

      // Saves the current budget to an external text file
      else if (choice == 6) {
         myBudget.SaveData();
      }

      // Loads previously saved budget information
      else if (choice == 7) {
         myBudget.LoadData();
      }

      // Exits the application
      else if (choice == 8) {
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