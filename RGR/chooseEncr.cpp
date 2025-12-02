#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include "encHead.h"

using namespace std;

enum class choice { Atbash, Vigenere, Vernam, RSA, Exit, Invalid };

choice selectCipher(const string& input) {
    if (input == "1") return choice::Atbash;
    if (input == "2") return choice::Vigenere;
    if (input == "3") return choice::Vernam;
    if (input == "4") return choice::RSA;
    if (input == "0") return choice::Exit;
    return choice::Invalid;
}

bool isValidFile(const string& filename) {
    ifstream file(filename);
    return file.is_open();
}

string getValidFileName() {
    string fileName;

    while (true) {
        cout << "Enter file name: ";
        cin >> fileName;

        if (isValidFile(fileName)) {
            return fileName;
        }

        cout << "Invalid file name! Repeat the input." << endl;
    }
}

void displayMenu() {
    cout << "\nChoose a cipher:\n";
    cout << "Press <1> to select the Atbash cipher\n";
    cout << "Press <2> to select the Vigenere cipher\n";
    cout << "Press <3> to select the Vernam cipher\n";
    cout << "Press <4> to select the RSA\n";
    cout << "Press <0> to exit the program\n";
    cout << "Your choice: ";
}

bool processCipher(choice choice, const string& fileName) {
    switch (choice) {
    case choice::Atbash:
        return atbash(fileName);
    case choice::Vigenere:
        return vigenere(fileName);
    case choice::Vernam:
        return vernam(fileName);
    case choice::RSA:
        return rsa(fileName);
    default:
        return false;
    }
}

void encryption() {
    string fileName = getValidFileName();

    while (true) {
        displayMenu();

        string input;
        cin >> input;

        //input = "4";

        choice choice = selectCipher(input);

        if (choice == choice::Exit) {
            cout << "Exiting program." << endl;
            exit(0);
        }

        if (choice == choice::Invalid) {
            cout << "You entered an incorrect value. Please try again." << endl;
            continue;
        }

        if (processCipher(choice, fileName)) {
            system("notepad outputText.txt");
        }
        else {
            cout << "Encryption failed. Please try again." << endl;
        }
    }
}