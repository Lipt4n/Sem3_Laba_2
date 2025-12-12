#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

bool areIsomorphic(const string& a, const string& b) {
    if (a.length() != b.length()) return false;
    
    unordered_map<char, char> mapAToB;
    unordered_map<char, char> mapBToA;
    
    for (size_t i = 0; i < a.length(); i++) {
        char charA = a[i];
        char charB = b[i];
        
        auto it = mapAToB.find(charA);
        if (it != mapAToB.end()) {
            if (it->second != charB) return false;
        } else {
            if (mapBToA.count(charB)) return false;
            mapAToB[charA] = charB;
            mapBToA[charB] = charA;
        }
    }
    return true;
}


int main() {
    cout << boolalpha;  
    cout << areIsomorphic("fall", "redd") << endl;  // true
    cout << areIsomorphic("mad", "odd") << endl;    // false
    cout << areIsomorphic("egg", "add") << endl;    // true
    cout << areIsomorphic("foo", "bar") << endl;    // false
    cout << areIsomorphic("paper", "title") << endl; // true
    cout << areIsomorphic("badc", "baba") << endl;  // false
}