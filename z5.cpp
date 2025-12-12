#include <iostream>
#include <sstream>

using namespace std;

template<typename T>
struct TreeNode {
    T data;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    TreeNode(T v) : data(v) {}
};

template<typename T>
class BST {
    TreeNode<T>* root = nullptr;

    TreeNode<T>* insert(TreeNode<T>* node, T val) {
        if (!node) return new TreeNode<T>(val);
        if (val < node->data) node->left = insert(node->left, val);
        else if (val > node->data) node->right = insert(node->right, val);
        return node;
    }
    int height(TreeNode<T>* node) {
        if (!node) return 0;
        return 1 + max(height(node->left), height(node->right));
    }
public:
    void insert(T x) { root = insert(root, x); }
    int depth() {return height(root);}
};

int main() {
    string line;
    cout << "Введите элементы в одну строку через пробел" << endl;
    cout << " > ";
    getline(cin, line);

    BST<string> tree;
    string token;
    istringstream tokenStream(line);
    while (getline(tokenStream, token, ' ')) {tree.insert(token);}
    cout << tree.depth() << endl;
}