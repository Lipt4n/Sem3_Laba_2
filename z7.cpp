#include <iostream>
#include "LFU.h"

using namespace std;

int main() {
    LFUCache cache(2);

    cache.set(5,7);   // {5:7 freq1}
    cache.set(4,6);   // {5:7 freq1}, {4:6 freq1}
    cache.set(3,5);   // выкидываем 5, остаётся {4:6 freq1}, {3:5 freq1}
    cache.set(2,4);   // выкидываем 4, остаётся {3:5 freq1}, {2:4 freq1}
    cache.set(1,3);   // выкидываем 3, остаётся {2:4 freq1}, {1:3 freq1}

    cout << cache.get(1) << endl;  // 3
    cout << cache.get(2) << endl;  // 4
    cout << cache.get(3) << endl;  // -1
    cout << cache.get(4) << endl;  // -1
    cout << cache.get(5) << endl;  // -1
}