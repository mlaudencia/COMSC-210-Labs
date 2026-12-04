#include <iostream>
#include <fstream>
#include <map>
#include <list>
using namespace std;

const int maxEntries = 100;

int gen_hash_index(string key);
void displayHundred(map<int, list<string>> ht);

int main() {
  
    map<int, list<string>> hash_table;

    ifstream inFile("lab-37-data-3.txt");
    if(!inFile){
        cout << "Could not open file for reading, please make sure that the ";
        cout << "name of the file is correct, and rerun the program.\n";
        return 1;
    }
    string code;
    int total;
    while(inFile >> code){
        total = gen_hash_index(code);
        hash_table[total].push_back(code);
    };

    displayHundred(hash_table);
}

int gen_hash_index(string key){
    int sum = 0;
    for(int i = 0; i < key.length(); i++){
        char current = key[i];
        int asciiVal = (int)current;
        sum += asciiVal;
    }
    return sum;
}

void displayHundred(map<int, list<string>> ht){
    int numEntries = 0;
    cout << "FIRST 100 MAP ENTRIES" << endl;
    while(numEntries != maxEntries){
       for(const auto& pair : ht){
        if(numEntries != maxEntries){
            int key = pair.first;
            cout << "  Entries for key: " << key << endl;
            for(string code : pair.second){
                if(numEntries != maxEntries){
                    cout << "    " << code << endl;
                    numEntries++;
                }
                else{
                    break;
                }
            }
        }
        else{
            break;
            }
       }
    }
};

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
