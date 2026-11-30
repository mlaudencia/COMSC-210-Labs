#include <iostream>
#include "IntBinaryTree.h"
#include <fstream>
using namespace std;

void addRecord(IntBinaryTree& BST);
void deleteRecord(IntBinaryTree& BST);
void searchRecord(IntBinaryTree& BST);
void modifyRecord(IntBinaryTree& BST);


int main() {

    IntBinaryTree BST;

    ifstream inFile("codes.txt");
    if(!inFile){
        cout << "Could not open codes.txt, please make sure that the name";
        cout << " of the file is correct, and rerun the program.\n";
        return 1;
    }
    string code;
    while(inFile >> code){
        BST.insertNode(code);
    }

    // Code from my lab 34 below, just changed for the goal of this lab
    int choice;

    BST.displayInOrder();
    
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
                addRecord(BST);
                BST.displayInOrder();
                break;
            case 2:
                deleteRecord(BST);
                BST.displayInOrder();
                break;
            case 3:
                searchRecord(BST);
                BST.displayInOrder();
                break;
            case 4:
                modifyRecord(BST);
                BST.displayInOrder();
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

void addRecord(IntBinaryTree& BST){
    string add;
    cout << "Enter the record to add: ";
    cin >> add;
    BST.insertNode(add);
    cout << "The new record has been added.\n";
}

void deleteRecord(IntBinaryTree& BST){
    string del;
    cout << "Enter the record to delete: ";
    cin >> del;
    bool exists = BST.searchNode(del);
    if(exists){
        BST.remove(del);
        cout << "The record has been deleted.\n";
    }
    else{
        cout << "The record does not exist.\n";
    }
}
void searchRecord(IntBinaryTree& BST){
    string search;
    cout << "Enter the record to search for: ";
    cin >> search;
    bool wasFound = BST.searchNode(search);
    if(wasFound){
        cout << "Record cod " << search << " exists in the BST.\n";
    }
    else{
        cout << "Record code " << search << " does not exist in the BST.\n";
    }
}
void modifyRecord(IntBinaryTree& BST){
    string add, del;
    cout << "Enter the record you want to modify: ";
    cin >> del;
    bool exists = BST.searchNode(del);
    if(exists){
        cout << "Enter what the record's new code will be: ";
        cin >> add;
        BST.remove(del);
        BST.insertNode(add);
    }
    else{
        cout << "Record with code " << del << " does not exist in the BST.\n";
    }
}