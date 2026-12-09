// main.cpp - Application file: menu-driven program using the templated BST
#include <iostream>
#include <string>
#include "BST.h"
using namespace std;

template <typename T>
void runMenu(const string &typeName) {
    BST<T> tree;
    int choice;
    T val;

    do {
        cout << "\n===== BST Operations (" << typeName << ") =====\n"
             << "1. Insert\n"
             << "2. Delete\n"
             << "3. Search\n"
             << "4. Inorder Traversal\n"
             << "5. Preorder Traversal\n"
             << "6. Postorder Traversal\n"
             << "7. Minimum & Maximum\n"
             << "8. Height & Number of Nodes\n"
             << "9. Back\n"
             << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> val;
            if (tree.insert(val)) cout << val << " inserted.\n";
            else cout << val << " already exists. Not inserted.\n";
            break;
        case 2:
            if (tree.isEmpty()) { cout << "Tree is empty.\n"; break; }
            cout << "Enter value to delete: ";
            cin >> val;
            if (tree.remove(val)) cout << val << " deleted.\n";
            else cout << val << " not found.\n";
            break;
        case 3:
            cout << "Enter value to search: ";
            cin >> val;
            cout << val << (tree.search(val) ? " is found.\n" : " is not found.\n");
            break;
        case 4:
            cout << "Inorder   : "; tree.inorder();
            break;
        case 5:
            cout << "Preorder  : "; tree.preorder();
            break;
        case 6:
            cout << "Postorder : "; tree.postorder();
            break;
        case 7: {
            T mn, mx;
            if (tree.getMin(mn) && tree.getMax(mx))
                cout << "Minimum: " << mn << "\nMaximum: " << mx << endl;
            else
                cout << "Tree is empty.\n";
            break;
        }
        case 8:
            cout << "Height: " << tree.height()
                 << "\nNodes : " << tree.size() << endl;
            break;
        case 9:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 9);
}

int main() {
    int type;
    do {
        cout << "\n##### Binary Search Tree using Templates #####\n"
             << "1. Integer BST\n"
             << "2. Float (double) BST\n"
             << "3. Character BST\n"
             << "4. String BST\n"
             << "5. Exit\n"
             << "Select data type: ";
        cin >> type;

        switch (type) {
        case 1: runMenu<int>("int"); break;
        case 2: runMenu<double>("double"); break;
        case 3: runMenu<char>("char"); break;
        case 4: runMenu<string>("string"); break;
        case 5: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (type != 5);

    return 0;
}