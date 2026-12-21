#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <ctime>
#include <cctype>
#include <cmath>

using namespace std;

// ==========================================
// FUNCTION LIST (THE CONTRACT - DO NOT CHANGE)
// ==========================================
class Vehicle; class User; class Booking; class PreBooking; class Feedback;

// Rehan
void createVehicle(string type, string name, int capacity);
void loadVehicles();   void saveVehicles();
int findVehicle(string name);   bool nameExists(string name);
bool setStatus(string name, bool available);
void loadRates();   void saveRates();   double getRate(string type);   void updateRate();
int readNumber();   string readLine(string label);   string fixCase(string s);
bool isDigits(string s, int length);   bool askYesNo(string label);
void adminLogin();   void adminMenu();
void addVehicle();   void updateVehicle();   void deleteVehicle();
void showVehicles(string type, bool onlyAvailable);   void showVehicles();
int countAvailable(string type);   void showVehiclesSorted();
void loadAccounts();   void saveAccounts();
void addIncome(double amount);   void addCost(double amount);
void enterCost();   void profitLoss();
double calculateInsurance(double fee);   double getSecurityFee(double rate);
void freeAll();

// Hamza
void mainMenu();   void userMenu(int userId);
void loadUsers();   void saveUsers();   void registerUser();   int loginUser();
void loadBookings();   void saveBookings();   Booking* findBooking(int id);
void rentVehicle(int userId);   void showShortage(string type);
double calculateBill(Booking* b);   void printReceipt(Booking* b);
void returnVehicle(int userId);   void cancelBooking(int userId);   void viewCustomers();
double calculatePenalty(Booking* b, int lateHours, double damage, bool lost);

// Muneeb (optional)
void preBook(int userId);   void loadPreBookings();   void savePreBookings();
void addDriver(int userId);
void giveFeedback(int userId);   void loadFeedbacks();   void saveFeedbacks();   void showFeedbacks();
void checkReminders(int userId);

// ==========================================
// CLASSES SECTION
// ==========================================

// ---- Hamza (H-2, H-4): TEMPORARY STUBS. Hamza replaces these with the real classes. ----
class Person {
protected:
    string name;
    string phone;
public:
    Person(string n, string p) : name(n), phone(p) {}
};

class Loginable {
protected:
    string password;
public:
    Loginable(string p) : password(p) {}
    bool checkPassword(string p) const { return password == p; }
};

class User : public Person, public Loginable {
    int id;
public:
    User(int i, string n, string p, string pw) : Person(n, p), Loginable(pw), id(i) {}
    int getId() const { return id; }
};

class Booking {
    int id;
public:
    Booking(int i) : id(i) {}
    int getId() const { return id; }
};
// ---- end of Hamza's stubs ----

// ---- Rehan (R-1): Vehicle, LoadVehicle and 6 child classes ----
class Vehicle {
protected:
    string name;
    double ratePerHour;
    bool available;
public:
    Vehicle(string n, double r) : name(n), ratePerHour(r), available(true) {}

    string getName() const { return name; }
    void setName(string n) { name = n; }

    double getRatePerHour() const { return ratePerHour; }
    void setRatePerHour(double rate) {
        if (rate <= 0) {
            throw runtime_error("Rate must be more than 0");
        }
        ratePerHour = rate;
    }

    bool getAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }

    virtual int getCapacity() const { return 0; }

    virtual void displayInfo() const {
        cout << "Vehicle Type: " << getType() << endl;
        cout << "Vehicle Name: " << name << endl;
        cout << "Rate per Hour: " << ratePerHour << endl;
    }
    virtual string getType() const = 0;
    virtual ~Vehicle() {}
};

class Bike : public Vehicle {
public:
    Bike(string name_of_the_Bike, double RatePerHour_Of_Bike) : Vehicle(name_of_the_Bike, RatePerHour_Of_Bike) {}
    string getType() const override { return "Bike"; }
};

class Car : public Vehicle {
public:
    Car(string name_of_the_car, double RatePerHour_of_Car) : Vehicle(name_of_the_car, RatePerHour_of_Car) {}
    string getType() const override { return "Car"; }
};

class Rickshaw : public Vehicle {
public:
    Rickshaw(string name_of_the_Rickshaw, double RatePerHour_of_Rickshaw) : Vehicle(name_of_the_Rickshaw, RatePerHour_of_Rickshaw) {}
    string getType() const override { return "Rickshaw"; }
};

class Van : public Vehicle {
public:
    Van(string name_of_Van, double RatePerHour_of_Van) : Vehicle(name_of_Van, RatePerHour_of_Van) {}
    string getType() const override { return "Van"; }
};

// middle level: Vehicle -> LoadVehicle -> Loader / Pickup (multilevel inheritance)
class LoadVehicle : public Vehicle {
private:
    int capacityKg;
public:
    LoadVehicle(string n, double r, int cap) : Vehicle(n, r), capacityKg(cap) {}

    int getCapacity() const override { return capacityKg; }

    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << "Capacity: " << capacityKg << " kg" << endl;
    }
};

class Loader : public LoadVehicle {
public:
    Loader(string n, double r, int cap) : LoadVehicle(n, r, cap) {}
    string getType() const override { return "Loader"; }
};

class Pickup : public LoadVehicle {
public:
    Pickup(string n, double r, int cap) : LoadVehicle(n, r, cap) {}
    string getType() const override { return "Pickup"; }
};

// ---- Rehan (R-5): Admin. Uses multiple inheritance (Person and Loginable) ----
class Admin : public Person, public Loginable {
    string adminId;
public:
    // reads admin.txt. If the file is missing, it creates it with admin and 1234
    Admin() : Person("Admin", ""), Loginable("") {
        ifstream file("admin.txt");
        if (!(file >> adminId >> password)) {
            adminId = "admin";
            password = "1234";
            ofstream out("admin.txt");
            out << adminId << " " << password << endl;
        }
    }
    string getId() const { return adminId; }
};

// Muneeb: PreBooking (M-1) and Feedback (M-3)

// ==========================================
// GLOBAL LISTS
// ==========================================
vector<Vehicle*> vehicles;
vector<User*> users;
vector<Booking*> bookings;
vector<double> incomes;
vector<double> costs;
vector<PreBooking*> prebookings;
vector<Feedback*> feedbacks;
map<string, double> rates;
Admin admin;

// ==========================================
// REHAN'S FUNCTIONS
// ==========================================

// R-9: prints one vehicle with cout << vehicle (operator overloading)
ostream& operator<<(ostream& out, const Vehicle& v) {
    v.displayInfo();
    out << "Status: " << (v.getAvailable() ? "Available" : "Rented") << endl;
    return out;
}

// R-9: comparison used by sort(): cheaper vehicle first
bool byRate(Vehicle* a, Vehicle* b) {
    return a->getRatePerHour() < b->getRatePerHour();
}

// R-4: reads a whole number. Asks again if the user types letters
int readNumber() {
    int n;
    while (!(cin >> n)) {
        if (cin.eof()) {
            throw runtime_error("Input ended");
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    cin.ignore(1000, '\n');
    return n;
}

// R-4: prints the label and reads a full line (spaces allowed)
string readLine(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

// R-4: makes car, CAR and cAr all become Car
string fixCase(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        s[i] = tolower(s[i]);
    }
    if (!s.empty()) {
        s[0] = toupper(s[0]);
    }
    return s;
}

// R-4: true only if s has exactly "length" characters and all are digits
bool isDigits(string s, int length) {
    if ((int)s.size() != length) {
        return false;
    }
    for (size_t i = 0; i < s.size(); i++) {
        if (!isdigit(s[i])) {
            return false;
        }
    }
    return true;
}

// R-4: true if the user types y or Y
bool askYesNo(string label) {
    string s = readLine(label);
    return (s == "y" || s == "Y");
}

// R-15: writes rates.txt, one line per type: Type Rate
void saveRates() {
    ofstream file("rates.txt");
    if (!file) {
        throw runtime_error("Cannot open rates.txt");
    }
    for (map<string, double>::iterator it = rates.begin(); it != rates.end(); ++it) {
        file << it->first << " " << it->second << endl;
    }
}

// R-15: reads rates.txt. If it does not exist, it starts with the normal rates
void loadRates() {
    ifstream file("rates.txt");
    if (!file) {
        rates["Bike"] = 200;
        rates["Car"] = 500;
        rates["Rickshaw"] = 300;
        rates["Van"] = 800;
        rates["Loader"] = 900;
        rates["Pickup"] = 1001;
        saveRates();
        return;
    }
    string type;
    double rate;
    while (file >> type >> rate) {
        rates[type] = rate;
    }
}

// R-15: rate of a type, or 0 if the type is not known
double getRate(string type) {
    map<string, double>::iterator it = rates.find(type);
    if (it == rates.end()) {
        return 0;
    }
    return it->second;
}

// R-15: admin changes the hourly rate of one type
void updateRate() {
    cout << "Current rates:" << endl;
    for (map<string, double>::iterator it = rates.begin(); it != rates.end(); ++it) {
        cout << it->first << ": Rs " << it->second << " per hour" << endl;
    }
    string type = fixCase(readLine("Type to change: "));
    if (getRate(type) == 0) {
        throw runtime_error("Invalid type");
    }
    cout << "New rate per hour: ";
    int newRate = readNumber();
    if (newRate <= 0) {
        throw runtime_error("Rate must be more than 0");
    }
    if (!askYesNo("Change " + type + " to Rs " + to_string(newRate) + "? (y/n): ")) {
        cout << "Cancelled" << endl;
        return;
    }
    rates[type] = newRate;
    for (size_t i = 0; i < vehicles.size(); i++) {
        if (vehicles[i]->getType() == type) {
            vehicles[i]->setRatePerHour(newRate);
        }
    }
    saveRates();
    cout << "Rate updated. New bookings use it. Running bookings keep their old rate." << endl;
}

// R-2: makes the right vehicle for a type name and adds it to the list
void createVehicle(string type, string name, int capacity) {
    double rate = getRate(type);
    if (rate <= 0) {
        throw runtime_error("Invalid type");
    }
    Vehicle* v = nullptr;
    if (type == "Bike") v = new Bike(name, rate);
    else if (type == "Car") v = new Car(name, rate);
    else if (type == "Rickshaw") v = new Rickshaw(name, rate);
    else if (type == "Van") v = new Van(name, rate);
    else if (type == "Loader") v = new Loader(name, rate, capacity);
    else if (type == "Pickup") v = new Pickup(name, rate, capacity);
    else throw runtime_error("Invalid type");
    vehicles.push_back(v);
}

// R-2: writes vehicles.txt, one line per vehicle: Type Status Capacity Name
void saveVehicles() {
    ofstream file("vehicles.txt");
    if (!file) {
        throw runtime_error("Cannot open vehicles.txt");
    }
    for (size_t i = 0; i < vehicles.size(); i++) {
        file << vehicles[i]->getType() << " "
             << (vehicles[i]->getAvailable() ? 1 : 0) << " "
             << vehicles[i]->getCapacity() << " "
             << vehicles[i]->getName() << endl;
    }
}

// R-2: reads vehicles.txt and makes the vehicles again
void loadVehicles() {
    ifstream file("vehicles.txt");
    if (!file) {
        return;
    }
    string type, name;
    int status, capacity;
    while (file >> type >> status >> capacity) {
        file >> ws;
        getline(file, name);
        try {
            createVehicle(type, name, capacity);
            vehicles.back()->setAvailable(status == 1);
        } catch (const exception& e) {
            cout << "Skipped a line in vehicles.txt: " << e.what() << endl;
        }
    }
}

// R-3: index of the vehicle with this name, or -1
int findVehicle(string name) {
    for (size_t i = 0; i < vehicles.size(); i++) {
        if (vehicles[i]->getName() == name) {
            return i;
        }
    }
    return -1;
}

// R-3: true if a vehicle with this name already exists
bool nameExists(string name) {
    return findVehicle(name) != -1;
}

// R-3: marks a vehicle available or rented. False if not found or already the same
bool setStatus(string name, bool available) {
    int i = findVehicle(name);
    if (i == -1) {
        return false;
    }
    if (vehicles[i]->getAvailable() == available) {
        return false;
    }
    vehicles[i]->setAvailable(available);
    saveVehicles();
    return true;
}

// R-6: admin adds a vehicle
void addVehicle() {
    string type = fixCase(readLine("Type (Bike, Car, Rickshaw, Van, Loader, Pickup): "));
    string name = readLine("Name: ");
    if (name.empty()) {
        cout << "Name cannot be empty" << endl;
        return;
    }
    if (nameExists(name)) {
        cout << "Name already exists" << endl;
        return;
    }
    int capacity = 0;
    if (type == "Loader" || type == "Pickup") {
        cout << "Capacity in kg: ";
        capacity = readNumber();
        if (capacity <= 0) {
            throw runtime_error("Capacity must be more than 0");
        }
    }
    createVehicle(type, name, capacity);
    saveVehicles();
    cout << "Added. Rate: Rs " << getRate(type) << " per hour" << endl;
}

// R-7: admin changes the name of a vehicle
void updateVehicle() {
    string oldName = readLine("Old name: ");
    int i = findVehicle(oldName);
    if (i == -1) {
        cout << "Not found" << endl;
        return;
    }
    string newName = readLine("New name: ");
    if (newName.empty()) {
        cout << "Name cannot be empty" << endl;
        return;
    }
    if (nameExists(newName)) {
        cout << "Name already exists" << endl;
        return;
    }
    vehicles[i]->setName(newName);
    saveVehicles();
    cout << "Updated" << endl;
}

// R-8: admin deletes a vehicle after confirming
void deleteVehicle() {
    string name = readLine("Name to delete: ");
    int i = findVehicle(name);
    if (i == -1) {
        cout << "Not found" << endl;
        return;
    }
    if (!vehicles[i]->getAvailable()) {
        cout << "Vehicle is rented and cannot be deleted" << endl;
        return;
    }
    if (!askYesNo("Delete this vehicle? (y/n): ")) {
        cout << "Cancelled" << endl;
        return;
    }
    delete vehicles[i];
    vehicles.erase(vehicles.begin() + i);
    saveVehicles();
    cout << "Deleted" << endl;
}

// R-9: shows vehicles of one type ("All" for every type)
void showVehicles(string type, bool onlyAvailable) {
    bool printed = false;
    for (size_t i = 0; i < vehicles.size(); i++) {
        if (type != "All" && vehicles[i]->getType() != type) {
            continue;
        }
        if (onlyAvailable && !vehicles[i]->getAvailable()) {
            continue;
        }
        cout << *vehicles[i] << endl;
        printed = true;
    }
    if (!printed) {
        cout << "No vehicles found" << endl;
    }
}

// R-9: same name, no parameters: shows everything (function overloading)
void showVehicles() {
    showVehicles("All", false);
}

// R-9: how many vehicles of this type are free
int countAvailable(string type) {
    int count = 0;
    for (size_t i = 0; i < vehicles.size(); i++) {
        if (type != "All" && vehicles[i]->getType() != type) {
            continue;
        }
        if (vehicles[i]->getAvailable()) {
            count++;
        }
    }
    return count;
}

// R-9: shows all vehicles, cheapest first (STL sort and iterator)
void showVehiclesSorted() {
    if (vehicles.empty()) {
        cout << "No vehicles found" << endl;
        return;
    }
    vector<Vehicle*> sortedList = vehicles;
    sort(sortedList.begin(), sortedList.end(), byRate);
    for (vector<Vehicle*>::iterator it = sortedList.begin(); it != sortedList.end(); ++it) {
        cout << **it << endl;
    }
}

// R-10: writes accounts.txt: I amount for income, C amount for cost
void saveAccounts() {
    ofstream file("accounts.txt");
    if (!file) {
        throw runtime_error("Cannot open accounts.txt");
    }
    for (size_t i = 0; i < incomes.size(); i++) {
        file << "I " << incomes[i] << endl;
    }
    for (size_t i = 0; i < costs.size(); i++) {
        file << "C " << costs[i] << endl;
    }
}

// R-10: reads accounts.txt
void loadAccounts() {
    ifstream file("accounts.txt");
    if (!file) {
        return;
    }
    char kind;
    double amount;
    while (file >> kind >> amount) {
        if (kind == 'I') incomes.push_back(amount);
        else if (kind == 'C') costs.push_back(amount);
    }
}

// R-10: records money that came in (called by Hamza when a vehicle is returned)
void addIncome(double amount) {
    incomes.push_back(amount);
    saveAccounts();
}

// R-10: records money that went out
void addCost(double amount) {
    costs.push_back(amount);
    saveAccounts();
}

// R-10: admin types a cost
void enterCost() {
    cout << "Cost amount: ";
    int amount = readNumber();
    if (amount <= 0) {
        throw runtime_error("Cost must be more than 0");
    }
    addCost(amount);
    cout << "Cost saved" << endl;
}

// R-10: shows total income, total cost and profit or loss
void profitLoss() {
    double totalIncome = 0;
    double totalCost = 0;
    for (size_t i = 0; i < incomes.size(); i++) {
        totalIncome += incomes[i];
    }
    for (size_t i = 0; i < costs.size(); i++) {
        totalCost += costs[i];
    }
    cout << "Total income: Rs " << totalIncome << endl;
    cout << "Total cost: Rs " << totalCost << endl;
    if (totalIncome >= totalCost) {
        cout << "Profit: Rs " << totalIncome - totalCost << endl;
    } else {
        cout << "Loss: Rs " << totalCost - totalIncome << endl;
    }
}

// R-12: insurance is 10 percent of the vehicle fee
double calculateInsurance(double fee) {
    return fee * 0.10;
}

// R-12: security fee is 4 x hourly rate (given back at return)
double getSecurityFee(double rate) {
    return rate * 4;
}

// R-14: deletes everything made with new, so there are no memory leaks
void freeAll() {
    for (size_t i = 0; i < vehicles.size(); i++) delete vehicles[i];
    for (size_t i = 0; i < users.size(); i++) delete users[i];
    for (size_t i = 0; i < bookings.size(); i++) delete bookings[i];
    vehicles.clear();
    users.clear();
    bookings.clear();
}

// R-5: asks for the admin id and password
void adminLogin() {
    string id = readLine("Admin id: ");
    string pass = readLine("Password: ");
    if (id == admin.getId() && admin.checkPassword(pass)) {
        adminMenu();
    } else {
        cout << "Wrong id or password" << endl;
    }
}

// R-5: admin menu. Any error thrown inside is caught and printed
void adminMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- Admin Menu ---" << endl;
        cout << "1 Add vehicle" << endl;
        cout << "2 Update vehicle" << endl;
        cout << "3 Delete vehicle" << endl;
        cout << "4 Show all vehicles" << endl;
        cout << "5 Show available vehicles" << endl;
        cout << "6 Profit and loss" << endl;
        cout << "7 Customers" << endl;
        cout << "8 Feedbacks (OPTIONAL)" << endl;
        cout << "9 Enter a cost" << endl;
        cout << "10 Update rate" << endl;
        cout << "11 Show vehicles sorted by rate" << endl;
        cout << "0 Back" << endl;
        cout << "Choice: ";
        choice = readNumber();
        try {
            if (choice == 1) addVehicle();
            else if (choice == 2) updateVehicle();
            else if (choice == 3) deleteVehicle();
            else if (choice == 4) showVehicles();
            else if (choice == 5) showVehicles("All", true);
            else if (choice == 6) profitLoss();
            else if (choice == 7) viewCustomers();
            else if (choice == 8) showFeedbacks();      // OPTIONAL: Muneeb
            else if (choice == 9) enterCost();
            else if (choice == 10) updateRate();
            else if (choice == 11) showVehiclesSorted();
            else if (choice != 0) cout << "Wrong choice" << endl;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}

// ==========================================
// HAMZA'S FUNCTIONS (STUBS: Hamza replaces each body)
// ==========================================
void mainMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n1 Admin login\n0 Exit\nChoice: ";
        choice = readNumber();
        if (choice == 1) adminLogin();
    }
}
void userMenu(int userId) {}
void loadUsers() {}
void saveUsers() {}
void registerUser() {}
int loginUser() { return -1; }
void loadBookings() {}
void saveBookings() {}
Booking* findBooking(int id) { return nullptr; }
void rentVehicle(int userId) {}
void showShortage(string type) {}
double calculateBill(Booking* b) { return 0; }
void printReceipt(Booking* b) {}
void returnVehicle(int userId) {}
void cancelBooking(int userId) {}
void viewCustomers() { cout << "Customers: Hamza's part (H-10)" << endl; }
double calculatePenalty(Booking* b, int lateHours, double damage, bool lost) { return 0; }

// ==========================================
// MUNEEB'S FUNCTIONS (STUBS: Muneeb replaces each body)
// ==========================================
void preBook(int userId) {}
void loadPreBookings() {}
void savePreBookings() {}
void addDriver(int userId) {}
void giveFeedback(int userId) {}
void loadFeedbacks() {}
void saveFeedbacks() {}
void showFeedbacks() { cout << "Feedbacks: Muneeb's part (M-3)" << endl; }
void checkReminders(int userId) {}

// ==========================================
// MAIN FUNCTION (Hamza H-1)
// ==========================================
int main() {
    loadRates();
    loadVehicles();
    loadUsers();
    loadBookings();
    loadAccounts();
    loadPreBookings();
    loadFeedbacks();
    try {
        mainMenu();
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    freeAll();
    return 0;
}