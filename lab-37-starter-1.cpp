// COMSC 210 | Lab 37 | Yeji Kim
#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
using namespace std;

int gen_hash_index(string str) {
    int total = 0;

    for (char c : str) {
        total += (int)c;
    }

    return total;
}

int main() {
    char a = 'A';
    cout << a << endl;
    cout << (int) a << endl;
    int b = 66;
    cout << b << endl;
    cout << (char) b << endl;
    
    string test = "ABC";
    cout << gen_hash_index(test) << endl;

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

    int count = 0;

    for (auto entry : hash_table) {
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

    infile.close();

    return 0;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
