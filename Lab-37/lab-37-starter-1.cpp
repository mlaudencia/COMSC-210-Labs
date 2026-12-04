#include <iostream>
#include <fstream>
#include <map>
#include <list>
using namespace std;

int gen_hash_index(string key);

int main() {
  
    map<int, list<string>> hash_table;

    ifstream inFile("lab-37-data-3.txt");
    if(!inFile){
        cout << "Could not open file for reading, please make sure that the ";
        cout << "name of the file is correct, and rerun the program.\n";
        return 1;
    }
    string code;
    while(inFile >> code){

    };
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

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
