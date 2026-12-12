#include <iostream>
#include <iomanip>
#include <map>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <queue>

using namespace std;

const int cinIgnoreLimit = 100000;
const int renewalDayCutoff = 30;
const int currentDate = 20260515;
const int minId = 100000;
const int maxId = 999999;
const double memberShipCost = 49.99;
const int queueMin = 5;
const int queueMax = 10;
const double massageCost = 24.99;
const double pMassageCost = 39.99;
const double dMassageCost = 49.99;
const int massageNum = 3;

struct Transaction{
    string item;
    double amount;
    int date;
    string id;
};

struct GymMember{
    int daysSinceRenew;
    string name;
    string id;
    vector<Transaction> transactions;
};

void displayMemberships(map<string, GymMember> gM);
void displayMemberTransactions(const map<string, GymMember>& gM);
void displayAllTransactions(const vector<Transaction>& aT);
void displayOverdueRenewals(map<string, GymMember> gM);
void displayMassageQueue(const queue<GymMember>& q);
void searchGymMember(const map<string, GymMember>& gM);
void addGymMember(map<string, GymMember>& gM, vector<Transaction>& t);
void removeGymMember(map<string, GymMember>& gM);
void addTransaction(map<string, GymMember>& gM, vector<Transaction>& t);
void refundTransaction(map<string, GymMember>& gM, vector<Transaction>& t);
void modifyMemberName(map<string, GymMember>& gM);
void incrementMassageQueue(map<string, GymMember>& gM, vector<Transaction>& t, queue<GymMember>& q);

int main(){

    cout << fixed << setprecision(2);
    srand(time(0));

    map<string, GymMember> gymMembers;
    vector<Transaction> gymTransactions;
    queue<GymMember> massageQueue;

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
        istringstream iss(line);
        if(getline(iss, name, '|') && getline(iss, id, '|') && 
           getline(iss, dsr, '|')){
            int daysSinceRenew = stoi(dsr);
            GymMember member;
            member.id = id;
            member.name = name;
            member.daysSinceRenew = daysSinceRenew;

            gymMembers[member.id] = member;
           }
    }

    ifstream inFile1("transactionsList.txt");
    if(!inFile1){
        cout << "Could not open file for reading, please make sure that the ";
        cout << "name of the file is correct, and rerun the program.\n";
        return 1;
    }
    string date;
    string idT;
    string amt;
    string item;
    string lineT;
    while(getline(inFile1, lineT)){
        istringstream issT(lineT);
        if(getline(issT, date, '|') && getline(issT, idT, '|') && 
           getline(issT, amt, '|') && getline(issT, item, '|')){
            double amountPaid = stod(amt);
            int dateOfTransaction = stoi(date);
            Transaction transaction;
            transaction.date = dateOfTransaction;
            transaction.id = idT;
            transaction.amount = amountPaid;
            transaction.item = item;

            gymTransactions.push_back(transaction);

            auto it  = gymMembers.find(transaction.id);
            if(it != gymMembers.end()){
                it->second.transactions.push_back(transaction);
            }
           }
    }

    int numQueue = rand() % (queueMax - queueMin + 1) + queueMin;
    for(int i = 0; i < numQueue; i++){
        if(gymMembers.empty()){
            break;
        }
        GymMember person;
        int pick = rand() % gymMembers.size();
        auto it  = gymMembers.begin();
        advance(it, pick);
        person = it->second;
        massageQueue.push(person);
    }

    sort(gymTransactions.begin(), gymTransactions.end(), 
        [](const Transaction& a, const Transaction&b){
            return a.date < b.date;
    });

    int choice;
        
        do {
            cout << "Gym Memberships Overview Menu:" << endl;
            cout << "[1] View current memberships" << endl;
            cout << "[2] View a member's transactions" << endl;
            cout << "[3] View all member transactions" << endl;
            cout << "[4] View overdue membership renewals" << endl;
            cout << "[5] View massage queue" << endl;
            cout << "[6] Search for a membership" << endl;
            cout << "[7] Add a membership" << endl;
            cout << "[8] Remove a membership" << endl;
            cout << "[9] Add a transaction" << endl;
            cout << "[10] Refund a transaction" << endl;
            cout << "[11] Modify member info" << endl;
            cout << "[12] Massage front in line" << endl;
            cout << "[0] Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            cout << endl;

            if(cin.fail()){
                cout << "Invalid choice, please pick a choice from the display.\n\n";
                cin.clear();
                cin.ignore(cinIgnoreLimit, '\n');
                choice = -1;
                continue;
            }

            switch (choice) {
                case 1:
                    displayMemberships(gymMembers);
                    break;
                case 2:
                    displayMemberTransactions(gymMembers);
                    break;
                case 3:
                    displayAllTransactions(gymTransactions);
                    break;
                case 4:
                    displayOverdueRenewals(gymMembers);
                    break;
                case 5:
                    displayMassageQueue(massageQueue);
                    break;
                case 6:
                    searchGymMember(gymMembers);
                    break;
                case 7:
                    addGymMember(gymMembers, gymTransactions);
                    break;
                case 8:
                    removeGymMember(gymMembers);
                    break;
                case 9:
                    addTransaction(gymMembers, gymTransactions);
                    break;
                case 10:
                    refundTransaction(gymMembers, gymTransactions);
                    break;
                case 11:
                    modifyMemberName(gymMembers);
                    break;
                case 12:
                    incrementMassageQueue(gymMembers, gymTransactions, massageQueue);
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

void displayMemberships(map<string, GymMember> gM){
    for(const auto& entry: gM){
        const string& id = entry.first;
        const GymMember& member = entry.second;
        cout << "Member ID: " << id << endl;
        cout << " > Name: " << member.name << endl;
        cout << " > Days since Renewal: " << member.daysSinceRenew << endl;
        cout << " > Number of Transactions: " << member.transactions.size() << endl;
    } 
    cout << endl;
}

void displayMemberTransactions(const map<string, GymMember>& gM){
    string search;
    int choice;
    cout << "Who would you like to view the transactions of?" << endl;
    cout << "To search by ID, enter 1, and by full name, enter 2: ";
    while(!(cin >> choice) || (choice != 1 && choice != 2)){
        if(cin.fail()){
            cin.clear();
            cin.ignore(cinIgnoreLimit, '\n');
        }
        cout << "Invalid choice, please pick either 1; by ID, or 2; by name:";   
    }
    if(choice == 1){
        cout << "Please enter the ID of the member you'd like to view the ";
        cout << "transactions of: ";
        cin >> search;
        while(gM.find(search) == gM.end()){
            cout << "ID not found, please enter a valid member's ID: ";
            cin >> search;
        }
        const GymMember& view = gM.at(search);
        cout << "Member Name: " << view.name << " | ID: " << view.id << endl;
        cout << endl << view.name << "'s Transactions: " << endl;
        for(const auto& t: view.transactions){
            cout << "Date: " << t.date << " Amount: " << t.amount;
            cout << " Item: " << t.item << endl;
        }
        cout << "- End of Transactions List -" << endl;
    }
    else{
        bool found = false;
        cout << "Please enter the full name of the member you'd like to view ";
        cout << "the transactions of: ";
        cin.ignore(cinIgnoreLimit, '\n');
        while(!found){
            getline(cin, search);
            
            for(const auto& pair: gM){
                if(pair.second.name == search){
                    const GymMember& member = pair.second;
                    cout << "Member Name: " << member.name << " | ID: ";
                    cout << member.id << endl << endl;
                    cout << member.name << "'s Transactions: " << endl;
                    for(const auto& t: member.transactions){
                        cout << "Date: " << t.date << " Amount: " << t.amount;
                        cout << " Item: " << t.item << endl;
                    }
                    cout << "- End of Transactions List -" << endl;
                    found = true;
                    break;
                }
            }

            if(!found){
                cout << "Member not found, please enter a valid member's name: ";
            }
        }
    }
    cout << endl;
}
void displayAllTransactions(const vector<Transaction>& aT){
    cout << "List of All Gym Transactions (sorted by date):" << endl;
    for(const auto& t: aT){
        cout << "Date: " << t.date << " ID: " << t.id << " Amount: " << t.amount;
        cout << " Item: " << t.item << endl;
    }
    cout << "- End of Transactions List -" << endl << endl;
}
void displayOverdueRenewals(map<string, GymMember> gM){
    priority_queue<pair<int, string>> pq;

    for(const auto& m: gM){
        if(m.second.daysSinceRenew >= renewalDayCutoff){
            pq.push({m.second.daysSinceRenew, m.second.name});
        }
    }

    if(pq.empty()){
        cout << "There are no overdue membership renewals." << endl << endl;
        return;
    }

    cout << "Members with Overdue Renewals (30+ days since renewal):" << endl;
    while(!pq.empty()){
        cout << "  Member: " << pq.top().second;
        cout << "  Days Since Renewal: " << pq.top().first << endl;
        pq.pop();
    }
    cout << endl;
}
void searchGymMember(const map<string, GymMember>& gM){
    string search;
    cout << "What is the name of the member you are searching for?: ";
    cin.ignore(cinIgnoreLimit, '\n');
    getline(cin, search);    
    for(const auto& pair: gM){
        if(pair.second.name == search){
            const GymMember& member = pair.second;
            cout << endl;
            cout << "Member Name: " << member.name << " | ID: ";
            cout << member.id << endl;
            cout << member.name << "'s Transactions: " << endl;
            for(const auto& t: member.transactions){
                cout << "Date: " << t.date << " Amount: " << t.amount;
                cout << " Item: " << t.item << endl;
            }
            cout << "- End of Transactions List -" << endl << endl;
            return;
        }
    }
    cout << "A member with that name was not found in our database." << endl << endl;
}

void addGymMember(map<string, GymMember>& gM, vector<Transaction>& t){
    string newName;
    GymMember newMember;
    Transaction membershipTransaction;
    int newId;
    string newIdString;
    bool empty = false;
    bool unique = false;
    cout << "What is the name of the new member?: ";
    cin.ignore(cinIgnoreLimit, '\n');
    while(!empty){
        getline(cin, newName);
            if(!newName.empty()){
                empty = true;
            }
            else{
                cout << "Invalid input, please enter a valid name: ";
            }
    }
    while(!unique){
        newId = rand() % (maxId - minId + 1) + minId;
        newIdString = to_string(newId);
        if(gM.find(newIdString) == gM.end()){
            unique = true;
        }
    }
    newMember.daysSinceRenew = 0;
    newMember.id = newIdString;
    newMember.name = newName;
    membershipTransaction.amount = memberShipCost;
    membershipTransaction.date = currentDate;
    membershipTransaction.id = newMember.id;
    membershipTransaction.item = "Monthly Membership";
    newMember.transactions.push_back(membershipTransaction);
    t.push_back(membershipTransaction);
    gM[newMember.id] = newMember;
    cout << "The new gym member, " << newMember.name << " has been added.";
    cout << endl << endl;
}
void removeGymMember(map<string, GymMember>& gM){
    string remove;
    string removeId;
    string removeName;
    bool found = false;
    cout << "What is the name of the member you'd like to remove?: ";
    cin.ignore(cinIgnoreLimit, '\n');
    while(!found){
        getline(cin, remove);
            
        for(auto& pair: gM){
            if(pair.second.name == remove){
                    removeId = pair.second.id;
                    removeName = pair.second.name;
                    found = true;
                    break;
            }
        }

        if(!found){
            cout << "Member not found, please enter a valid member's name: ";
        }
    }
    gM.erase(removeId);
    cout << "The member, " << removeName << " has been removed from the gym.";
    cout << endl << endl;
}
void addTransaction(map<string, GymMember>& gM, vector<Transaction>& t){
    int choice;
    string search;
    double amount;
    string item;
    cout << "Would you like to identify the member making the transaction ";
    cout << "with their ID or name? Type 1 for ID, 2 for name: ";
    while(!(cin >> choice) || (choice != 1 && choice != 2)){
        if(cin.fail()){
            cin.clear();
            cin.ignore(cinIgnoreLimit, '\n');
        }
        cout << "Invalid choice, please pick either 1; by ID, or 2; by name:";   
    }
    if(choice == 1){
        cout << "Please enter the ID of the member making the transaction: ";
        cin >> search;
        while(gM.find(search) == gM.end()){
            cout << "ID not found, please enter a valid member's ID: ";
            cin >> search;
        }
        GymMember& exist = gM.at(search);
        cout << "How much did this member pay?: ";
        while(!(cin >> amount)){
            if(cin.fail()){
                cin.clear();
                cin.ignore(cinIgnoreLimit, '\n');
            }
            cout << "Invalid input, please enter a valid amount of money paid: ";
        }
        cout << "What did this member pay for?: ";
        bool good = false;
        cin.ignore(cinIgnoreLimit, '\n');
        while(!good){
            getline(cin, item);
            if(!item.empty()){
                good = true;
            }
            else{
                cout << "Invalid input, please enter the name of a valid item: ";
            }
        }
        Transaction latest;
        latest.amount = amount;
        latest.date = currentDate;
        latest.id = exist.id;
        latest.item = item;
        exist.transactions.push_back(latest);
        t.push_back(latest);
        cout << endl;
        cout << "Transaction has been completed." << endl;
        cout << "Date: " << latest.date << " ID: " << latest.id << " Amount: ";
        cout << latest.amount << " Item: " << latest.item << endl << endl;
    }
    else{
        bool found = false;
        GymMember* exist = nullptr;
        cout << "Please enter the full name of the member making the transaction: ";
        cin.ignore(cinIgnoreLimit, '\n');
        while(!found){
            getline(cin, search);
            
            for(auto& pair: gM){
                if(pair.second.name == search){
                    exist = &pair.second;
                    found = true;
                    break;
                }
            }

            if(!found){
                cout << "Member not found, please enter a valid member's name: ";
            }
        }
        cout << "How much did this member pay?: ";
        while(!(cin >> amount)){
            if(cin.fail()){
                cin.clear();
                cin.ignore(cinIgnoreLimit, '\n');
            }
            cout << "Invalid input, please enter a valid amount of money paid: ";
        }
        cout << "What did this member pay for?: ";
        bool good = false;
        cin.ignore(cinIgnoreLimit, '\n');
        while(!good){
            getline(cin, item);
            if(!item.empty()){
                good = true;
            }
            else{
                cout << "Invalid input, please enter the name of a valid item: ";
            }
        }
        Transaction latest;
        latest.amount = amount;
        latest.date = currentDate;
        latest.id = exist->id;
        latest.item = item;
        exist->transactions.push_back(latest);
        t.push_back(latest);
        cout << endl;
        cout << "Transaction has been completed." << endl;
        cout << "Date: " << latest.date << " ID: " << latest.id << " Amount: ";
        cout << latest.amount << " Item: " << latest.item << endl << endl;

    }
    cout << endl;
    
}
void refundTransaction(map<string, GymMember>& gM, vector<Transaction>& t){
    string refundName;
    string itemName;
    GymMember* refundPerson = nullptr;
    double refundAmt;
    bool found1 = false;
    bool found2 = false;
    cout << "What is the name of the member who would like a refund?: ";
    cin.ignore(cinIgnoreLimit, '\n');
    while(!found1){
        getline(cin, refundName);
        if(!refundName.empty()){
            for(auto& pair: gM){
                if(pair.second.name == refundName){
                    found1 = true;
                    refundPerson = &pair.second;
                    break;
                }
            }
            if(!found1){
                cout << "A member with name " << refundName << " was not found in ";
                cout << "our database." << endl;
                cout << "Please enter a name of a member from the gym: ";
            }
        }
        else{
            cout << "Please enter a name: ";
        }
    }
    if(refundPerson->transactions.empty()){
        cout << refundPerson->name << " does not have any transactions to refund.";
        cout << endl << endl;
        return;
    }
    else{
        cout << "What is the item they would like a refund for?: ";
        while(!found2){
            getline(cin, itemName);
            if(!itemName.empty()){
                for(Transaction te: refundPerson->transactions){
                    if(itemName == te.item){
                        found2 = true;
                        refundAmt = -abs(te.amount);
                        break;
                    }
                }
                if(!found2){
                    cout << "A " << itemName << " item was not found in ";
                    cout << refundPerson->name << "'s transaction list." << endl;
                    cout << "Please enter a valid item to be refunded: ";
            }
        }
        else{
                cout << "Please enter the name of the item: ";
            }
        }
        Transaction refund;
        refund.amount = refundAmt;
        refund.date = currentDate;
        refund.id = refundPerson->id;
        refund.item = itemName;
        refundPerson->transactions.push_back(refund);
        t.push_back(refund);
        cout << "A refund for the " << itemName << " has been issued.";
        cout << endl << endl;
    }
}
void modifyMemberName(map<string, GymMember>& gM){
    string changeName;
    string changeToName;
    GymMember* exist = nullptr;
    bool found = false;
    bool empty = false;
    cout << "What is the current name of the member you'd like to change the name of?: ";
    cin.ignore(cinIgnoreLimit, '\n');
    while(!found){
        getline(cin, changeName);
            
        for(auto& pair: gM){
            if(pair.second.name == changeName){
                    exist = &pair.second;
                    found = true;
                    break;
            }
        }

        if(!found){
            cout << "Member not found, please enter a valid member's name: ";
        }
    }
    cout << "What would you like to change " << exist->name << "'s name to?: ";
    while(!empty){
        getline(cin, changeToName);
        if(!changeToName.empty()){
            empty = true;
        }
        else{
            cout << "Invalid input, please enter a valid name: ";
        }
    }
    exist->name = changeToName;

    cout << changeName << "'s name has successfully been changed to ";
    cout << changeToName << ".";
    cout << endl << endl;
}

void displayMassageQueue(const queue<GymMember>& q){
    queue<GymMember> copy;
    copy = q;
    if(copy.empty()){
        cout << "The massage queue is empty." << endl << endl;
        return;
    }
    cout << "Massage Queue from front to back: " << endl;
    while(!copy.empty()){
        cout << "  " << copy.front().name << endl;
        copy.pop();
    }
    cout << "- End of Massage Queue-" << endl << endl;
}

void incrementMassageQueue(map<string, GymMember>& gM, vector<Transaction>& t, queue<GymMember>& q){
    if(q.empty()){
        cout << "The massage queue is empty." << endl << endl;
        return;
    }
    else{
        GymMember front = q.front();
        Transaction massage;
        q.pop();
        auto it = gM.find(front.id);
        if(it == gM.end()){
            cout << front.name << " was not found to be a gym member, and ";
            cout << "was kicked out of the queue." << endl << endl;
            return;
        }
        else{
            int chance = rand() % massageNum;
            massage.date = currentDate;
            massage.id = front.id;
            if(chance == 0){
                massage.amount = massageCost;
                massage.item = "Massage";
                it->second.transactions.push_back(massage);
                t.push_back(massage);
                cout << front.name << " paid " << massageCost << " and ";
                cout << "received a massage." << endl << endl;
            }
            else if(chance == 1){
                massage.amount = pMassageCost;
                massage.item = "Premium Massage";
                it->second.transactions.push_back(massage);
                t.push_back(massage);
                cout << front.name << " paid " << pMassageCost << " and ";
                cout << "received a premium massage." << endl << endl;
            }
            else{
                massage.amount = dMassageCost;
                massage.item = "Deluxe Ultra Massage";
                it->second.transactions.push_back(massage);
                t.push_back(massage);
                cout << front.name << " paid " << dMassageCost << " and ";
                cout << "received a deluxe ultra massage." << endl << endl;
            }
            
        }
    }
}