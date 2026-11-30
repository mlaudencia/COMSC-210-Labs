#include <iostream>
#include "IntBinaryTree.h"
using namespace std;

void addRecord(IntBinaryTree& BST);
void deleteRecord(IntBinaryTree& BST);
void searchRecord(IntBinaryTree& BST);
void modifyRecord(IntBinaryTree& BST);


int main() {

    
    
    IntBinaryTree BST;

    // Code from my lab 34 below, just changed for the goal of this lab
    int choice;

    do {
        cout << "Binary Search Tree Menu:" << endl;
        cout << "[1] Add a record" << endl;
        cout << "[2] Delete a record" << endl;
        cout << "[3] Search for a record" << endl;
        cout << "[4] Modify a record" << endl;
        cout << "[0] Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:

                break;
            case 2:
                
                break;
            case 3:
                
                break;
            case 4:
                
                break;
            case 0:
                cout << "Exiting program. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again.\n" << endl;
        }
    } while (choice != 0);

    return 0;
}