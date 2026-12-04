// Contact Management System - C++ (file-based storage)
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Contact {
    int id;
    string name, phone, email, address;
};

const string FILE_NAME = "contacts.txt";
vector<Contact> contacts;

// ---------- File handling ----------
void saveToFile() {
    ofstream f(FILE_NAME);
    for (auto &c : contacts)
        f << c.id << '|' << c.name << '|' << c.phone << '|'
          << c.email << '|' << c.address << '\n';
}

void loadFromFile() {
    ifstream f(FILE_NAME);
    string line;
    while (getline(f, line)) {
        vector<string> p;
        string t;
        for (char ch : line) {
            if (ch == '|') { p.push_back(t); t.clear(); }
            else t += ch;
        }
        p.push_back(t);
        if (p.size() == 5)
            contacts.push_back({stoi(p[0]), p[1], p[2], p[3], p[4]});
    }
    if (!contacts.empty()) cout << "Contacts loaded successfully!\n";
}

// ---------- Helpers ----------
int readInt(const string &msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return x; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number.\n";
    }
}

string readLine(const string &msg) {
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

int nextId() {
    int mx = 0;
    for (auto &c : contacts) mx = max(mx, c.id);
    return mx + 1;
}

void printContact(const Contact &c) {
    cout << "ID      : " << c.id << '\n'
         << "Name    : " << c.name << '\n'
         << "Phone   : " << c.phone << '\n'
         << "Email   : " << c.email << '\n'
         << "Address : " << c.address << "\n------------------------\n";
}

// ---------- Features ----------
void addContact() {
    Contact c;
    c.id = nextId();
    c.name = readLine("Name: ");
    c.phone = readLine("Phone: ");
    c.email = readLine("Email: ");
    c.address = readLine("Address: ");

    if (c.name.empty() || c.phone.empty()) {
        cout << "Name and phone cannot be empty. Contact not added.\n";
        return;
    }
    contacts.push_back(c);
    saveToFile();
    cout << "Contact added and saved (ID " << c.id << ").\n";
}

void viewContacts() {
    if (contacts.empty()) { cout << "\nNo contacts found.\n"; return; }
    cout << "\n--- Contact List ---\n";
    cout << left << setw(6) << "ID" << setw(22) << "Name" << "Phone Number\n";
    for (auto &c : contacts)
        cout << left << setw(6) << c.id << setw(22) << c.name << c.phone << '\n';
    cout << "\nTotal Contacts: " << contacts.size() << '\n';
}

void searchContact() {
    string key = toLower(readLine("Enter name or phone number: "));
    if (key.empty()) { cout << "Search term cannot be empty.\n"; return; }
    bool found = false;
    cout << "\n--- Search Results ---\n";
    for (auto &c : contacts) {
        if (toLower(c.name).find(key) != string::npos || c.phone.find(key) != string::npos) {
            printContact(c);
            found = true;
        }
    }
    if (!found) cout << "No matching contact found.\n";
}

void deleteContact() {
    if (contacts.empty()) { cout << "No contacts to delete.\n"; return; }
    int id = readInt("Enter contact ID to delete: ");
    for (size_t i = 0; i < contacts.size(); i++) {
        if (contacts[i].id == id) {
            string ans = readLine("Delete '" + contacts[i].name + "'? (y/n): ");
            if (ans == "y" || ans == "Y") {
                contacts.erase(contacts.begin() + i);
                saveToFile();
                cout << "Contact deleted and file updated.\n";
            } else {
                cout << "Deletion cancelled.\n";
            }
            return;
        }
    }
    cout << "Contact ID not found.\n";
}

int main() {
    loadFromFile();

    while (true) {
        cout << "\n====== CONTACT MANAGEMENT SYSTEM ======\n"
             << "1. Add Contact\n"
             << "2. View All Contacts\n"
             << "3. Search Contact\n"
             << "4. Delete Contact\n"
             << "5. Save to File\n"
             << "6. Exit\n";
        int ch = readInt("Enter your choice: ");
        switch (ch) {
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5: saveToFile(); cout << "Contacts saved to " << FILE_NAME << ".\n"; break;
            case 6: saveToFile(); cout << "Data saved. Goodbye!\n"; return 0;
            default: cout << "Invalid choice. Try again.\n";
        }
    }
}
