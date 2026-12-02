// COMSC 210 | Lab 37 | Yeji Kim
#include <iostream>
#include <string>
using namespace std;

int sum_ascii(string str) {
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
    cout << sum_ascii(test) << endl;

    return 0;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
