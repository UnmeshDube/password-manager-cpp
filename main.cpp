#include <bits/stdc++.h>
using namespace std;

// Encrypts or decrypts text using a simple XOR key.
// Running the same function again reverses the operation.
string encryptDecrypt(string data) {
    char key = 'K';
    for (char &c : data) c ^= key;
    return data;
}

// Clears failed input and removes leftover characters from the input buffer.
void clearInputLine() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Takes credential details from the user and stores them in data.txt.
void addCredential() {
    string site, username, password;

    // Clear the newline left behind after reading the menu choice.
    clearInputLine();
    cout << "Enter site: ";
    getline(cin, site);

    cout << "Enter username: ";
    getline(cin, username);

    cout << "Enter password: ";
    getline(cin, password);

    ofstream file("data.txt", ios::app);
    file << site << "|" << username << "|" << encryptDecrypt(password) << "\n";

    cout << "Credential saved.\n";
}

// Reads every saved credential and displays the decrypted passwords.
void viewAll() {
    ifstream file("data.txt");
    string line;

    cout << "\n--- Stored Credentials ---\n";

    while (getline(file, line)) {
        stringstream ss(line);
        string site, user, pass;

        getline(ss, site, '|');
        getline(ss, user, '|');
        getline(ss, pass, '|');

        cout << "Site: " << site
             << " | Username: " << user
             << " | Password: " << encryptDecrypt(pass) << "\n";
    }
}

// Searches data.txt for credentials that match the entered site name.
void searchSite() {
    string target;
    clearInputLine();
    cout << "Enter site to search: ";
    getline(cin, target);

    ifstream file("data.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        string site, user, pass;

        // Each record is stored as site|username|encryptedPassword.
        getline(ss, site, '|');
        getline(ss, user, '|');
        getline(ss, pass, '|');

        if (site == target) {
            cout << "\n✔ Found:\n";
            cout << "Username: " << user
                 << " | Password: " << encryptDecrypt(pass) << "\n";
            found = true;
        }
    }

    if (!found) cout << "✘ No record found.\n";
}

// Generates a random password using letters, digits, and symbols.
void generatePassword() {
    int length;
    const string charset =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%^&*()-_=+";

    cout << "\nEnter desired password length (e.g., 12): ";
    if (!(cin >> length) || length <= 0) {
        cout << "Invalid length.\n";
        clearInputLine();
        return;
    }

    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<size_t> distribution(0, charset.size() - 1);

    // Pick one random character from the charset for each password position.
    cout << "Generated Password: ";
    for (int i = 0; i < length; i++) {
        cout << charset[distribution(generator)];
    }
    cout << "\n";
}

int main() {
    int choice;

    // Show the menu until the user chooses Exit.
    while (true) {
        cout << "\n==== Password Manager ====\n";
        cout << "1. Add Credential\n";
        cout << "2. View All\n";
        cout << "3. Search by Site\n";
        cout << "4. Generate Strong Password\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid choice.\n";
            clearInputLine();
            continue;
        }

        switch (choice) {
            case 1: addCredential(); break;
            case 2: viewAll(); break;
            case 3: searchSite(); break;
            case 4: generatePassword(); break;
            case 5: return 0;
            default: cout << "Invalid choice.\n";
        }
    }
}
