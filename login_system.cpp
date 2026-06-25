#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Function to handle User Registration
void registerUser() {
    string username, password, storedUser, storedPass;
    bool userExists = false;

    cout << "\n--- REGISTER ---" << endl;
    cout << "Enter a new username (no spaces): ";
    cin >> username;
    cout << "Enter a password: ";
    cin >> password;

    // Open file in read mode to check for duplicate usernames
    ifstream infile("database.txt");
    if (infile.is_open()) {
        while (infile >> storedUser >> storedPass) {
            if (storedUser == username) {
                userExists = true;
                break;
            }
        }
        infile.close();
    }

    if (userExists) {
        cout << "Error: Username already exists! Try a different one.\n";
        return;
    }

    // Open file in append mode to save credentials securely
    ofstream outfile("database.txt", ios::app);
    if (outfile.is_open()) {
        outfile << username << " " << password << endl;
        outfile.close();
        cout << "Registration successful!\n";
    } else {
        cout << "Error updating database.\n";
    }
}

// Function to handle User Login
void loginUser() {
    string username, password, storedUser, storedPass;
    bool loggedIn = false;

    cout << "\n--- LOGIN ---" << endl;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    // Open file in read mode to verify credentials
    ifstream infile("database.txt");
    if (infile.is_open()) {
        while (infile >> storedUser >> storedPass) {
            if (storedUser == username && storedPass == password) {
                loggedIn = true;
                break;
            }
        }
        infile.close();
    } else {
        cout << "No database found. Please register first.\n";
        return;
    }

    if (loggedIn) {
        cout << "Welcome back, " << username << "! Login successful.\n";
    } else {
        cout << "Invalid username or password.\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n=========================\n";
        cout << "  REGISTRATION & LOGIN   \n";
        cout << "=========================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid selection. Please choose 1, 2, or 3.\n";
        }
    } while (choice != 3);

    return 0;
}