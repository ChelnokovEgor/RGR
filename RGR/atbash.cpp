#include <iostream>
#include <string>
#include <stdio.h>
#include <string.h> 
#include <fstream>

using namespace std;

enum class choice { Encrypt, Decrypt, Check, ivalid };

choice atbashSelect(const string str) {
	if (str == "1") return choice::Encrypt;
	if (str == "2") return choice::Decrypt;
	if (str == "3") return choice::Check;
	return choice::ivalid;
}

const char bigA = 'A';
const char bigZ = 'Z';
const char smallA = 'a';
const char smallZ = 'z';

string crypt(string& line) {
	for (int i = 0; i < line.length(); i++) {
		char ch = line[i];
		if (ch >= bigA && ch <= bigZ) {
			line[i] = bigZ - ch + bigA;
		}
		else if (ch >= smallA && ch <= smallZ) {
			line[i] = smallZ - ch + smallA;
		}
	}
	return line;

}

bool atbash(const string& fileName) {
	string output;
	string path = "outputText.txt";
	ofstream fout;

	string command;

	cout << "Encrypt, decrypt, quick check?\n";
	cout << "Enter <1>, <2>, <3>.\n";
	cout << "Enter: ";
	cin >> command;


	switch (atbashSelect(command))
	{
	case choice::Encrypt:
	{
		ifstream fin(fileName);
		string line;
		fout.open(path);

		while (getline(fin, line)) {
			output = crypt(line);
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
			output = crypt(line);
			cout << output + "\n";
			fout << output << "\n";

			output = crypt(output);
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

			output = crypt(line);
			cout << output + "\n";
			fout << output << "\n";

			output = crypt(output);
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