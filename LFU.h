#pragma once
#include <iostream>
#include <unordered_map>

using namespace std;

struct Node {
    int key, value, freq;
    Node* prev;
    Node* next;
    Node(int k = 0, int v = 0, int f = 1) : key(k), value(v), freq(f), prev(nullptr), next(nullptr) {}
};

struct FreqList {
    Node* head;  // фиктивный
    Node* tail;  // фиктивный
    FreqList() {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }
    void addToFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }
    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    bool empty() const { return head->next == tail; }
    Node* getOldest() const { return tail->prev; }
};

class LFUCache {
    unordered_map<int, Node*> keyToNode;  
    unordered_map<int, FreqList*> freqToList;
    int capacity;
    int size;
    int minFreq;

public:
    LFUCache(int cap) : capacity(cap), size(0), minFreq(1) {}

    int get(int key) {
        if (keyToNode.find(key) == keyToNode.end()) return -1;

        Node* node = keyToNode[key];
        increaseFreq(node);
        return node->value;
    }

    void set(int key, int value) {
        if (capacity == 0) return;

        if (keyToNode.count(key)) {
            Node* node = keyToNode[key];
            node->value = value;
            increaseFreq(node);
            return;
        }

        if (size == capacity) {
            FreqList* minList = freqToList[minFreq];
            Node* victim = minList->getOldest();
            minList->remove(victim);
            keyToNode.erase(victim->key);
            if (minList->empty()) {
                delete minList;
                freqToList.erase(minFreq);
                minFreq++;
            }
            delete victim;
            size--;
        }

        Node* newNode = new Node(key, value, 1);
        keyToNode[key] = newNode;

        if (freqToList.find(1) == freqToList.end()) {
            freqToList[1] = new FreqList();
        }
        freqToList[1]->addToFront(newNode);
        minFreq = 1;
        size++;
    }

private:
    void increaseFreq(Node* node) {
        int oldFreq = node->freq;
        FreqList* oldList = freqToList[oldFreq];
        oldList->remove(node);

        if (oldList->empty() && oldFreq == minFreq) {
            delete oldList;
            freqToList.erase(oldFreq);
            minFreq++;
        }

        node->freq++;
        int newFreq = node->freq;
        if (freqToList.find(newFreq) == freqToList.end()) {
            freqToList[newFreq] = new FreqList();
        }
        freqToList[newFreq]->addToFront(node);
    }
};