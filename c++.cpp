#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

class Person {
protected:
    string name;
    int age;

public:
    Person() {
        name = "";
        age = 0;
    }

    Person(string n, int a) {
        name = n;
        age = a;
    }

    virtual void display() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }
};

class Guest : public Person {
private:
    int roomNo;
    int days;
    string phone;
    string citizenship;

public:
    Guest() : Person() {
        roomNo = 0;
        days = 0;
        phone = "";
        citizenship = "";
    }

    Guest(string n, int a, int r, int d, string p, string c)
        : Person(n, a) {
        roomNo = r;
        days = d;
        phone = p;
        citizenship = c;
    }

    void setData() {
        cout << "Enter Name: ";
        getline(cin >> ws, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Room Number: ";
        cin >> roomNo;
        cout << "Enter Days of Stay: ";
        cin >> days;
        cin.ignore();

        // Keep asking until at least one is provided
        do {
            cout << "Enter Phone Number (enter - if none): ";
            getline(cin, phone);
            cout << "Enter Citizenship Number (enter - if none): ";
            getline(cin, citizenship);
            if (phone == "-" && citizenship == "-") {
                cout << "\nERROR: Phone Number or Citizenship Number is required!\n";
                cout << "Please provide at least one.\n\n";
            }
        } while (phone == "-" && citizenship == "-");
    }
    int getRoom() {
        return roomNo;
    }
    void display() override {
        cout << "---------------------------------\n";
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Room No: " << roomNo << endl;
        cout << "Days: " << days << endl;
        if (phone == "-")
            cout << "Phone: Not Provided" << endl;
        else
            cout << "Phone: " << phone << endl;

        if (citizenship == "-")
            cout << "Citizenship: Not Provided" << endl;
        else
            cout << "Citizenship: " << citizenship << endl;

        cout << "---------------------------------\n";
    }
    void save(ofstream &file) {
        file << name << endl;
        file << age << endl;
        file << roomNo << endl;
        file << days << endl;
        file << phone << endl;
        file << citizenship << endl;
    }
};
class Hotel {
private:
    vector<Guest> guests;
    string adminPassword;
public:
    Hotel() {
        adminPassword = "admin123";
    }
    bool checkPassword() {
        string pass;

        cout << "Enter Admin Password: ";
        cin >> pass;
        if (pass == adminPassword) {
            return true;
        }
        cout << "Wrong Password!\n";
        return false;
    }
    void addGuest() {
        Guest g;
        g.setData();
        for (int i = 0; i < guests.size(); i++) {
            if (guests[i].getRoom() == g.getRoom()) {
                cout << "Room already occupied!\n";
                return;
            }
        }
        guests.push_back(g);
        cout << "\nGuest Added Successfully!\n";
    }
    void showGuests() {
        if (!checkPassword())
            return;
        if (guests.empty()) {
            cout << "No guest records.\n";
            return;
        }
        for (int i = 0; i < guests.size(); i++) {
            guests[i].display();
        }
    }
    void searchRoom() {
        if (!checkPassword())
            return;
        int room;
        cout << "Enter Room Number: ";
        cin >> room;
        for (int i = 0; i < guests.size(); i++) {
            if (guests[i].getRoom() == room) {
                guests[i].display();
                return;
            }
        }
        cout << "Room is empty.\n";
    }
    void deleteGuest() {
        if (!checkPassword())
            return;

        int room;
        cout << "Enter Room Number to Check-out: ";
        cin >> room;
        for (int i = 0; i < guests.size(); i++) {
            if (guests[i].getRoom() == room) {
                guests.erase(guests.begin() + i);
                cout << "Guest Checked Out Successfully!\n";
                return;
            }
        }
        cout << "Room not found.\n";
    }
    void saveToFile() {
        ofstream file("hotel.txt");
        if (!file) {
            cout << "Error opening file!\n";
            return;
        }
        for (int i = 0; i < guests.size(); i++) {
            guests[i].save(file);
        }
        file.close();
        cout << "Data Saved Successfully!\n";
    }
    void loadFromFile() {
        ifstream file("hotel.txt");
        if (!file) {
            cout << "No previous file found.\n";
            return;
        }
        guests.clear();
        string n, p, c;
        int a, r, d;
        while (getline(file, n)) {
            file >> a;
            file >> r;
            file >> d;
            file.ignore();
            getline(file, p);
            getline(file, c);
            Guest g(n, a, r, d, p, c);
            guests.push_back(g);
        }
        file.close();
        cout << "Data Loaded Successfully!\n";
    }
};
int main() {
    Hotel hotel;
    hotel.loadFromFile();
    int choice;
    do {
        cout << "\n========== HOTEL MANAGEMENT SYSTEM ==========\n";
        cout << "1. Register Guest\n";
        cout << "2. Show All Guests (Password Required)\n";
        cout << "3. Search Guest by Room (Password Required)\n";
        cout << "4. Check-out Guest (Password Required)\n";
        cout << "5. Save Data\n";
        cout << "6. Load Data\n";
        cout << "7. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            hotel.addGuest();
            break;
        case 2:
            hotel.showGuests();
            break;
        case 3:
            hotel.searchRoom();
            break;
        case 4:
            hotel.deleteGuest();
            break;
        case 5:
            hotel.saveToFile();
            break;
        case 6:
            hotel.loadFromFile();
            break;
        case 7:
            hotel.saveToFile();
            cout << "Thank you for using Hotel Management System.\n";
            break;
        default:
            cout << "Invalid Choice!\n";
        }
    } while (choice != 7);
    return 0;
}



