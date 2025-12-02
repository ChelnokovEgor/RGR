#include<iostream>
#include<string>
#include<ctime>
#include<random>
#include<windows.h>
#include<fstream>
#include<sstream>

#include <bitset>

using namespace std;


enum class choice { Encrypt, Decrypt, Check, ivalid };

choice vernamSelect(const string str) {
	if (str == "1") return choice::Encrypt;
	if (str == "2") return choice::Decrypt;
	if (str == "3") return choice::Check;
	return choice::ivalid;
}

string crypt(const string& line, int key) {
	string str;
	mt19937 gen(key);
	uniform_int_distribution<int> dis(0, 255);

	for (char c : line) {
		int k = dis(gen);
		char v = c ^ (k & 0xFF);

		int cc = c;
		int kk = k;
		int vv = v;

		//cout << c << "|" << bitset<8>(cc) << " " << k << "|" << bitset<8>(kk) << " " << v << "|" << bitset<8>(vv) << endl;
		str += v;
	}
	return str;
}

bool vernam(const string& fileName) {
	string output;
	string path = "outputText.txt";
	ofstream fout;

	string key;
again:
	cout << "Enter the key: ";
	cin >> key;

	try {
		for (int i = 0; i < key.length(); i++) {
			if (!isdigit(key[i])) {
				throw 2222;
			}
		}
		if (key.empty()) {
			throw 2222;
		}

		cout << endl;

	}
	catch (int ex) {
		cout << "Error " << ex << "! Use only numbers. Try again." << endl;
		goto again;
	}

	cout << "Encrypt, decrypt, quick check?\n";
	cout << "Enter <1>, <2>, <3>.\n";
	cout << "Enter: ";
	string command;
	cin >> command;

	switch (vernamSelect(command))
	{
	case choice::Encrypt:
	{
		ifstream fin(fileName);
		string line;
		fout.open(path);

		while (getline(fin, line)) {
			output = crypt(line, stoi(key));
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
			output = crypt(line, stoi(key));
			cout << "\n" << output;
			fout << output + "\n";

			output = crypt(output, stoi(key));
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

			output = crypt(line, stoi(key));
			cout << output + "\n";
			fout << output << "\n";

			output = crypt(output, stoi(key));
			cout << output + "\n\n";
			fout << output << "\n\n";
		}

		cout << "\n\n\n";
		return true;
	}
	default:
		cout << "You entered an incorrect value. Repeat the request." << endl;
		cout << "\n\n\n";
		return false;
	}
}