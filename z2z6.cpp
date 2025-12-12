#include <iostream>
#include <map>
#include <sstream>
#include "set.h"
#include "HashTable_Chain.h"
#include "HashTable_OpenAddr.h"

using namespace std;

map<string, Set<int>> sets;
map<string, HashTable<int>> htcs;
map<string, HashTableOpen<int>> htos;

vector<string> split(const string& s) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, ' ')) {
        tokens.push_back(token);
    }
    return tokens;
}

string to_upper(const string& s) {
    string result = s;
    transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

void process_command(const string& command) {
    vector<string> tokens = split(command);
    if (tokens.empty()) return;

    string cmd = to_upper(tokens[0]);
    
    // === SET ===
    if (cmd == "SETADD" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        sets[name].add(value);
        cout << "OK" << endl;
    }
    else if (cmd == "SETDEL" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        sets[name].remove(value);
        cout << "OK" << endl;
    }
    else if (cmd == "SETAT" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        cout << (sets[name].contains(value) ? "YES" : "NO") << endl;
    }
    else if (cmd == "SETPRINT" && tokens.size() >= 2) {
        string name = tokens[1];
        sets[name].print();
    }

    // === HTC ===
    else if (cmd == "HTCADD" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        htcs[name].insert(value);
        cout << "OK" << endl;
    }
    else if (cmd == "HTCDEL" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        htcs[name].remove(value);
        cout << "OK" << endl;
    }
    else if (cmd == "HTCAT" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        cout << (htcs[name].contains(value) ? "YES" : "NO") << endl;
    }
    else if (cmd == "HTCPRINT" && tokens.size() >= 2) {
        string name = tokens[1];
        htcs[name].print();
    }

    // === HTO ===
    else if (cmd == "HTOADD" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        htos[name].insert(value);
        cout << "OK" << endl;
    }
    else if (cmd == "HTODEL" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        htos[name].remove(value);
        cout << "OK" << endl;
    }
    else if (cmd == "HTOAT" && tokens.size() >= 3) {
        string name = tokens[1];
        int value = stoi(tokens[2]);
        cout << (htos[name].contains(value) ? "YES" : "NO") << endl;
    }
    else if (cmd == "HTOPRINT" && tokens.size() >= 2) {
        string name = tokens[1];
        htos[name].print();
    }

    // === СИСТЕМНЫЕ ===
    else if (cmd == "EXIT" || cmd == "QUIT") {
        exit(0);
    }
    else if (cmd == "HELP") {
        cout << "Доступные команды:" << endl;
        cout << "=== Множество (SET) ===" << endl;
        cout << "SETADD <name> <value> - Добавить элемент" << endl;
        cout << "SETDEL <name> <value> - Удалить элемент" << endl;
        cout << "SETAT <name> <value> - Проверка наличия элемента" << endl;
        cout << "SETPRINT <name> - Вывод на экран" << endl;
        cout << "=== Хэш-Таблица Метод цепочек (HTC) ===" << endl;
        cout << "HTCADD <name> <value> - Добавить элемент" << endl;
        cout << "HTCDEL <name> <value> - Удалить элемент" << endl;
        cout << "HTCAT <name> <value> - Проверка наличия элемента" << endl;
        cout << "HTCPRINT <name> - Вывод на экран" << endl;
        cout << "=== Хэш-Таблица Открытая адресация (HTO) ===" << endl;
        cout << "HTOADD <name> <value> - Добавить элемент" << endl;
        cout << "HTODEL <name> <value> - Удалить элемент" << endl;
        cout << "HTOAT <name> <value> - Проверка наличия элемента" << endl;
        cout << "HTOPRINT <name> - Вывод на экран" << endl;
    }
    else {
        cout << "Неизвестная команда. Введите HELP для справки." << endl;
    }
}

int main() {
    cout << "Система управления структурами данных" << endl;
    cout << "Введите HELP для списка команд" << endl;
    
    string line;
    while (true) {
        cout << "   > ";
        getline(cin, line);
        if (line.empty()) continue;
        process_command(line);
    }
    return 0;
}