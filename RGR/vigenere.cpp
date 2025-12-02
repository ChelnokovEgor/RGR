#include<iostream>
#include<vector>
#include<string>
#include <fstream>
#include <Windows.h>

using namespace std;

enum class choice { Encrypt, Decrypt, Check, ivalid };

choice vigenereSelect(const string str) {
    if (str == "1") return choice::Encrypt;
    if (str == "2") return choice::Decrypt;
    if (str == "3") return choice::Check;
    return choice::ivalid;
}

const int N = 95;

void createAlhabet(string& alphabet, vector<string>& table, int n) {
    for (int i = 32; i < 127; i++) {
        alphabet += (char)i;
    }

    for (int i = 0; i < alphabet.size(); i++) {
        for (int j = 0; j < alphabet.size(); j++) {
            table[i].push_back(alphabet[(j + i) % n]);
        }
    }
}

bool legitKey(const string& str) {
    for (char c : str) {
        if ((c >= 'à' && c <= 'ÿ') || (c >= 'À' && c <= 'ß')) {
            return true;
        }
    }
    return false;
}

string encrypt(const string& alphabet, const string& key, string& line, const vector<string>& table) {
    for (int i = 0; i < line.size(); i++) {
        line[i] = table[alphabet.find(key[i % key.size()])][alphabet.find(line[i])];
    }
    return line;
}
string decrypt(const string& alphabet, const string& key, string& line, const vector<string>& table, int n) {
    for (int i = 0; i < line.size(); i++) {
        int m = alphabet.find(line[i]);
        int k = alphabet.find(key[i % key.size()]);
        line[i] = alphabet[(m - k + n) % n];
    }
    return line;
}

bool vigenere(const string& fileName)
{
    string output;
    string path = "outputText.txt";
    ofstream fout;
    string command;
    string key;

    string alphabet;
    vector<string> table(N);
    createAlhabet(alphabet, table, N);

    do {
        cout << "Enter the key: ";
        cin >> key;

        if (legitKey(key)) {
            cout << "Use only latin letters and numbers. Try again." << endl;
        }
    } while (legitKey(key));

    /*
    for (auto i : table) {
       for (auto j : i) {
           cout << j << " ";
       }
       cout << endl;
   }
   */
   

    cout << "Encrypt, decrypt, quick check?\n";
    cout << "Enter <1>, <2>, <3>.\n";
    cout << "Enter: ";
    cin >> command;


    switch (vigenereSelect(command))
    {
    case choice::Encrypt: 
    {
        ifstream fin(fileName);
        string line;
        fout.open(path);

        while (getline(fin, line)) {
            output = encrypt(alphabet, key, line, table);
            cout << "\n" << output;
            fout << output + "\n";

        }
        fout.close();
        cout << "\n\n\n";
        return true;
    }
    case choice::Decrypt:
    {
        ifstream fin(fileName);
        string line;
        fout.open(path);

        while (getline(fin, line)) {

            output = encrypt(alphabet, key, line, table);
            cout << output + "\n";
            fout << output << "\n";

            output = decrypt(alphabet, key, line, table, N);
            cout << output + "\n";
            fout << output << "\n";
        }
        fout.close();
        cout << "\n\n\n";
        return true;
    }
    case choice::Check:
    {
        ifstream fin(fileName);
        string line;
        fout.open(path);

        while (getline(fin, line)) {
            cout << line + "\n";
            fout << line << "\n";

            output = encrypt(alphabet, key, line, table);
            cout << output + "\n";
            fout << output << "\n";

            output = decrypt(alphabet, key, line, table, N);
            cout << output + "\n\n";
            fout << output << "\n\n";
        }

        fout.close();
        cout << "\n\n\n";
        return true;
    }
    default:
        cout << "You entered an incorrect value. Repeat the request." << endl;
        cout << "\n\n\n";
        return false;
        break;
    }


}
