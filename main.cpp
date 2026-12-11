// Number System Converter
// CS101 - Introduction to Computer Systems
// Converts between Decimal, Binary, Octal and Hexadecimal

#include <iostream>
#include <string>
using namespace std;

// Convert one character ('0'-'9' or 'A'-'F') to its value
int charToValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1; // not a valid digit
}

// Convert a value (0-15) to its character
char valueToChar(int v) {
    if (v < 10) return '0' + v;
    return 'A' + (v - 10);
}

// Check that every digit of the number is allowed in this base
bool isValid(string number, int base) {
    if (number.empty()) return false;
    for (int i = 0; i < number.length(); i++) {
        int v = charToValue(number[i]);
        if (v == -1 || v >= base) return false;
    }
    return true;
}

// Any base -> Decimal
long long toDecimal(string number, int base) {
    long long result = 0;
    for (int i = 0; i < number.length(); i++) {
        result = result * base + charToValue(number[i]);
    }
    return result;
}

// Decimal -> Any base (repeated division)
string fromDecimal(long long number, int base) {
    if (number == 0) return "0";
    string result = "";
    while (number > 0) {
        int remainder = number % base;
        result = valueToChar(remainder) + result;
        number = number / base;
    }
    return result;
}

// Menu choice -> base
int choiceToBase(int choice) {
    if (choice == 1) return 10;
    if (choice == 2) return 2;
    if (choice == 3) return 8;
    if (choice == 4) return 16;
    return 0;
}

void showMenu() {
    cout << "  1) Decimal      (base 10)\n";
    cout << "  2) Binary       (base 2)\n";
    cout << "  3) Octal        (base 8)\n";
    cout << "  4) Hexadecimal  (base 16)\n";
}

int main() {
    char again = 'y';

    cout << "=====================================\n";
    cout << "       NUMBER SYSTEM CONVERTER       \n";
    cout << "=====================================\n";

    while (again == 'y' || again == 'Y') {
        int fromChoice, toChoice;

        cout << "\nConvert FROM:\n";
        showMenu();
        cout << "Your choice: ";
        cin >> fromChoice;

        int fromBase = choiceToBase(fromChoice);
        if (fromBase == 0) {
            cout << "Invalid choice!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        string number;
        cout << "Enter the number: ";
        cin >> number;

        if (!isValid(number, fromBase)) {
            cout << "Error: \"" << number << "\" is not a valid base "
                 << fromBase << " number.\n";
            continue;
        }

        long long decimal = toDecimal(number, fromBase);

        cout << "\nConvert TO:\n";
        showMenu();
        cout << "  5) All systems\n";
        cout << "Your choice: ";
        cin >> toChoice;

        if (toChoice == 5) {
            cout << "\n----- Results -----\n";
            cout << "Decimal     : " << fromDecimal(decimal, 10) << "\n";
            cout << "Binary      : " << fromDecimal(decimal, 2)  << "\n";
            cout << "Octal       : " << fromDecimal(decimal, 8)  << "\n";
            cout << "Hexadecimal : " << fromDecimal(decimal, 16) << "\n";
        } else {
            int toBase = choiceToBase(toChoice);
            if (toBase == 0) {
                cout << "Invalid choice!\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }
            cout << "\nResult: " << number << " (base " << fromBase << ") = "
                 << fromDecimal(decimal, toBase) << " (base " << toBase << ")\n";
        }

        cout << "\nConvert another number? (y/n): ";
        cin >> again;
    }

    cout << "\nThank you for using the converter!\n";
    return 0;
}
