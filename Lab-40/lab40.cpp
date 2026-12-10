#include <iostream>
#include <map>
#include <vector>
#include <fstream>

using namespace std;

struct Transaction{
    int time;
    double amount;
    string date;
    string id;
};

struct GymMember{
    int daysSinceRenew;
    string name;
    string id;
    vector<Transaction> transactions;
};

int main(){

    ifstream inFile("gymMemberList.txt");
    if(!inFile){
        cout << "Could not open file for reading, please make sure that the ";
        cout << "name of the file is correct, and rerun the program.\n";
        return 1;
    }

    string name;
    string id;
    int daysSinceRenew;
    string line;
    while(getline(inFile, line)){

    }

    map<string, GymMember> gymMembers;

}