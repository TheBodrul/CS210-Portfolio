
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

// Corner Grocer grocery purchase tracker
// This class organizes item purchases and generates reports.
class GroceryTracker {
private:
    map<string, int> itemCounts;

    // Make item searches case-insensitive.
    string toLowercase(string text) const {
        transform(text.begin(), text.end(), text.begin(),
            [](unsigned char ch) {
                return static_cast<char>(tolower(ch));
            });
        return text;
    }

public:
    // Read grocery items and count their purchases.
    bool loadPurchases(const string& fileName) {
        ifstream inputFile(fileName);

        if (!inputFile.is_open()) {
            cout << "Error: Could not open " << fileName << endl;
            return false;
        }

        string item;

        while (inputFile >> item) {
            ++itemCounts[item];
        }

        inputFile.close();
        return !itemCounts.empty();
    }

    // Save the purchase counts to a backup file.
    bool saveBackup(const string& fileName) const {
        ofstream outputFile(fileName);

        if (!outputFile.is_open()) {
            cout << "Error: Could not create backup file." << endl;
            return false;
        }

        for (const auto& entry : itemCounts) {
            outputFile << entry.first << " "
                << entry.second << endl;
        }

        outputFile.close();
        return true;
    }

    // Find how often a grocery item was purchased.
    int findItemFrequency(const string& searchItem) const {
        string searchText = toLowercase(searchItem);

        for (const auto& entry : itemCounts) {
            if (toLowercase(entry.first) == searchText) {
                return entry.second;
            }
        }

        return 0;
    }

    // Display the frequency of every grocery item.
    void showAllFrequencies() const {
        cout << "\nPURCHASE FREQUENCIES\n";

        for (const auto& entry : itemCounts) {
            cout << entry.first << " "
                << entry.second << endl;
        }
    }

    // Create a text-based histogram.
    void showHistogram() const {
        cout << "\nPURCHASE HISTOGRAM\n";

        for (const auto& entry : itemCounts) {
            cout << entry.first << " "
                << string(entry.second, '*') << endl;
        }
    }
};

int main() {
    GroceryTracker tracker;

    // Load the grocery purchase records.
    if (!tracker.loadPurchases(
        "CS210_Project_Three_Input_File.txt")) {

        cout << "Check that the input file is in "
            << "the project folder." << endl;
        return 1;
    }

    // Automatically create the required backup.
    if (!tracker.saveBackup("frequency.dat")) {
        return 1;
    }

    int choice = 0;

    // Continue displaying the menu until the user exits.
    while (choice != 4) {
        cout << "\n===== CORNER GROCER =====\n";
        cout << "1. Search for a grocery item\n";
        cout << "2. Show all purchase frequencies\n";
        cout << "3. Show a purchase histogram\n";
        cout << "4. Exit\n";
        cout << "Enter your choice (1-4): ";

        if (!(cin >> choice)) {
            if (cin.eof()) {
                break;
            }

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            cout << "Please enter a number from 1 to 4.\n";
            continue;
        }

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            string itemName;

            cout << "Enter the grocery item name: ";
            getline(cin, itemName);

            cout << "Number purchased: "
                << tracker.findItemFrequency(itemName)
                << endl;
        }
        else if (choice == 2) {
            tracker.showAllFrequencies();
        }
        else if (choice == 3) {
            tracker.showHistogram();
        }
        else if (choice == 4) {
            cout << "Thank you for using Corner Grocer!\n";
        }
        else {
            cout << "Please enter a number from 1 to 4.\n";
        }
    }

    return 0;
}
