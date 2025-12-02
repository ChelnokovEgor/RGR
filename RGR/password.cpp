#include <iostream>
#include <string>
#include "passHead.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "RUS");

    const string password = "1111";
    const int maxAttemts = 3;

    for (int attempt = 1; attempt <= maxAttemts; attempt++) {
        cout << "Enter the password (" << attempt << "/" << maxAttemts << "): ";
        string input;
        cin >> input;

        if (input == password) {
            encryption();
            return 0;
        }
        if (attempt < maxAttemts) {
            cout << "Invalid password. Repeat the request. Amount of attempts: " << (maxAttemts - attempt) << endl;
        }
    }
    cout << "The number of attempts has ended. The program is shutting down." << endl;
    return 1;
}