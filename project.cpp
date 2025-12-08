#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <termios.h>
#include <unistd.h>
#include <cstdio>

using namespace std;

// ------------------- DATA STRUCTURES -------------------

struct Record {
    int no;
    string fullname;
    float score;
};

struct Login {
    string uid;
    string pwd;
    string type;
};

// Built-in accounts
vector<Login> accountDB = {
    {"admin", "admin123", "admin"},
    {"teacher", "staff123", "staff"},
    {"guest", "guest", "guest"}
};

string activeUser;
string activeType;
const string FILE_DATA = "stud_data.txt";

// ------------------- PASSWORD MASKING -------------------
string readPassword() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    string str;
    char ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if ((ch == 127 || ch == '\b') && !str.empty()) {
            str.pop_back();
            cout << "\b \b";
        } else {
            str.push_back(ch);
            cout << "*";
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    cout << endl;
    return str;
}

// ------------------- CREATE DEFAULT DATA -------------------
void initData() {
    ifstream fcheck(FILE_DATA);

    if (fcheck.is_open()) {
        fcheck.close();
        return; 
    }

    ofstream fout(FILE_DATA);
    fout << "10 Hemanth 81.5\n";
    fout << "12 Sasi Kanth 92.0\n";
    fout << "14 Ram Nayak 75.25\n";
    fout << "18 chithanya 88.75\n";
    fout.close();

    cout << "Sample data generated.\n\n";
}

// ------------------- LOGIN VERIFICATION -------------------
bool authenticate() {
    string id, pwd;

    cout << "\n********* LOGIN *********\n";
    cout << "User ID: ";
    cin >> id;

    cout << "Password: ";
    cin.ignore();
    pwd = readPassword();

    for (auto &acc : accountDB) {
        if (acc.uid == id && acc.pwd == pwd) {
            activeUser = acc.uid;
            activeType = acc.type;
            return true;
        }
    }
    return false;
}

// ------------------- CRUD FUNCTIONS -------------------

void addRecord() {
    Record r;

    cout << "Enter Roll No: ";
    cin >> r.no;
    cout << "Enter Name: ";
    cin >> r.fullname;
    cout << "Enter Marks: ";
    cin >> r.score;

    ofstream fout(FILE_DATA, ios::app);
    fout << r.no << " " << r.fullname << " " << r.score << "\n";
    fout.close();

    cout << "Record inserted successfully.\n";
}

void showRecords() {
    ifstream fin(FILE_DATA);
    if (!fin) {
        cout << "No student records available.\n";
        return;
    }

    Record r;
    cout << "\n--- STUDENT DATA ---\n";

    while (fin >> r.no >> r.fullname >> r.score) {
        cout << "Roll: " << r.no
             << " | Name: " << r.fullname
             << " | Marks: " << r.score << endl;
    }
    fin.close();
}

void findRecord() {
    int id;
    cout << "Enter Roll No to find: ";
    cin >> id;

    ifstream fin(FILE_DATA);
    Record r;
    bool ok = false;

    while (fin >> r.no >> r.fullname >> r.score) {
        if (r.no == id) {
            cout << "\nRecord Found:\n";
            cout << "Roll: " << r.no
                 << " | Name: " << r.fullname
                 << " | Marks: " << r.score << endl;
            ok = true;
            break;
        }
    }
    fin.close();

    if (!ok)
        cout << "No matching student.\n";
}

void editRecord() {
    int id;
    cout << "Enter Roll No to modify: ";
    cin >> id;

    ifstream fin(FILE_DATA);
    ofstream temp("temp.txt");

    Record r;
    bool ok = false;

    while (fin >> r.no >> r.fullname >> r.score) {
        if (r.no == id) {
            cout << "New Name: ";
            cin >> r.fullname;
            cout << "New Marks: ";
            cin >> r.score;
            ok = true;
        }
        temp << r.no << " " << r.fullname << " " << r.score << "\n";
    }

    fin.close();
    temp.close();

    remove(FILE_DATA.c_str());
    rename("temp.txt", FILE_DATA.c_str());

    if (ok)
        cout << "Record updated successfully.\n";
    else
        cout << "Record not found.\n";
}

void removeRecord() {
    int id;
    cout << "Enter Roll No to delete: ";
    cin >> id;

    ifstream fin(FILE_DATA);
    ofstream temp("temp.txt");

    Record r;
    bool ok = false;

    while (fin >> r.no >> r.fullname >> r.score) {
        if (r.no == id) {
            ok = true;
            continue;
        }
        temp << r.no << " " << r.fullname << " " << r.score << "\n";
    }

    fin.close();
    temp.close();

    remove(FILE_DATA.c_str());
    rename("temp.txt", FILE_DATA.c_str());

    if (ok)
        cout << "Record removed.\n";
    else
        cout << "Student Not Found.\n";
}

// ------------------- MENUS -------------------

void adminPanel() {
    int ch;

    do {
        cout << "\n--- ADMIN PANEL ---\n";
        cout << "1. Add Student\n";
        cout << "2. View All\n";
        cout << "3. Search\n";
        cout << "4. Modify\n";
        cout << "5. Delete\n";
        cout << "6. Logout\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: addRecord(); break;
            case 2: showRecords(); break;
            case 3: findRecord(); break;
            case 4: editRecord(); break;
            case 5: removeRecord(); break;
            case 6: return;
            default: cout << "Invalid option.\n";
        }
    } while (true);
}

void staffPanel() {
    int ch;
    do {
        cout << "\n--- STAFF PANEL ---\n";
        cout << "1. View Students\n";
        cout << "2. Search\n";
        cout << "3. Logout\n";
        cout << "Choice: ";
        cin >> ch;

        switch(ch) {
            case 1: showRecords(); break;
            case 2: findRecord(); break;
            case 3: return;
            default: cout << "Invalid input.\n";
        }
    } while (true);
}

void guestPanel() {
    int ch;
    do {
        cout << "\n--- GUEST PANEL ---\n";
        cout << "1. View Students\n";
        cout << "2. Logout\n";
        cout << "Choice: ";
        cin >> ch;

        if (ch == 1) showRecords();
        else if (ch == 2) return;
        else cout << "Limited access only!\n";

    } while (true);
}

void routeUser() {
    if (activeType == "admin")
        adminPanel();
    else if (activeType == "staff")
        staffPanel();
    else
        guestPanel();
}

// ------------------- MAIN -------------------
int main() {
    initData();

    if (authenticate()) {
        routeUser();
    } else {
        cout << "Login failed. Exiting...\n";
    }

    return 0;
}

