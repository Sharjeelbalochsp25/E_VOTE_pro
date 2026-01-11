#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

/* ================= BASE USER CLASS ================= */

class User {
protected:
    string id;
    string name;
    string password;
    string role;

public:
    User() {}

    User(string i, string n, string p, string r) {
        id = i;
        name = n;
        password = p;
        role = r;
    }

    virtual void display() = 0;

    bool login(string pass) {
        return pass == password;
    }

    string getID() { return id; }
    string getName() { return name; }
    string getRole() { return role; }
};
/* ================= CNIC HANDLER ================= */
class CNICHandler {
private:
    string fileName = "voted_cnic.txt";

public:
    bool hasVoted(string cnic) {
        ifstream in(fileName);
        string stored;

        while (getline(in, stored)) {
            if (stored == cnic) {
                in.close();
                return true;
            }
        }
        in.close();
        return false;
    }

    void saveCNIC(string cnic) {
        ofstream out(fileName, ios::app);
        out << cnic << endl;
        out.close();
    }
};
/* ================= VOTER CLASS ================= */
class Voter {
private:
    string name;
    int age;
    string cnic;

public:
    string getCNIC() {
        return cnic;
    }

    void input(CNICHandler& cnicHandler) {
        while (true) {
            try {
                string ageStr;

               
                cout << "Enter Name: ";
                getline(cin, name);


                if (name.empty()) {
                    throw runtime_error("Name cannot be empty.");
                }

               
                cout << "Enter Age: ";
                cin >> ageStr;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');


               
                for (char c : ageStr) {
                    if (!isdigit(c)) {
                        throw runtime_error("Age must be a number.");
                    }
                }

                age = stoi(ageStr);

                if (age < 18 || age > 120) {
                    throw runtime_error("Age must be between 18 and 120.");
                }

               
                cout << "Enter CNIC (13 digits): ";
                cin >> cnic;

                if (cnic.length() != 13) {
                    throw runtime_error("CNIC must be exactly 13 digits.");
                }

                for (char c : cnic) {
                    if (!isdigit(c)) {
                        throw runtime_error("CNIC must contain only digits.");
                    }
                }

                if (cnicHandler.hasVoted(cnic)) {
                    throw runtime_error("This CNIC has already voted.");
                }

                
                break;
            }
            catch (exception& e) {
                cout << "Error: " << e.what() << endl;
                cout << "Please try again.\n\n";
            }
        }
    }

};

/* ================= CANDIDATE CLASS ================= */
class Candidate : public User {
private:
    string party;
    int experience;
    int votes;

public:
    Candidate() { votes = 0; }

    Candidate(string i, string n, string p, string partyName, int exp)
        : User(i, n, p, "Candidate") {
        party = partyName;
        experience = exp;
        votes = 0;
    }

    void addVote() { votes++; }
    int getVotes() { return votes; }
    void resetVotes() { votes = 0; }

    void display() override {
        cout << "Candidate: " << name
            << " | Party: " << party
            << " | Experience: " << experience << " years\n";
    }

    void displayWithVotes() {
        display();
        cout << "Votes: " << votes << endl;
    }

    string toFile() {
        return id + "," + name + "," + password + "," +
            party + "," + to_string(experience) + "," + to_string(votes);
    }

    void fromFile(string line) {
        int p1 = line.find(',');
        int p2 = line.find(',', p1 + 1);
        int p3 = line.find(',', p2 + 1);
        int p4 = line.find(',', p3 + 1);
        int p5 = line.find(',', p4 + 1);

        id = line.substr(0, p1);
        name = line.substr(p1 + 1, p2 - p1 - 1);
        password = line.substr(p2 + 1, p3 - p2 - 1);
        party = line.substr(p3 + 1, p4 - p3 - 1);
        experience = stoi(line.substr(p4 + 1, p5 - p4 - 1));
        votes = stoi(line.substr(p5 + 1));
    }
};

/* ================= ADMIN CLASS ================= */
class Admin : public User {
public:
    Admin(string i, string n, string p) : User(i, n, p, "Admin") {}

    void display() override {
        cout << "Admin: " << name << endl;
    }
};

/* ================= FILE HANDLER ================= */
class FileHandler {
private:
    string candidateFile = "candidates.dat";

public:
    void saveCandidates(Candidate c[], int count) {
        ofstream out(candidateFile);
        for (int i = 0; i < count; i++) {
            out << c[i].toFile() << endl;
        }
        out.close();
    }

    void loadCandidates(Candidate c[], int& count) {
        ifstream in(candidateFile);
        string line;
        count = 0;

        while (getline(in, line)) {
            c[count].fromFile(line);
            count++;
        }
        in.close();

        if (count == 0) {
            c[0] = Candidate("C1", "Imran Khan", "pti", "PTI", 5);
            c[1] = Candidate("C2", "Nawaz Sharif", "pmln", "PMLN", 4);
            c[2] = Candidate("C3", "Bilawal Bhutto", "ppp", "PPP", 3);
            count = 3;
            saveCandidates(c, count);
        }
    }
};



/* ================= MAIN ================= */
int main() {
    Candidate candidates[10];
    int candidateCount = 0;
    CNICHandler cnicHandler;

    FileHandler file;
    file.loadCandidates(candidates, candidateCount);

    while (true) {
        cout << "\n1) Voter\n2) Admin\n3) Exit\n";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');


        if (choice == 3) {
            file.saveCandidates(candidates, candidateCount);
            cout << "Saved. Bye!\n";
            break;
        }

      
        if (choice == 1) {
            Voter v;
            v.input(cnicHandler);   

            cout << "\n--- Candidates ---\n";
            for (int i = 0; i < candidateCount; i++) {
                cout << i + 1 << ") ";
                candidates[i].display();
            }

            int vote;
            string voteStr;

            while (true) {
                cout << "Choose candidate: ";
                cin >> voteStr;

               
                bool allDigits = true;
                for (char c : voteStr) {
                    if (!isdigit(c)) {
                        allDigits = false;
                        break;
                    }
                }

                if (!allDigits) {
                    cout << "Error: Candidate number must be numeric.\n";
                    cout << "Please try again.\n\n";
                    continue;
                }

             
                vote = stoi(voteStr);

               
                if (vote < 1 || vote > candidateCount) {
                    cout << "Error: Candidate selection out of range.\n";
                    cout << "Please try again.\n\n";
                }
                else {
                    break; 
                }
            }


            candidates[vote - 1].addVote();
            cnicHandler.saveCNIC(v.getCNIC());
            cout << "Vote recorded successfully!\n";
        }

     
        else if (choice == 2) {
            while (true) {
                cout << "\n1) View Results\n2) Add Candidate\n3) Back\n";
                int op;
                cin >> op;

                if (op == 3) break;

                if (op == 1) {
                    for (int i = 0; i < candidateCount; i++) {
                        candidates[i].displayWithVotes();
                    }
                }

                else if (op == 2) {
                    string id, name, pass, party;
                    int exp;

                    cout << "ID: ";
                    cin >> id;
                    cin.ignore();

                    cout << "Name: ";
                    getline(cin, name);

                    cout << "Password: ";
                    cin >> pass;

                    cout << "Party: ";
                    cin >> party;

                    cout << "Experience: ";
                    cin >> exp;

                    candidates[candidateCount] =
                        Candidate(id, name, pass, party, exp);
                    candidateCount++;

                    cout << "Candidate added.\n";
                }
            }
        }
    }

    return 0;
}
