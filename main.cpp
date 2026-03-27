#include <bits/stdc++.h>
using namespace std;

string encryptDecrypt(string data) {
    char key = 'K';
    for (char &c : data) c ^= key;
    return data;
}

void addCredential() {
    string site, username, password;

    cin.ignore();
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

void searchSite() {
    string target;
    cin.ignore();
    cout << "Enter site to search: ";
    getline(cin, target);

    ifstream file("data.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        string site, user, pass;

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

int main() {
    int choice;

    while (true) {
        cout << "\n==== Password Manager ====\n";
        cout << "1. Add Credential\n";
        cout << "2. View All\n";
        cout << "3. Search by Site\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addCredential(); break;
            case 2: viewAll(); break;
            case 3: searchSite(); break;
            case 4: return 0;
            default: cout << "Invalid choice.\n";
        }
    }
}