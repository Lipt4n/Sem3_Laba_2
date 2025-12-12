#include <iostream>
#include <sstream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

bool findSubset(vector<int>& nums, vector<bool>& used, int target, vector<int>& subset, int start = 0, int sum = 0) {
    if (sum == target) return true;
    if (sum > target) return false;
    
    for (int i = start; i < nums.size(); i++) {
        if (!used[i]) {
            used[i] = true;
            subset.push_back(nums[i]);
            
            if (findSubset(nums, used, target, subset, i + 1, sum + nums[i])) {
                return true;
            }
            
            subset.pop_back();
            used[i] = false;
        }
    }
    return false;
}

int main() {
    string line;
    cout << "Введите элементы множества в одну строку через пробел" << endl;
    cout << " > ";
    getline(cin, line);

    vector<int> S;
    string token;
    istringstream tokenStream(line);
    while (getline(tokenStream, token, ' ')) {S.push_back(stoi(token));}

    int total = accumulate(S.begin(), S.end(), 0);
    cout << "Множество S = { ";
    for (size_t i = 0; i < S.size(); i++) {
        cout << S[i] << " ";
    }
    cout << "}\nСумма: " << total << endl;
    
    int subsetSum;
    cout << "Введите сумму для подмножеств: ";
    cin >> subsetSum;
    
    if (total % subsetSum != 0) {
        cout << "Невозможно разбить!" << endl;
        return 0;
    }
    
    sort(S.rbegin(), S.rend());
    vector<bool> used(S.size(), false);
    vector<vector<int>> subsets;
    
    for (int i = 0; i < total / subsetSum; i++) {
        vector<int> subset;
        if (!findSubset(S, used, subsetSum, subset)) {
            cout << "Невозможно разбить на подмножества с суммой " << subsetSum << endl;
            return 0;
        }
        subsets.push_back(subset);
    }
    
    cout << "\nРезультат разбиения:" << endl;
    for (size_t i = 0; i < subsets.size(); i++) {
        cout << "Подмножество " << i+1 << ": { ";
        for (size_t j = 0; j < subsets[i].size(); j++) {
            cout << subsets[i][j] << " ";
        }
        cout << "}" << endl;
    }
}