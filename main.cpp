2#include <iostream>
#include <fstream>
#include <map>
#include <string>

using namespace std;

class ElectionSystem {
private:
    map<int, string> candidates;
    map<string, int> votes;
    map<string, bool> voters; // voterID -> has voted

public:
    ElectionSystem() {
        candidates[1] = "Alice";
        candidates[2] = "Bob";
        candidates[3] = "Charlie";

        for (auto &c : candidates) {
            votes[c.second] = 0;
        }

        loadData();
    }

    void loadData() {
        ifstream file("results.txt");
        string name;
        int count;

        while (file >> name >> count) {
            votes[name] = count;
        }
        file.close();
    }

    void saveData() {
       ofstream file("../results.txt");

        for (auto &v : votes) {
            file << v.first << " " << v.second << endl;
        }
        file.close();
    }

    string registerVoter() {
        string name;
        cout << "Enter voter name: ";
        cin >> name;

        string id = "V" + to_string(voters.size() + 1);

        voters[id] = false;

        ofstream file("voters.txt", ios::app);
        file << id << " 0" << endl;

        cout << "Voter registered. ID = " << id << endl;

        return id;
    }

    bool verifyVoter(string &id) {
        cout << "Enter Voter ID: ";
        cin >> id;

        if (voters.find(id) == voters.end()) {
            cout << "Invalid ID!\n";
            return false;
        }

        if (voters[id]) {
            cout << "You already voted!\n";
            return false;
        }

        return true;
    }

    void showCandidates() {
        cout << "\nCandidates:\n";
        for (auto &c : candidates) {
            cout << c.first << ". " << c.second << endl;
        }
    }

    void vote() {
        string id;

        if (!verifyVoter(id)) return;

        int choice;
        showCandidates();

        cout << "Enter choice: ";
        cin >> choice;

        if (candidates.find(choice) != candidates.end()) {
            string selected = candidates[choice];
            votes[selected]++;

            voters[id] = true;

            saveData();

            cout << "Vote recorded!\n";
        } else {
            cout << "Invalid choice!\n";
        }
    }

    void showResults() {
        cout << "\nLIVE RESULTS:\n";
        for (auto &v : votes) {
            cout << v.first << " : " << v.second << endl;
        }
    }
};

int main() {
    ElectionSystem system;

    int option;

    while (true) {
        cout << "\n===== TUKO KADI SYSTEM =====\n";
        cout << "1. Register Voter\n";
        cout << "2. Vote\n";
        cout << "3. Show Results\n";
        cout << "4. Exit\n";
        cout << "Choose: ";
        cin >> option;

        if (option == 1) system.registerVoter();
        else if (option == 2) system.vote();
        else if (option == 3) system.showResults();
        else break;
    }
}