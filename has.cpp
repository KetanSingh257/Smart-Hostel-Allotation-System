#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

namespace Hostel {

// ===================== PERSON ABSTRACT CLASS =====================
class Person {
public:
    virtual void display() const = 0;
};

// ===================== STUDENT =====================
class Student : public Person {
protected:
    int id;
    string name;
    string preference;
    int complaints;

public:
    Student(int id, string name, string pref) {
        this->id = id;
        this->name = name;
        this->preference = pref;
        this->complaints = 0;
    }

    void addComplaint() { complaints++; }

    int getComplaints() const { return complaints; }

    string getPreference() const { return preference; }

    int getId() const { return id; }

    void display() const override {
        cout << "ID: " << id << " Name: " << name 
             << " Pref: " << preference 
             << " Complaints: " << complaints << endl;
    }

    virtual ~Student() {}
};

// ===================== INHERITANCE =====================
class UGStudent : public Student {
public:
    UGStudent(int id, string name, string pref)
        : Student(id, name, pref) {}
};

class PGStudent : public Student {
public:
    PGStudent(int id, string name, string pref)
        : Student(id, name, pref) {}
};

// ===================== ROOM =====================
class Room {
    int roomNo;
    int capacity;
    vector<Student*> students;

public:
    Room(int no, int cap = 2) {
        roomNo = no;
        capacity = cap;
    }

    int compatibilityScore(Student* a, Student* b) {
        int score = 0;
        if (a->getPreference() == b->getPreference())
            score += 10;
        return score;
    }

    bool addStudent(Student* s) {
        if (students.size() < capacity) {
            students.push_back(s);
            return true;
        }
        return false;
    }

    vector<Student*>& getStudents() {
        return students;
    }

    void displayRoom() const {
        cout << "\nRoom " << roomNo << endl;
        for (auto s : students)
            s->display();
    }

    int getRoomNo() const { return roomNo; }

    ~Room() {}
};

// ===================== COMPLAINT =====================
class Complaint {
public:
    virtual void resolve(Student& s) = 0;
};

class NoiseComplaint : public Complaint {
public:
    void resolve(Student& s) override {
        cout << "Noise issue resolved.\n";
        s.addComplaint();
    }
};

class ElectricityComplaint : public Complaint {
public:
    void resolve(Student& s) override {
        cout << "Electricity issue resolved.\n";
        s.addComplaint();
    }
};

// ===================== TEMPLATE SEARCH =====================
template <typename T>
T* searchById(vector<T*>& list, int id) {
    for (auto item : list)
        if (item->getId() == id)
            return item;
    return nullptr;
}

// ===================== HOSTEL SYSTEM =====================
class HostelSystem {
    vector<Student*> students;
    vector<Room*> rooms;

public:
    HostelSystem() {
        for (int i = 1; i <= 5; i++)
            rooms.push_back(new Room(i));
        loadFromFile();
    }

    void addStudent(int id, string name, string pref, bool isPG) {
        Student* s;
        if (isPG)
            s = new PGStudent(id, name, pref);
        else
            s = new UGStudent(id, name, pref);

        students.push_back(s);
    }

    // ===================== FILE HANDLING =====================
    void saveToFile() {
        ofstream file("students.txt");
        for (auto s : students)
            file << s->getId() << " " << s->getPreference() << endl;
    }

    void loadFromFile() {
        ifstream file("students.txt");
        int id;
        string pref;

        while (file >> id >> pref) {
            students.push_back(new UGStudent(id, "LoadedUser", pref));
        }
    }

    // ===================== ALLOCATION =====================
    void allocateRooms() {
        for (auto s : students) {
            for (auto r : rooms) {
                if (r->addStudent(s))
                    break;
            }
        }
    }

    // ===================== AUTO SWAP =====================
    void autoSwap() {
        for (auto r : rooms) {
            auto& s = r->getStudents();
            if (s.size() == 2 &&
                s[0]->getPreference() != s[1]->getPreference()) {
                cout << "Auto swapping needed in Room\n";
            }
        }
    }

    // ===================== COMPLAINT =====================
    void registerComplaint(int id, int type) {
        Student* s = searchById(students, id);

        if (!s) throw "Student not found";

        Complaint* c;

        if (type == 1)
            c = new NoiseComplaint();
        else
            c = new ElectricityComplaint();

        c->resolve(*s);
        delete c;
    }

    // ===================== DISPLAY =====================
    void displayRooms() const {
        for (auto r : rooms)
            r->displayRoom();
    }

    void stats() {
        cout << "\nTotal Students: " << students.size() << endl;
    }

    ~HostelSystem() {
        saveToFile();

        for (auto s : students)
            delete s;
        for (auto r : rooms)
            delete r;
    }
};

} // namespace Hostel

// ===================== MAIN =====================
int main() {
    using namespace Hostel;

    HostelSystem system;
    int choice;

    do {
        cout << "\n===== HOSTEL SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Allocate Rooms\n";
        cout << "3. Display Rooms\n";
        cout << "4. Register Complaint\n";
        cout << "5. Auto Swap\n";
        cout << "6. Stats\n";
        cout << "0. Exit\n";
        cin >> choice;

        try {
            if (choice == 1) {
                int id, type;
                string name, pref;

                cout << "Enter id name pref: ";
                cin >> id >> name >> pref;

                cout << "1 UG 2 PG: ";
                cin >> type;

                system.addStudent(id, name, pref, type == 2);
            }
            else if (choice == 2) {
                system.allocateRooms();
            }
            else if (choice == 3) {
                system.displayRooms();
            }
            else if (choice == 4) {
                int id, type;
                cout << "Enter student id: ";
                cin >> id;
                cout << "1 Noise 2 Electricity: ";
                cin >> type;

                system.registerComplaint(id, type);
            }
            else if (choice == 5) {
                system.autoSwap();
            }
            else if (choice == 6) {
                system.stats();
            }
        }
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }

    } while (choice != 0);

    return 0;
}