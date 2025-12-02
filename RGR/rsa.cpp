#include<iostream>
#include<string>
#include<ctime>
#include<random>
#include<windows.h>
#include<fstream>
#include<sstream>

using namespace std;

enum class choice { Encrypt, Decrypt, Check, ivalid };

choice rsaSelect(const string str) {
	if (str == "1") return choice::Encrypt;
	if (str == "2") return choice::Decrypt;
	if (str == "3") return choice::Check;
	return choice::ivalid;
}

struct EuclidResult {
	long long gcd;
	long long u;
	long long v;
};

struct Parameter {
	long long p;
	long long q;
	long long n;
	long long phi;
	long long e;
	long long d;
};

bool is_prime(long long n) {
	if (n <= 1) return false;
	if (n == 2) return true;
	if (n % 2 == 0) return false;

	for (long long i = 3; i * i <= n; i += 2) {
		if (n % i == 0) {
			return false;
		}
	}
	return true;
}

EuclidResult extendedEuclid(long long a, long long b) {
	if (b == 0) {
		return { a, 1, 0 };
	}

	EuclidResult result = extendedEuclid(b, a % b);
	long long u = result.v;
	long long v = result.u - (a / b) * result.v;

	return { result.gcd, u, v };
}

long long modularInverse(long long c, long long m) {
	if (m <= 0) {
		cout << "Modul must be positive" << endl;
		return -1;
	}

	EuclidResult result = extendedEuclid(c, m);

	if (result.gcd != 1) {
		cout << "No inverse element" << endl;
	}

	return (result.u % m + m) % m;
}

long long po(long long a, long long x, long long m) {
	long long result = 1;
	a = a % m; 

	while (x > 0) {
		
		if (x % 2 == 1) {
			result = (result * a) % m;
		}
		a = (a * a) % m;
		x = x / 2;
	}
	return result;
}

long long generate_large_prime() {
	long long bits = 15;
	random_device rd;
	mt19937 gen(rd());

	long long min_val = static_cast<long long>(pow(2, bits - 1));
	long long max_val = static_cast<long long>(pow(2, bits)) - 1;

	uniform_int_distribution<long long> dis(min_val, max_val);

	while (true) {
		long long candidate = dis(gen);
		if (is_prime(candidate)) {
			return candidate;
		}
	}
}

void setting(Parameter& set) {
	set.p = generate_large_prime();
	set.q = generate_large_prime();

	while (set.p == set.q) {
		set.q = generate_large_prime();
	}

	set.n = set.p * set.q;
	set.phi = (set.p - 1) * (set.q - 1);

	random_device rd;
	mt19937 gen(rd());

	long long min_val = 7;
	long long max_val = set.phi;

	uniform_int_distribution<long long> dis(min_val, max_val);

	set.e = dis(gen);

	while (extendedEuclid(set.e, set.phi).gcd != 1) {
		if (set.e >= set.phi) {
			set.e = set.e / 2;
		}
		set.e++;
	}

	set.d = modularInverse(set.e, set.phi);

}

string encrypt(string line, Parameter set) {
	string str;

	for (long long i = 0; line[i] != '\0'; i++)
	{
		long long char_code = static_cast<long long>(line[i]);
		long long encrypted_char = po(char_code, set.e, set.n);

		//cout << " p|" << set.p << " q|" << set.q << " n|" << set.n << " phi|" << set.phi << " d|" << set.d << " e|" << set.e << " enc|" << encrypted_char << endl;

		str += to_string(encrypted_char) + " ";
	}
	return str;
}

string decrypt(string line, Parameter set) {
	string str;
	stringstream ss(line);
	string token;

	while (ss >> token) {
		long long encrypted_char = stoll(token);
		long long decrypted_char = po(encrypted_char, set.d, set.n);

		//cout << " p|" << set.p << " q|" << set.q << " n|" << set.n << " phi|" << set.phi << " d|" << set.d << " e|" << set.e << " dec|" << decrypted_char << endl;

		str += static_cast<char>(decrypted_char);
	}
	return str;
}

bool rsa(const string& fileName) {

	string output;
	string path = "outputText.txt";
	ofstream fout;


	cout << "Encrypt, decrypt, quick check?\n";
	cout << "Enter <1>, <2>, <3>.\n";
	cout << "Enter: ";
	string command;
	cin >> command;
	
	//command = "2";

	switch (rsaSelect(command))
	{
	case choice::Encrypt:
	{
		ifstream fin(fileName);
		string line;
		fout.open(path);

		Parameter set;
		setting(set);

		while (getline(fin, line)) {
			output = encrypt(line, set);
			//cout << "\n" << output;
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

		Parameter set;
		setting(set);

		while (getline(fin, line)) {
			output = encrypt(line, set);
			//cout << "\n" << output;
			fout << output + "\n";

			output = decrypt(output, set);
			//cout << output + "\n";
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

		Parameter set;
		setting(set);

		/*
		set.p = 24019;
		set.q = 25759;
		set.n = 618705421;
		set.phi = 618655644;
		set.d = 133202033;
		set.e = 351427121;
		*/

		while (getline(fin, line)) {
			cout << line + "\n";
			fout << line << "\n";

			output = encrypt(line, set);
			cout << output + "\n";
			fout << output << "\n";

			output = decrypt(output, set);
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
