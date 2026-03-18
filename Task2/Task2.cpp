#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

//--------------------------
string name, password;
vector<string> user_names;
vector<string> user_passwords;

// Declaration Functions
void load_users();
void register_user();
void login_user();

//--------------------------
// Main function
int main() {
	load_users();

	bool choice_taken = true;
	short choice;

	while (choice_taken) {
		cout << "\nWelcome to our system\n";
		cout << "1- Register\n";
		cout << "2- Login\n";
		cout << "Enter your choice: ";
		cin >> choice;
		choice_taken = false;

		if (choice != 1 && choice != 2) {
			cout << "Invalid choice! Try again.\n";
			choice_taken = true;
		}
	}

	switch (choice) {
	case 1:
		register_user();
		cout << "Do you want to login? (y/n): ";
		char answer;
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
			login_user();
		break;
	case 2:
		login_user();
		break;
	}

	return 0;
}

//--------------------------
// Load users from file
void load_users() {
	ifstream file("users.txt");
	if (file.is_open()) {
		string line;
		while (getline(file, line)) {
			istringstream iss(line);
			string uname, upass;
			iss >> uname >> upass;
			user_names.push_back(uname);
			user_passwords.push_back(upass);
		}
		file.close();
	}
}

//--------------------------
// Register Function
void register_user() {
	bool check_name = true;
	while (check_name) {
		cout << "Enter your username: ";
		cin >> name;
		check_name = false;
		for (int i = 0; i < user_names.size(); i++) {
			if (name == user_names[i]) {
				cout << "This username already exists. Please choose another one.\n";
				check_name = true;
				break;
			}
		}
	}

	user_names.push_back(name);

	bool check_password = true;
	while (check_password) {
		cout << "Enter your password (at least 6 characters): ";
		cin >> password;
		if (password.length() >= 6)
			check_password = false;
		else
			cout << "Password too short. Try again.\n";
	}

	user_passwords.push_back(password);

	// Write to file
	ofstream file("users.txt", ios::app);
	if (file.is_open()) {
		file << name << " " << password << endl;
		file.close();
	}

	cout << "Account created successfully!\n";
}

//--------------------------
// Login Function
void login_user() {
	string correct_password;
	bool found_name = false;

	// Check username
	while (!found_name) {
		cout << "Enter your username: ";
		cin >> name;

		for (int i = 0; i < user_names.size(); i++) {
			if (name == user_names[i]) {
				found_name = true;
				correct_password = user_passwords[i];
				cout << "Welcome back " << name << "!\n";
				break;
			}
		}

		if (!found_name) {
			cout << "User not found. Try again.\n";
		}
	}

	// Check password
	bool password_correct = false;
	while (!password_correct) {
		cout << "Enter your password: ";
		cin >> password;

		if (password == correct_password) {
			password_correct = true;
			cout << "Login successful!\n";
		}
		else {
			cout << "Wrong password! Try again.\n";
		}
	}
}