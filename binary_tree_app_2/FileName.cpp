#include <iostream>
using namespace std;

template<class T>
class Tree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& value) : data{ value }, left{ nullptr }, right{ nullptr } {}
    };
    Node* root;
    //Assistan methods for recursion
    Node* insert_assistant(Node* node, const T& value) {
        if (!node) return new Node(value);
        if (value < node->data) {
            node->left = insert_assistant(node->left, value);
        }
        else if (value > node->data) {
            node->right = insert_assistant(node->right, value);
        }
        return node;
    }
    void inorder_assistant(Node* node) const {
        if (!node) return;
        inorder_assistant(node->left);
        cout << node->data << "\t";
        inorder_assistant(node->right);
    }
    void preorder_assistant(Node* node) const {
        if (!node) return;
        preorder_assistant(node->right);
        cout << node->data << "\t";
        preorder_assistant(node->left);
    }
    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
    //Додати метод пошуку в дереві
    bool search_assistant(Node* node, const T& value) const {
        if (!node) return false;
        if (node->data == value) return true;
        if (value < node->data) {
            return search_assistant(node->left, value);
        }
        else {
            return search_assistant(node->right, value);
        }
    }
    //Додати метод, який повертає висоту дерева
    int height_assistant(Node* root) const {
        if (!root) return 0;
        int l = height_assistant(root->left);
        int r = height_assistant(root->right);
        return 1 + (l > r ? l : r);
    }
    Node* find_min(Node* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }
    //Створити метод який видаляє елемент по Value
    Node* remove_assistant(Node* node, const T& value) {
        if (!node) return nullptr;
        if (value < node->data) {
            node->left = remove_assistant(node->left, value);
        }
        else if (value > node->data) {
            node->right = remove_assistant(node->right, value);
        }
        else {
            //1 or 0
            if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            //2 childs
            Node* temp = find_min(node->right);
            node->data = temp->data;
            node->right = remove_assistant(node->right, temp->data);
        }
    }
    Node<T>* GetRandNode() {//homework
        vector<Node<T>*> nodes;
        collectNodes(root, nodes);
        if (nodes.empty()) return nullptr;
        return nodes[rand() % nodes.size()];
    }

public:
    Tree() : root{ nullptr } {}
    ~Tree() {
        clear(root);
    }
    void insert(const T& value) {
        root = insert_assistant(root, value);
    }
    void inorder() {
        inorder_assistant(root);
    }
    bool search(const T& value) const {
        return search_assistant(root, value);
    }
    int height() const {
        return height_assistant(root);
    }
    void remove(const T& value) {
        root = remove_assistant(root, value);
    }
    void LCA(node<T>* n1, node<T>* n2) {
        while (depth(n1) > depth(n2)) n1 = n1->parent;
        while (depth(n2) > depth(n1)) n2 = n2->parent;
        while (n1 != n2) { n1 = n1->parent; n2 = n2->parent; }
        std::cout << "LCA = " << n1->data << "\n";
    }
};

int main()
{
    Tree<int> tree;
    tree.insert(8);
    tree.insert(10);
    tree.insert(3);
    tree.insert(5);
    tree.insert(15);
    tree.insert(12);

    bool found = tree.search(5);
    if (found) {
        cout << "Element 5: " << found << endl;
    }

    int height = tree.height();
    cout << "Height: " << height << endl;

    tree.remove(5);

    tree.inorder();
    return 0;
}