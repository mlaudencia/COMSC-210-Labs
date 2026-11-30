    // COMSC-210 | Lab 36 | Jeremy Laudencia

    // Here, I included <iostream> to handle outputs to the console,
    // <fstream> to read in the codes.txt file, and lastly
    // "IntBinaryTree.h" because it was already here in the starter code.
    #include <iostream>
    #include "IntBinaryTree.h"
    #include <fstream>
    using namespace std;

    void addRecord(IntBinaryTree& BST);
    void deleteRecord(IntBinaryTree& BST);
    void searchRecord(IntBinaryTree& BST);
    void modifyRecord(IntBinaryTree& BST);

    int main() {

        // I create a new BST
        IntBinaryTree BST;

        ifstream inFile("codes.txt");
        if(!inFile){
            cout << "Could not open codes.txt, please make sure that the name";
            cout << " of the file is correct, and rerun the program.\n";
            return 1;
        }
        string code;
        // I fill the BST with the codes
        while(inFile >> code){
            BST.insertNode(code);
        }

        // Code from my lab 34 below, just changed for the goal of this lab
        int choice;
        
        do {
            cout << "Binary Search Tree Menu:" << endl;
            cout << "[1] Add a record" << endl;
            cout << "[2] Delete a record" << endl;
            cout << "[3] Search for a record" << endl;
            cout << "[4] Modify a record" << endl;
            cout << "[5] Display records" << endl;
            cout << "[0] Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addRecord(BST);
                    break;
                case 2:
                    deleteRecord(BST);
                    break;
                case 3:
                    searchRecord(BST);
                    break;
                case 4:
                    modifyRecord(BST);
                    break;
                case 5:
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

    // I found the below pretty easy to code just because the h file already has
    // the stuff I need coded, it was just realizing what functions did what and 
    // calling them correctly.

    // addRecord() adds a record to the BST.
    // returns: nothing
    // arguments: IntBinaryTree& BST
    void addRecord(IntBinaryTree& BST){
        string add;
        cout << "\nEnter the record to add: ";
        cin >> add;
        BST.insertNode(add);
        cout << "The new record has been added.\n\n";
    }

    // deleteRecord() deletes a record from the BST.
    // returns: nothing
    // arguments: IntBinaryTree& BST
    void deleteRecord(IntBinaryTree& BST){
        string del;
        cout << "\nEnter the record to delete: ";
        cin >> del;
        bool exists = BST.searchNode(del);
        // Originally, I did not check if the record existed before deleting, but
        // I think its good practice to make sure it exists before editing the BST
        // in any way to avoid errors.
        if(exists){
            BST.remove(del);
            cout << "The record has been deleted.\n\n";
        }
        else{
            cout << "The record does not exist.\n\n";
        }
    }

    // searchRecord() searches for a record in the BST.
    // returns: nothing
    // arguments: IntBinaryTree& BST
    void searchRecord(IntBinaryTree& BST){
        string search;
        cout << "\nEnter the record to search for: ";
        cin >> search;
        bool wasFound = BST.searchNode(search);
        if(wasFound){
            cout << "Record with code " << search << " exists in the BST.\n\n";
        }
        else{
            cout << "Record with code " << search << " does not exist in the BST.\n\n";
        }
    }

    // modifyRecord() modifies a record in the BST by removing it and adding a new
    // node in the BST.
    // returns: nothing
    // arguments: IntBinaryTree& BST
    void modifyRecord(IntBinaryTree& BST){
        string add, del;
        cout << "\nEnter the record you want to modify: ";
        cin >> del;
        bool exists = BST.searchNode(del);
        if(exists){
            cout << "Enter what the record's new code will be: ";
            cin >> add;
            // I found this kind of interesting, since it isn't really modifying
            // anything, its just deleting the record and then adding a new one.
            // I would've imagined modifyRecord() to just change the record's code,
            // but I think that would break the program because of how 
            // displayInOrder() works.
            BST.remove(del);
            BST.insertNode(add);
            cout << " The record has been modified.\n\n";
        }
        else{
            cout << "Record with code " << del << " does not exist in the BST.\n\n";
        }
    }