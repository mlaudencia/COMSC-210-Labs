// COMSC-210 | Lab 37 | Jeremy Laudencia

// Here, I include <iostream> to handle displaying the map entries and all,
// <fstream> to read in the data file provided in the lab instructions,
// <map> and <list> since we need to use them in this lab,
// and <algorithm> to use find in my modifyHash() function.
#include <iostream>
#include <fstream>
#include <map>
#include <list>
#include <algorithm>
using namespace std;

// Here's a constant for the map entries that will be used in displayHundred().
// The other two constants are for validating inputs from the user and handling
// errors that might come along with the length of an input.
const int maxEntries = 100;
const int codeLength = 12;
const int cinIgnoreLimit = 100000;

int gen_hash_index(string key);
void displayHundred(map<int, list<string>> ht);
void searchHash(map<int, list<string>> ht);
void addHash(map<int, list<string>>& ht);
void removeHash(map<int, list<string>>& ht);
void modifyHash(map<int, list<string>>& ht);

int main() {
  
    // Make the hash_table with the key as an int, and the value as a list
    map<int, list<string>> hash_table;

    // Read in the data file, and return an error code if it cannot be read
    ifstream inFile("lab-37-data-3.txt");
    if(!inFile){
        cout << "Could not open file for reading, please make sure that the ";
        cout << "name of the file is correct, and rerun the program.\n";
        return 1;
    }
    string code;
    int total;
    // Push the codes into their respective spots in the hash_table depending
    // on the total of the ASCII values of the characters in it
    while(inFile >> code){
        total = gen_hash_index(code);
        hash_table[total].push_back(code);
    };

    int choice;
        
        do {
            cout << "Hash Table Menu:" << endl;
            cout << "[1] Print first 100 entries" << endl;
            cout << "[2] Search for key" << endl;
            cout << "[3] Add a key" << endl;
            cout << "[4] Remove a key" << endl;
            cout << "[5] Modify a key" << endl;
            cout << "[0] Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            cout << endl;

            // I feel like usually, I don't validate my menu choices because
            // of the default below, but I added this after finding a cin error
            // in one of my functions below, so just in case, this is here. 
            if(cin.fail()){
                cout << "Invalid choice, please pick a choice from the display.\n\n";
                cin.clear();
                cin.ignore(cinIgnoreLimit, '\n');
                // This just makes it so the choice doesn't hit the != 0 below.
                choice = -1;
                continue;
            }

            switch (choice) {
                case 1:
                    displayHundred(hash_table);
                    break;
                case 2:
                    searchHash(hash_table);
                    break;
                case 3:
                    addHash(hash_table);
                    break;
                case 4:
                    removeHash(hash_table);
                    break;
                case 5:
                    modifyHash(hash_table);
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

// gen_hash_index() takes in a string, and returns the ASCII value total of 
// the characters in it
// arguments: string key
// returns: an integer, sum
int gen_hash_index(string key){
    int sum = 0;
    // The below takes in a code and goes char by char of a key, and adds its
    // value to a total, then returns it
    for(int i = 0; i < key.length(); i++){
        char current = key[i];
        int asciiVal = (int)current;
        sum += asciiVal;
    }
    return sum;
}

// displayHundred() takes in a hash table and displays the first 100 map
// entries and their codes
// arguments: map<int, list<string>> ht
// returns: nothing
void displayHundred(map<int, list<string>> ht){
    int numEntries = 0;
    cout << "FIRST 100 MAP ENTRIES" << endl;
    // This took quite a bit of thinking for me. At first, I wrapped everything
    // in a while loop just so that until that condition was met, it would loop
    // but I reread the instructions wrong, which made me think about how to
    // make the function wrong. At first, I thought I was supposed to display
    // the first 100 LIST entries, so I wanted the loop to go until the number
    // of codes displayed was 100, but that wasn't it.

    // After I realized my mistake, I rewrote my code and used iterators to get
    // the different stuff in the map, which I needed to touch back on. I don't
    // think we needed to print the keys with the codes, but I think it is good
    // practice to have organization in displays like that.
    for(const auto& pair : ht){
        if(numEntries < maxEntries){
            int key = pair.first;
            cout << "  Entries for key: " << key << endl;
            for(string code : pair.second){
                    cout << "    " << code << endl;
            }
            numEntries++;
        }
        else{
            break;
            }
       }
}

// searchHash() searches the hash table for an inputted key.
// arguments: map<int, list<string>> ht
// returns: nothing
void searchHash(map<int, list<string>> ht){
    int search;
    cout << "What key would you like to search for?: ";
    cin >> search;
    // This is what triggered the cin error I mentioned earlier. While I was
    // testing, I put an invalid key, and this freaked out an did an infinite
    // loop of printing the menu, so now this is here, and there's catches for
    // the other cins in the rest of the code.
    if(cin.fail()){
        cout << "Invalid key, please try again (key must be an integer)";
        cin.clear();
        cin.ignore(cinIgnoreLimit, '\n');
        // Brings the user back to the main menu.
        return;
    }
    auto it = ht.find(search);
    if(it != ht.end()){
        cout << "Found key " << search << "! Key ";
        cout << search << " has entries:\n" << endl;
        for(string& code: it->second){
            cout << "  " << code << endl;
        }
        cout << endl;
    }
    else
        cout << "Key " << search << " was not found in the hash table.\n\n";

}

// addHash() adds a code to the hash table.
// arguments: map<int, list<string>>& ht
// returns: nothing
void addHash(map<int, list<string>>& ht){
    // Unlike the two functions above, this changes the hash table, so ht is
    // passed by reference.

    // Also, in the lab instructions, we're told to "add a key", but with how
    // codes each have their own key unless modified, there's no way to just
    // add a key that isn't already there unless you add a code with that new
    // key, so I just ended up making an add code function. I had the same
    // logic for modifyHash().
    string add;
    cout << "Please type the code that you would like to add: ";
    cin >> add;
    // The below just validates the length of the inputted code.
    while(add.length() != codeLength){
        cout << "The code must be 12-characters long, please type another ";
        cout << "code: ";
        cin >> add;
    }

    int key = gen_hash_index(add);

    // Something I found interesting was that if key doesn't already exist
    // from all the codes being read in in main, this actually makes that new
    // key and pushes back that new code, add, at the same time.
    ht[key].push_back(add);

    cout << "Code with key of " << key << " has been added to the hash table.\n"; 
}

// removeHash() removes the key the user inputs.
// arguments: map<int, list<string>>& ht
// returns: nothing
void removeHash(map<int, list<string>>& ht){
    int remove;
    cout << "What key would you like to remove?: ";
    cin >> remove;
    if(cin.fail()){
        cout << "Invalid key, please try again (key must be an integer)\n\n";
        cin.clear();
        cin.ignore(cinIgnoreLimit, '\n');
        return;
    }

    auto it = ht.find(remove);
    if(it != ht.end()){
        ht.erase(remove);
        cout << "Key " << remove << " and its entries have been removed from ";
        cout << "the hash table.\n\n";
    }
    else
        cout << "Key " << remove << " does not exist in the has table.\n\n";
}

// modifyHash() modifies the user's inputted code into another code.
// arguments: map<int, list<<string>>& ht
// returns: nothing
void modifyHash(map<int, list<string>>& ht){
    // Like addHash(), you can't modify a key like the lab instructions ask for
    // logically, or else there would be codes underneath the wrong key, so I
    // just made it to modify codes, removing the old code and adding the new
    // one to the hash table under its respective key.
    string modify;
    cout << "What code would you like to modify?: ";
    cin >> modify;
    while(modify.length() != codeLength){
        cout << "The code must be 12-characters long, please type another ";
        cout << "code: ";
        cin >> modify;
    }

    int key = gen_hash_index(modify);
    auto it = ht.find(key);
    if(it != ht.end()){
        // Since we have to search for if that key exists unlike the other
        // functions, we iterate through the codes of the key and check if
        // their desired code to modify exists.
        auto& codes = it->second;
        auto listIt = find(codes.begin(), codes.end(), modify);

        if(listIt != codes.end()){
            string newCode;
            cout << "What would you like to change the code into?: ";
            cin >> newCode;
            while(newCode.length() != codeLength){
                cout << "The code must be 12-characters long, please type another ";
                cout << "code: ";
                cin >> newCode;
            }
            codes.erase(listIt);

            int newKey = gen_hash_index(newCode);
            ht[newKey].push_back(newCode);
                
            cout << "The code has been modified accordingly.\n\n";
        }
        else
            cout << "The code was not found in the hash table.\n\n";
    }
    else
        cout << "The code was not found in the hash table.\n\n";
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
