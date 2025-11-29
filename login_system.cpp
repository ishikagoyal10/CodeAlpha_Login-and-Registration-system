#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Colors
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"

// Check username exists
bool usernameExists(const string& username) {
    ifstream file("users.txt");
    string storedUser, storedPass;

    while (file >> storedUser >> storedPass) {
        if (storedUser == username) {
            return true;
        }
    }
    return false;
}

// Registration function
void registerUser() {
    string username, password;

    cout << CYAN << "\n----- USER REGISTRATION -----\n" << RESET;
    cout << YELLOW << "Enter a username: " << RESET;
    cin >> username;

    if (usernameExists(username)) {
        cout << RED << "❌ Username already taken! Try a different one.\n" << RESET;
        return;
    }

    cout << YELLOW << "Enter a password: " << RESET;
    cin >> password;

    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;

    cout << GREEN << "✅ Registration successful! You can now login.\n" << RESET;
}

// Login function
void loginUser() {
    string username, password, storedUser, storedPass;
    bool loginSuccess = false;

    cout << CYAN << "\n----- USER LOGIN -----\n" << RESET;
    cout << YELLOW << "Enter username: " << RESET;
    cin >> username;
    cout << YELLOW << "Enter password: " << RESET;
    cin >> password;

    ifstream file("users.txt");

    while (file >> storedUser >> storedPass) {
        if (storedUser == username && storedPass == password) {
            loginSuccess = true;
            break;
        }
    }

    if (loginSuccess) {
        cout << GREEN << "✅ Login Successful! Welcome, " << username << "!\n" << RESET;
    } else {
        cout << RED << "❌ Invalid username or password! Try again.\n" << RESET;
    }
}

int main() {
    int choice;

    while (true) {
        cout << MAGENTA << "\n==============================\n" << RESET;
        cout << CYAN    << "   LOGIN & REGISTRATION MENU\n" << RESET;
        cout << MAGENTA << "==============================\n" << RESET;

        cout << YELLOW << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n" << RESET;

        cout << CYAN << "Enter your choice: " << RESET;
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << GREEN << "Exiting... Thank you!\n" << RESET;
                return 0;
            default:
                cout << RED << "❌ Invalid choice. Try again.\n" << RESET;
        }
    }
}