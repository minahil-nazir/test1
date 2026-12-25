#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> dnaLengths = {200, 120, 250, 150};

    sort(dnaLengths.begin(), dnaLengths.end());

    for (int length : dnaLengths) {
        cout << length << " ";
    }

    return 0;
}







