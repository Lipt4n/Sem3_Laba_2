#include <iostream>

using namespace std;

bool isValidXML(const string& s) {
    stack<string> st;
    int i = 0, n = s.size();

    while (i < n) {
        if (s[i] == '<') {
            int j = s.find('>', i + 1);
            if (j == string::npos) return false;

            string full_tag = s.substr(i + 1, j - i - 1);
            if (full_tag.empty()) return false;

            if (full_tag[0] == '/') {
                // закрывающий тег
                string tag = full_tag.substr(1);
                if (tag.empty() || tag.find_first_not_of("abcdefghijklmnopqrstuvwxyz") != string::npos)
                    return false;
                if (st.empty() || st.top() != tag) return false;
                st.pop();
            } else {
                // открывающий тег
                if (full_tag.find_first_not_of("abcdefghijklmnopqrstuvwxyz") != string::npos)
                    return false;
                st.push(full_tag);
            }
            i = j + 1;
        } else if (s[i] == ' ') {
            i++;
        } else {
            return false; // любой другой символ вне тега — НЕТ
        }
    }
    return st.empty();
}

string restoreXML(string s) {
    int n = s.size();
    string chars = "<>/abcdefghijklmnopqrstuvwxyz";

    for (int pos = 0; pos < n; pos++) {
        char backup = s[pos];
        for (char c : chars) {
            if (c == backup) continue;
            s[pos] = c;
            if (isValidXML(s)) {
                return s;
            }
        }
        s[pos] = backup;
    }
    return "Не удалось восстановить!";
}

int main() {
    while (true) {
        string s;
        cout << "Введите повреждённую строку:" << endl;
        getline(cin, s);
        if (s == "exit") {return 0;}
        cout << "Восстановленная строка:" << endl;
        cout << restoreXML(s) << endl;
    }
}

// <a> <2a> <a> <ab> </ab> <c> </c> </a> <a> </a> <a> </a> <a> </a>

// <a> </a> <a> <ab> </ab> <1> </c> </a> <a> </a> <a> </a> <a> </a>

// <a> </a> <a> <ab> </ab> <c> </c> </a> <a> </3> <a> </a> <a> </a>