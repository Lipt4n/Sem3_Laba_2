#include <iostream>
#include <sstream>

using namespace std;

void generate_combinations(const vector<string>& elems, vector<vector<string>>& res, vector<string>& current, int start, int k) {
    if (k == 0) {
        res.push_back(current);
        return;
    }
    
    for (int i = start; i <= elems.size() - k; i++) {
        current.push_back(elems[i]);
        generate_combinations(elems, res, current, i + 1, k - 1);
        current.pop_back();
    }
}

int main() {
    string line;
    cout << "Введите элементы множества в одну строку через пробел" << endl;
    cout << " > ";
    getline(cin, line);

    vector<string> elems;
    string token;
    istringstream tokenStream(line);
    while (getline(tokenStream, token, ' ')) {elems.push_back(token);}
    vector<vector<string>> res;
    
    for (int k = 0; k <= elems.size(); k++) {
        vector<string> current;
        generate_combinations(elems, res, current, 0, k);
    }

    for (auto i : res) {
        cout << "{ ";
        for (auto j : i) {
            cout << j << " ";
        }
        cout << "} ";
    }
    cout << endl;
}