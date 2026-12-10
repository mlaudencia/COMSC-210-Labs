#include <iostream>
#include <map>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>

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

    map<string, GymMember> gymMembers;

    ifstream inFile("gymMemberList.txt");
    if(!inFile){
        cout << "Could not open file for reading, please make sure that the ";
        cout << "name of the file is correct, and rerun the program.\n";
        return 1;
    }

    string name;
    string id;
    string dsr;
    string line;
    while(getline(inFile, line)){
        if(line.empty()){
            continue;
        }

        istringstream iss(line);
        if(getline(iss, name, '|') && getline(iss, id, '|') && 
           getline(iss, dsr, '|')){
            int daysSinceRenew = stoi(dsr);
            GymMember member;
            member.id = id;
            member.name = name;
            member.daysSinceRenew = daysSinceRenew;

            gymMembers.insert(member);
           }
    }

    

}