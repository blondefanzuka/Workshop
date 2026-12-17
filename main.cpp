#include "Staque.h"

// Defined in Tests.cpp (Tests all the errors that might occur) 
// I put it in a seperate file not to overcrowd the main
void runTests();

// Function to make sure the user doesnt input smth invalid
int readInt() {
    int value;

    if (cin >> value)
        return value;

    if (cin.eof())
        throw runtime_error("Input ended");

    cin.clear();
    cin.ignore(10000, '\n');
    throw invalid_argument("Invalid input");
}
// Main menu
void menu() {
    cout << "------------------------" << endl;
    cout << "      Zuka's STAQUE    " << endl;
    cout << "------------------------" << endl;
    cout << "1. Insert a number" << endl;
    cout << "2. Remove one element" << endl;
    cout << "3. Remove an even or odd element" << endl;
    cout << "4. Remove multiple elements" << endl;
    cout << "5. Remove a value" << endl;
    cout << "6. Display the Staque" << endl;
    cout << "7. Search for a value" << endl;
    cout << "8. Reverse the Staque" << endl;
    cout << "9. Create and display a deep copy" << endl;
    cout << "10. Compare two Staques" << endl;
    cout << "11. Clear the Staque" << endl;
    cout << "12. Exit" << endl;
    cout << "13. Run tests and demonstration" << endl;
    cout << "------------------------" << endl;
    cout << "Enter your choice: ";
}

int main() {
    Staque s;
    int choice;

    // Keep showing the menu until the user exits on their own
    while (true) {
        menu();
        // Put the whole thing in a try block in case of an error
        try {
            choice = readInt();
            switch (choice) {
            case 1: {
                cout << "Enter a number: ";
                int value = readInt();
                s.insert(value);
                break;
            }
            case 2: {
                int value = s.remove();
                cout << "Removed: " << value << endl;
                break;
            }
            case 3: {
                cout << "1. Even" << endl;
                cout << "2. Odd" << endl;
                cout << "Enter your choice: ";
                int parity = readInt();
                if (parity != 1 && parity != 2)
                    throw invalid_argument("Invalid choice entered");

                // True removes an even value and false removes an odd one
                int value = s.remove(parity == 1);
                cout << "Removed: " << value << endl;
                break;
            }
            case 4: {
                cout << "Number of even values: ";
                int even = readInt();
                cout << "Number of odd values: ";
                int odd = readInt();
                int removed = s.remove(even, odd);
                cout << "Removed " << removed << " elements" << endl;
                break;
            }
            case 5: {
                cout << "Enter a value: ";
                int value = readInt();
                if (s.removeValue(value))
                    cout << "Value removed" << endl;
                else
                    cout << "Value not found" << endl;
                break;
            }

            case 6: {
                cout << s << endl;
                cout << "Size: " << s.getSize() << endl;
                break;
            }
            case 7: {
                cout << "Enter a value: ";
                int value = readInt();
                int occurrences = s.count(value);

                if (occurrences == 0)
                    cout << "Value not found" << endl;
                else
                    cout << "Occurrences: " << occurrences << endl;

                break;
            }

            case 8: {
                s.reverse();
                cout << "Staque reversed" << endl;
                break;
            }

            case 9: {
                Staque copy(s);
                cout << "Original: " << s << endl;
                cout << "Copy: " << copy << endl;
                break;
            }

            case 10: {
                // Create a second Staque for the comparison
                Staque other;

                cout << "Number of elements: ";
                int number = readInt();
                if (number < 0)
                    throw invalid_argument("Invalid number of elements");

                for (int i = 0; i < number; i++) {
                    cout << "Enter a value: ";
                    other.insert(readInt());
                }

                cout << "First Staque: " << s << endl;
                cout << "Second Staque: " << other << endl;
                if (s == other)
                    cout << "The Staques are equal" << endl;
                else
                    cout << "The Staques are not equal" << endl;

                break;
            }

            case 11: {
                s.clear();
                cout << "Staque cleared" << endl;
                break;
            }
            case 12:
                return 0;
            case 13: // To run the testing requirement
                runTests();
                break;

            default:
                throw invalid_argument("Invalid choice");
            }
        }
        // Show the error and return to the menu unless the input has ended
        catch (const exception &e) {
            cout << e.what() << endl;
            if (cin.eof())
                return 0;
        }
    }
}
