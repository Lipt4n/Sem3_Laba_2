#pragma once
#include <iostream>
#include "array.h"

using namespace std;

template<typename T>
struct Slot {
    T key;
    bool occupied = false;
    bool deleted = false;
};

template<typename T>
class HashTableOpen {
    Array<Slot<T>> table;
    int cap;
    int sz;
    float load_factor_threshold = 0.75f;

    size_t hash(const T& key) const {
        return std::hash<T>{}(key) % cap;
    }

    void resize() {
        int old_cap = cap;
        cap *= 2;
        Array<Slot<T>> new_table;
        for (int i = 0; i < cap; ++i) {
            new_table.push_back(Slot<T>());
        }
        for (int i = 0; i < old_cap; ++i) {
            if (table[i].occupied && !table[i].deleted) {
                size_t idx = hash(table[i].key);
                size_t probe = 0;
                while (new_table[idx].occupied) {
                    idx = (idx + 1) % cap;
                    probe++;
                    if (probe >= cap) throw "Resize failed: table full!";
                }
                new_table[idx].key = table[i].key;
                new_table[idx].occupied = true;
                new_table[idx].deleted = false;
            }
        }
        table = std::move(new_table);
    }

public:
    HashTableOpen(int initial_cap = 16) : cap(initial_cap), sz(0) {
        for (int i = 0; i < cap; ++i) {
            table.push_back(Slot<T>());
        }
    }

    void insert(T key) {
        if (contains(key)) return;
        size_t idx = hash(key);
        size_t probe = 0;
        while (table[idx].occupied && !table[idx].deleted) {
            idx = (idx + 1) % cap;
            probe++;
            if (probe >= cap) {
                resize();
                insert(key);
                return;
            }
        }
        
        table[idx].key = key;
        table[idx].occupied = true;
        table[idx].deleted = false;
        ++sz;
        if ((float)sz / cap > load_factor_threshold) {
            resize();
        }
    }

    void remove(T key) {
        size_t idx = hash(key);
        size_t probe = 0;
        while (table[idx].occupied) {
            if (!table[idx].deleted && table[idx].key == key) {
                table[idx].deleted = true;
                --sz;
                return;
            }
            idx = (idx + 1) % cap;
            probe++;
            if (probe >= cap) return;
        }
    }

    bool contains(T key) {
        size_t idx = hash(key);
        size_t probe = 0;
        while (table[idx].occupied) {
            if (!table[idx].deleted && table[idx].key == key) {
                return true;
            }
            idx = (idx + 1) % cap;
            probe++;
            if (probe >= cap) break;
        }
        return false;
    }

    void print() {
        for (int i = 0; i < cap; ++i) {
            if (table[i].occupied && !table[i].deleted) {
                cout << "Slot " << i << ": " << table[i].key << endl;
            } else if (table[i].deleted) {
                cout << "Slot " << i << ": [deleted]" << endl;
            } else {
                cout << "Slot " << i << ": [empty]" << endl;
            }
        }
    }
};