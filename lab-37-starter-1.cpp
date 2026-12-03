// COMSC 210 | Lab 38 | Yeji Kim
#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
#include <algorithm>
#include <limits>
using namespace std;

int gen_hash_index(string str) {
    int total = 0;

    for (char c : str) {
        total += (int)c;
    }

    return total;
}

void print_first_100(map<int, list<string>>& hash_table) {
    int count = 0;

    for (const auto& entry : hash_table) {
        cout << entry.first << ": ";

        for (string code : entry.second) {
            cout << code << " ";
        }

        cout << endl;

        count++;

        if (count == 100) {
            break;
        }
    }

    cout << "Displayed " << count << " entries." << endl;
}

void search_key(map<int, list<string>>& hash_table) {
    int key;

    cout << "Enter hash index to search: ";
    cin >> key;

    auto it = hash_table.find(key);

    if (it != hash_table.end()) {
        cout << "Key found: " << key << endl;

        for (string code : it->second) {
            cout << code << endl;
        }
    }
    else {
        cout << "Key not found." << endl;
    }
}

void add_key(map<int, list<string>>& hash_table) {
    string code;

    cout << "Enter a 12-character code to add: ";
    cin >> code;

    if (code.length() != 12) {
        cout << "Invalid code. Must be 12 characters." << endl;
        return;
    }

    int index = gen_hash_index(code);

    hash_table[index].push_back(code);

    cout << "Code added successfully!" << endl;
    cout << "Hash index: " << index << endl;
}

void remove_key(map<int, list<string>>& hash_table) {
    int key;

    cout << "Enter hash index to remove: ";
    cin >> key;

    auto it = hash_table.find(key);

    if (it != hash_table.end()) {
        hash_table.erase(it);
        cout << "Key removed successfully!" << endl;
    }
    else {
        cout << "Key not found." << endl;
    }
}

void modify_key(map<int, list<string>>& hash_table) {
    string old_code;
    string new_code;

    cout << "Enter the code you want to modify: ";
    cin >> old_code;

    int old_index = gen_hash_index(old_code);

    auto it = hash_table.find(old_index);

    if (it != hash_table.end()) {
        auto code_it = find(it->second.begin(), it->second.end(), old_code);

        if (code_it != it->second.end()) {
            cout << "Enter the new 12-character code: ";
            cin >> new_code;

            if (new_code.length() != 12) {
                cout << "Invalid code. Must be 12 characters." << endl;
                return;
            }

            it->second.erase(code_it);

            if (it->second.empty()) {
                hash_table.erase(it);
            }

            int new_index = gen_hash_index(new_code);
            hash_table[new_index].push_back(new_code);

            cout << "Code modified successfully!" << endl;
            cout << "New hash index: " << new_index << endl;
        }
        else {
            cout << "Code not found." << endl;
        }
    }
    else {
        cout << "Code not found." << endl;
    }
}

int main() {
    ifstream infile("lab-37-data-3.txt");

    if (!infile) {
        cout << "Error opening file." << endl;
        return 1;
    }

    string code;
    map<int, list<string>> hash_table;
    
    while (infile >> code) {
        int index = gen_hash_index(code);

        hash_table[index].push_back(code);
    }

    infile.close();

    int choice;

    do {
        cout << "\nHash Table Menu" << endl;
        cout << "1. Print first 100 entries" << endl;
        cout << "2. Search for a key" << endl;
        cout << "3. Add a key" << endl;
        cout << "4. Remove a key" << endl;
        cout << "5. Modify a key" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";

    if (!(cin >> choice)) {
        if (cin.eof()) {
            cout << "\nInput ended. Exiting program." << endl;
            break;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter a number from 1 to 6." << endl;
        continue;
    }

        switch (choice) {
            case 1:
                print_first_100(hash_table);
                break;

            case 2:
                search_key(hash_table);
                break;

            case 3:
                add_key(hash_table);
                break;

            case 4:
                remove_key(hash_table);
                break;

            case 5:
                modify_key(hash_table);
                break;

            case 6:
                cout << "Exiting program." << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 6);

    return 0;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
