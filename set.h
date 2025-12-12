#pragma once
#include <iostream>
#include "BST.h"

using namespace std;

template<typename T>
class Set {
    BST<T> tree;
public:
    void add(T x) {
        tree.insert(x);
    }
    void remove(T x) {
        tree.remove(x);
    }
    bool contains(T x) {
        return tree.find(x);
    }
    void print() {
        tree.print();
    }
};