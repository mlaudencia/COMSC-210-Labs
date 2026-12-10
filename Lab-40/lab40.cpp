#include <iostream>
#include <map>
#include <vector>

using namespace std;

struct GymMember{
    int daysSinceRenew;
    string name;
    string id;
    vector<string, double, int> transactions;
};

int main(){

    map<string, GymMember> gymMembers;

}