#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <string>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <ctime>
#include <cctype>
#include <cmath>

using namespace std;

// ==========================================
// FUNCTION LIST (THE CONTRACT - DO NOT CHANGE)
// ==========================================
class Vehicle; class User; class Booking; class PreBooking; class Feedback;
class Observer; template<class T> class Array;

// Rehan
bool createVehicle(string type, string name);
void loadVehicles();   void saveVehicles();
int findVehicle(string name);   bool nameExists(string name);
bool setStatus(string name, bool available);
int readNumber();   string readLine(string label);
bool isDigits(string s, int length);   bool askYesNo(string label);
void adminLogin();   void adminMenu();
void addVehicle();   void updateVehicle();   void deleteVehicle();
void showVehicles(string type, bool onlyAvailable);   int countAvailable(string type);
void loadAccounts();   void saveAccounts();
void addIncome(double amount);   void addCost(double amount);
void enterCost();   void profitLoss();   void viewCustomers();
double calculateInsurance(double fee);   double getSecurityFee(double rate);
void cancelBooking(int userId);

// Hamza
void mainMenu();   void userMenu(int userId);
void loadUsers();   void saveUsers();   void registerUser();   int loginUser();
void loadBookings();   void saveBookings();   Booking* findBooking(int id);
void rentVehicle(int userId);   void showShortage(string type);
double calculateBill(Booking* b);   void printReceipt(Booking* b);
void returnVehicle(int userId);
double calculatePenalty(Booking* b, int lateHours, double damage, bool lost);

// Muneeb (optional)
void preBook(int userId);   void loadPreBookings();   void savePreBookings();
void addDriver(int userId);
void giveFeedback(int userId);   void loadFeedbacks();   void saveFeedbacks();   void showFeedbacks();
void checkReminders(int userId);

// ==========================================
// CLASSES SECTION
// ==========================================
// Rehan: Vehicle and 6 child classes (R-1)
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
    virtual void setCapacity(int c) {}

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
    void setCapacity(int c) override { capacityKg = c; }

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
<<<<<<< HEAD
// Hamza: User (H-2) and Booking (H-4)
 class Person{
    protected:
        string name;
        string phone; 
    public:
        Person(string n, string p) : name(n), phone(p) {}
        string getName() const { return name; }
        string getPhone() const { return phone; }
        virtual ~Person() {}         
};
   class Loginable{
    protected:
        string password;
    public:
        Loginable(string pw) : password(pw){}
        bool checkPassword(string pw) const {return password == pw;}
        string getPassword() const {return password;}
        virtual ~Loginable(){}
   };
   
   class User : public Person ,public Loginable{
   		int id;
   		string cnic;
   	public:
   		User(int i,string n,string p,string c,string pw):Person(n,p),Loginable(pw),id(i),cnic(c){}
      int getId() const {return id;}
	  string getCnic() const {return cnic;}  
   
   };
   class Booking {
    int id;
    int userId;
    string vehicleName;
    string vehicleType;
    double ratePerHour;
    int hours;
    bool returned;
    time_t startTime;
    time_t endTime;

public:
    Booking(int bid, int uid, string vName, string vType, double rate, int hrs, bool ret = false)
        : id(bid), userId(uid), vehicleName(vName), vehicleType(vType),
          ratePerHour(rate), hours(hrs), returned(ret),
          startTime(0), endTime(static_cast<time_t>(hrs) * 3600) {}

    int getId() const { return id; }
    int getUserId() const { return userId; }
    string getVehicleName() const { return vehicleName; }
    string getVehicleType() const { return vehicleType; }
    double getRatePerHour() const { return ratePerHour; }
    int getHours() const { return hours; }
    bool getReturned() const { return returned; }
    time_t getStartTime() const { return startTime; }
    time_t getEndTime() const { return endTime; }

    void setReturned(bool r) { returned = r; }
    void setTimes(time_t s, time_t e) {
        startTime = s;
        endTime = e;
    }
};
// Muneeb: PreBooking (M-1) and Feedback (M-3) 
// Classes 
class PreBooking {
    public:
=======

// Hamza: User (H-2) and Booking (H-4)

// Muneeb: Array (M-5), PreBooking (M-1), Feedback (M-3), Observer (M-4)
template <class T>
class Array {
private:
    T* data;
    int count;
    int capacity;

public:
    Array() {
        capacity = 4;
        count = 0;
        data = new T[capacity];
    }

    ~Array() {
        delete[] data;
    }

    Array(const Array& other) {
        capacity = other.capacity;
        count = other.count;
        data = new T[capacity];
        for (int i = 0; i < count; i++) {
            data[i] = other.data[i];
        }
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            count = other.count;
            data = new T[capacity];
            for (int i = 0; i < count; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    void add(T item) {
        if (count == capacity) {
            capacity *= 2;
            T* newData = new T[capacity];
            for (int i = 0; i < count; i++) {
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
        }
        data[count++] = item;
    }

    int size() const {
        return count;
    }

    T& operator[](int i) {
        if (i < 0 || i >= count) {
            throw runtime_error("Index out of range");
        }
        return data[i];
    }
};

class PreBooking {
public:
>>>>>>> origin/muneeb-updated-features
    int id;
    int userId;
    string vehicleName;
    time_t startTime;
    time_t endTime;
<<<<<<< HEAD
     PreBooking(int id, int userId, const string& vehicleName,
=======

    PreBooking(int id, int userId, const string& vehicleName,
>>>>>>> origin/muneeb-updated-features
               time_t startTime, time_t endTime)
        : id(id), userId(userId), vehicleName(vehicleName),
          startTime(startTime), endTime(endTime) {}
};

class Feedback {
<<<<<<< HEAD
    public:
=======
public:
>>>>>>> origin/muneeb-updated-features
    int bookingId;
    int rating;
    string comment;

<<<<<<< HEAD

    Feedback(int bookingId, int rating,  const  string& comment)
        : bookingId(bookingId), rating(rating), comment(comment) {}

};




=======
    Feedback(int bookingId, int rating, const string& comment)
        : bookingId(bookingId), rating(rating), comment(comment) {}
};

class Observer {
public:
    virtual void update(Booking* b, int minutesLeft) = 0;
    virtual ~Observer() {}
};

class ReminderObserver : public Observer {
public:
    void update(Booking* b, int minutesLeft) override {
        if (minutesLeft < 0) {
            cout << "[REMINDER] Booking #" << b->getId()
                 << " (" << b->getVehicleName() << ") is OVERDUE by "
                 << (-minutesLeft) << " minutes!\n";
        } else {
            cout << "[REMINDER] Booking #" << b->getId()
                 << " (" << b->getVehicleName() << ") ends in "
                 << minutesLeft << " minutes.\n";
        }
    }
};
>>>>>>> origin/muneeb-updated-features

// ==========================================
// GLOBAL LISTS
// ==========================================
vector<Vehicle*> vehicles;
vector<User*> users;
vector<Booking*> bookings;
vector<double> incomes;
vector<double> costs;
<<<<<<< HEAD
vector<PreBooking*> prebookings;
vector<Feedback*> feedbacks;
=======
list<PreBooking*> prebookings;
Array<Feedback*> feedbacks;
>>>>>>> origin/muneeb-updated-features
map<string, double> rates;
Admin admin;

// ==========================================
// REHAN'S FUNCTIONS
// ==========================================
// extra functions of Rehan (not in the contract list above)
void loadRates();   void saveRates();   double getRate(string type);   void updateRate();
string fixCase(string s);   void showVehicles();   void showVehiclesSorted();   void freeAll();
<<<<<<< HEAD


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

// R-2: makes the right vehicle for a type name and adds it to the list. Returns false if the type is wrong
bool createVehicle(string type, string name) {
    double rate = getRate(type);
    if (rate <= 0) {
        return false;
    }
    Vehicle* v = nullptr;
    if (type == "Bike") v = new Bike(name, rate);
    else if (type == "Car") v = new Car(name, rate);
    else if (type == "Rickshaw") v = new Rickshaw(name, rate);
    else if (type == "Van") v = new Van(name, rate);
    else if (type == "Loader") v = new Loader(name, rate, 1000);
    else if (type == "Pickup") v = new Pickup(name, rate, 1000);
    else return false;
    vehicles.push_back(v);
    return true;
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
    loadRates();   // rates must be loaded before vehicles
    ifstream file("vehicles.txt");
    if (!file) {
        return;
    }
    string type, name;
    int status, capacity;
    while (file >> type >> status >> capacity) {
        file >> ws;
        getline(file, name);
        if (createVehicle(type, name)) {
            vehicles.back()->setCapacity(capacity);
            vehicles.back()->setAvailable(status == 1);
        } else {
            cout << "Skipped a line in vehicles.txt: wrong type " << type << endl;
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
    if (!createVehicle(type, name)) {
        cout << "Invalid type" << endl;
        return;
    }
    if (capacity > 0) {
        vehicles.back()->setCapacity(capacity);
    }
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

=======
>>>>>>> origin/muneeb-updated-features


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

// R-2: makes the right vehicle for a type name and adds it to the list. Returns false if the type is wrong
bool createVehicle(string type, string name) {
    double rate = getRate(type);
    if (rate <= 0) {
        return false;
    }
    Vehicle* v = nullptr;
    if (type == "Bike") v = new Bike(name, rate);
    else if (type == "Car") v = new Car(name, rate);
    else if (type == "Rickshaw") v = new Rickshaw(name, rate);
    else if (type == "Van") v = new Van(name, rate);
    else if (type == "Loader") v = new Loader(name, rate, 1000);
    else if (type == "Pickup") v = new Pickup(name, rate, 1000);
    else return false;
    vehicles.push_back(v);
    return true;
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
    loadRates();   // rates must be loaded before vehicles
    ifstream file("vehicles.txt");
    if (!file) {
        return;
    }
    string type, name;
    int status, capacity;
    while (file >> type >> status >> capacity) {
        file >> ws;
        getline(file, name);
        if (createVehicle(type, name)) {
            vehicles.back()->setCapacity(capacity);
            vehicles.back()->setAvailable(status == 1);
        } else {
            cout << "Skipped a line in vehicles.txt: wrong type " << type << endl;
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
    if (!createVehicle(type, name)) {
        cout << "Invalid type" << endl;
        return;
    }
    if (capacity > 0) {
        vehicles.back()->setCapacity(capacity);
    }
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
// HAMZA'S FUNCTIONS
// ==========================================
void saveUsers() {
    ofstream file("users.txt");
    if (!file) throw runtime_error("Cannot open users.txt");
    for (size_t i = 0; i < users.size(); i++) {
        file << users[i]->getId() << '|' << users[i]->getName() << '|'
             << users[i]->getPhone() << '|' << users[i]->getCnic() << '|'
             << users[i]->getPassword() << '\n';
    }
}

void loadUsers() {
    ifstream file("users.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, phone, cnic, pass;
        if (!getline(ss, idStr, '|') || !getline(ss, name, '|') ||
            !getline(ss, phone, '|') || !getline(ss, cnic, '|') ||
            !getline(ss, pass)) continue;
        try {
            users.push_back(new User(stoi(idStr), name, phone, cnic, pass));
        } catch (...) {
            continue;
        }
    }
}

// readLine is a helper function made by Rehan
void registerUser() {
    string name = readLine("Full name: ");
    string phone = readLine("Phone(11 digits): ");
    if (!isDigits(phone, 11)) {
        cout << "Invalid phone number.\n";
        return;
    }
    string cnic = readLine("CNIC(13 digits ,no dashes):");
    if (!isDigits(cnic, 13)) {
        cout << "Invalid CNIC.\n";
        return;
    }
    string pass = readLine("Create password: ");
    int newId = (int)users.size() + 1;
    users.push_back(new User(newId, name, phone, cnic, pass));
    saveUsers();
    cout << "Registered! Your User ID is:" << newId << endl;
}

// readNumber() is a helper function made by Rehan
int loginUser() {
    cout << "User ID: ";
    int id = readNumber();
    string pass = readLine("Password: ");
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->getId() == id && users[i]->checkPassword(pass)) {
            return id;
        }
    }
    cout << "Wrong User id or password.\n";
    return -1;
}
// ---- Hamza (H-4): Booking File Handling & Search ----
void saveBookings() {
    ofstream file("bookings.txt");
    if (!file) throw runtime_error("Cannot open bookings.txt");
    for (size_t i = 0; i < bookings.size(); i++) {
        file << bookings[i]->getId() << '|'
             << bookings[i]->getUserId() << '|'
             << bookings[i]->getVehicleName() << '|'
             << bookings[i]->getVehicleType() << '|'
             << bookings[i]->getRatePerHour() << '|'
             << bookings[i]->getHours() << '|'
             << (bookings[i]->getReturned() ? 1 : 0) << '\n';
    }
}

void loadBookings() {
    ifstream file("bookings.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, uidStr, vName, vType, rateStr, hrsStr, retStr;
        if (!getline(ss, idStr, '|') || !getline(ss, uidStr, '|') ||
            !getline(ss, vName, '|') || !getline(ss, vType, '|') ||
            !getline(ss, rateStr, '|') || !getline(ss, hrsStr, '|') ||
            !getline(ss, retStr)) continue;
        try {
            bookings.push_back(new Booking(
                stoi(idStr), stoi(uidStr), vName, vType,
                stod(rateStr), stoi(hrsStr), (stoi(retStr) == 1)
            ));
        } catch (...) {
            continue;
        }
    }
}

Booking* findBooking(int id) {
    for (size_t i = 0; i < bookings.size(); i++) {
        if (bookings[i]->getId() == id) {
            return bookings[i];
        }
    }
    return nullptr;
}

void showShortage(string type) {
    if (countAvailable(type) == 0) {
        cout << "Sorry, no " << type << " available right now.\n";
    }
}
// ---- Hamza (H-5): Billing, Rent & Return ----
double calculateBill(Booking* b) {
    double baseFee = b->getRatePerHour() * b->getHours();
    double insurance = calculateInsurance(baseFee);
    return baseFee + insurance;
}

double calculatePenalty(Booking* b, int lateHours, double damage, bool lost) {
    double penalty = 0;
    if (lateHours > 0) {
        penalty += lateHours * (b->getRatePerHour() * 1.5);
    }
    if (damage > 0) {
        penalty += damage;
    }
    if (lost) {
        penalty += b->getRatePerHour() * 50;
    }
    return penalty;
}

void printReceipt(Booking* b) {
    double baseFee = b->getRatePerHour() * b->getHours();
    double insurance = calculateInsurance(baseFee);
    double security = getSecurityFee(b->getRatePerHour());
    cout << "\n----- RECEIPT -----" << endl;
    cout << "Booking ID: " << b->getId() << endl;
    cout << "Vehicle: " << b->getVehicleName() << " (" << b->getVehicleType() << ")" << endl;
    cout << "Hours: " << b->getHours() << " @ Rs " << b->getRatePerHour() << "/hr" << endl;
    cout << "Base Fee: Rs " << baseFee << endl;
    cout << "Insurance (10%): Rs " << insurance << endl;
    cout << "Security Deposit (refundable): Rs " << security << endl;
    cout << "Total Payable Now: Rs " << (baseFee + insurance + security) << endl;
    cout << "-------------------\n" << endl;
}

void rentVehicle(int userId) {
    string type = fixCase(readLine("Type (Bike, Car, Rickshaw, Van, Loader, Pickup): "));
    if (countAvailable(type) == 0) {
        showShortage(type);
        return;
    }
    showVehicles(type, true);
    string name = readLine("Enter exact vehicle name to rent: ");
    int idx = findVehicle(name);
    if (idx == -1 || vehicles[idx]->getType() != type || !vehicles[idx]->getAvailable()) {
        cout << "Vehicle not available.\n";
        return;
    }
    cout << "How many hours? ";
    int hours = readNumber();
    if (hours <= 0) {
        cout << "Hours must be more than 0.\n";
        return;
    }
    int newId = (int)bookings.size() + 1;
    Booking* b = new Booking(newId, userId, name, type, vehicles[idx]->getRatePerHour(), hours, false);
    bookings.push_back(b);
    setStatus(name, false);
    saveBookings();
    printReceipt(b);
}

void returnVehicle(int userId) {
    cout << "Enter Booking ID to return: ";
    int id = readNumber();
    Booking* b = findBooking(id);
    if (!b || b->getUserId() != userId || b->getReturned()) {
        cout << "Active booking not found.\n";
        return;
    }
    cout << "Late hours (0 if on time): ";
    int lateHours = readNumber();
    cout << "Damage cost (0 if none): ";
    int damage = readNumber();
    bool lost = askYesNo("Is the vehicle lost? (y/n): ");

    double bill = calculateBill(b);
    double penalty = calculatePenalty(b, lateHours, damage, lost);
    double security = getSecurityFee(b->getRatePerHour());
    double finalTotal = bill + penalty;

    b->setReturned(true);
    if (!lost) {
        setStatus(b->getVehicleName(), true);
    }
    saveBookings();
    addIncome(finalTotal);

    cout << "\n----- RETURN SUMMARY -----" << endl;
    cout << "Rental + Insurance: Rs " << bill << endl;
    cout << "Penalty: Rs " << penalty << endl;
    cout << "Security Refund: Rs " << security << endl;
    cout << "Final Income Recorded: Rs " << finalTotal << endl;
    cout << "--------------------------\n" << endl;
}

// ---- Hamza (H-1): User & Main Menus ----
void userMenu(int userId) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- User Menu ---" << endl;
        cout << "1 Show available vehicles" << endl;
        cout << "2 Rent a vehicle" << endl;
        cout << "3 Return a vehicle" << endl;
        cout << "4 Pre-book a vehicle" << endl;
        cout << "5 Give feedback" << endl;
        cout << "0 Logout" << endl;
        cout << "Choice: ";
        choice = readNumber();
        if (choice == 1) showVehicles("All", true);
        else if (choice == 2) rentVehicle(userId);
        else if (choice == 3) returnVehicle(userId);
        else if (choice == 4) preBook(userId);
        else if (choice == 5) giveFeedback(userId);
        else if (choice != 0) cout << "Wrong choice.\n";
    }
}

void mainMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== VEHICLE RENTAL SYSTEM ===" << endl;
        cout << "1 Register" << endl;
        cout << "2 User Login" << endl;
        cout << "3 Admin Login" << endl;
        cout << "0 Exit" << endl;
        cout << "Choice: ";
        choice = readNumber();
        if (choice == 1) registerUser();
        else if (choice == 2) {
            int uid = loginUser();
            if (uid != -1) userMenu(uid);
        }
        else if (choice == 3) adminLogin();
        else if (choice == 0) cout << "Goodbye!\n";
        else cout << "Wrong choice.\n";
    }
}

// ==========================================
// MUNEEB'S FUNCTIONS
// ==========================================

<<<<<<< HEAD
// -------Pre-Booking  (M1)--------
void savePreBookings() {
    ofstream f("prebookings.txt");
    for (PreBooking* p : prebookings) {
=======
// M-1: Pre-Booking (STL list)
void savePreBookings() {
    ofstream f("prebookings.txt");
    if (!f) {
        throw runtime_error("Cannot open prebookings.txt");
    }
    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        PreBooking* p = *it;
>>>>>>> origin/muneeb-updated-features
        f << p->id << '|'
          << p->userId << '|'
          << p->vehicleName << '|'
          << (long long)p->startTime << '|'
          << (long long)p->endTime << '\n';
    }
<<<<<<< HEAD
=======
    f.close();
}

void loadPreBookings() {
    ifstream f("prebookings.txt");
    if (!f) {
        return;
    }
    string line;
    prebookings.clear();

    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, uid, name, st, en;

        if (!getline(ss, id, '|')   ||
            !getline(ss, uid, '|')  ||
            !getline(ss, name, '|') ||
            !getline(ss, st, '|')   ||
            !getline(ss, en, '|')) {
            continue;
        }

        try {
            prebookings.push_back(new PreBooking(
                stoi(id),
                stoi(uid),
                name,
                (time_t)stoll(st),
                (time_t)stoll(en)
            ));
        } catch (...) {
            continue;
        }
    }
    f.close();
}

void preBook(int userId) {
    string name = readLine("Vehicle name: ");
    if (findVehicle(name) == -1) {
        cout << "No such vehicle.\n";
        return;
    }

    cout << "Starts how many hours from now? ";
    int startHours = readNumber();
    cout << "How many hours needed? ";
    int hours = readNumber();

    if (startHours < 0 || hours <= 0) {
        cout << "Invalid hours.\n";
        return;
    }

    time_t start = time(0) + (time_t)startHours * 3600;
    time_t end   = start + (time_t)hours * 3600;

    for (size_t i = 0; i < bookings.size(); i++) {
        Booking* b = bookings[i];
        if (!b->getReturned() &&
            b->getVehicleName() == name &&
            start < b->getEndTime() &&
            end   > b->getStartTime()) {
            cout << "Vehicle is already booked at that time.\n";
            return;
        }
    }

    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        PreBooking* p = *it;
        if (p->vehicleName == name &&
            start < p->endTime &&
            end   > p->startTime) {
            cout << "Vehicle is already pre-booked at that time.\n";
            return;
        }
    }

    PreBooking* pb = new PreBooking((int)prebookings.size() + 1,
                                    userId, name, start, end);
    prebookings.push_back(pb);
    savePreBookings();

    string startStr = ctime(&start);
    string endStr   = ctime(&end);
    if (!startStr.empty()) startStr.pop_back();
    if (!endStr.empty()) endStr.pop_back();

    cout << "Pre-booking id " << pb->id << " confirmed.\n";
    cout << "From: " << startStr << "\n";
    cout << "To:   " << endStr   << endl;
}

// M-2: Driver Option
void addDriver(int userId) {
    cout << "Booking id: ";
    int id = readNumber();

    Booking* b = findBooking(id);
    if (!b || b->getUserId() != userId) {
        cout << "Booking not found.\n";
        return;
    }
    if (b->getReturned()) {
        cout << "Cannot add a driver to a returned booking.\n";
        return;
    }
    if (b->getWithDriver()) {
        cout << "Driver is already added to this booking.\n";
        return;
    }

    b->setWithDriver(true);
    saveBookings();
    double newTotal = calculateBill(b);
    cout << "Driver added (Rs 200/hour). New total bill: Rs " << newTotal << endl;
}

// M-3: Feedback (Array Template)
void saveFeedbacks() {
    ofstream f("feedbacks.txt");
    if (!f) {
        throw runtime_error("Cannot open feedbacks.txt");
    }
    for (int i = 0; i < feedbacks.size(); i++) {
        Feedback* fb = feedbacks[i];
        f << fb->bookingId << '|'
          << fb->rating    << '|'
          << fb->comment   << '\n';
    }
    f.close();
}

void loadFeedbacks() {
    ifstream f("feedbacks.txt");
    if (!f) {
        return;
    }
    string line;

    while (getline(f, line)) {
        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;

        size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;

        try {
            int id     = stoi(line.substr(0, p1));
            int rating = stoi(line.substr(p1 + 1, p2 - p1 - 1));
            feedbacks.add(new Feedback(id, rating, line.substr(p2 + 1)));
        } catch (...) {
            continue;
        }
    }
    f.close();
}

void giveFeedback(int userId) {
    cout << "Booking id: ";
    int id = readNumber();

    Booking* b = findBooking(id);
    if (!b || b->getUserId() != userId) {
        cout << "Booking not found.\n";
        return;
    }

    if (!b->getReturned()) {
        cout << "You can give feedback only after returning the vehicle.\n";
        return;
    }

    for (int i = 0; i < feedbacks.size(); i++) {
        if (feedbacks[i]->bookingId == id) {
            cout << "Feedback already given for this booking.\n";
            return;
        }
    }

    int rating = 0;
    while (true) {
        cout << "Rating (1 to 5): ";
        rating = readNumber();
        if (rating >= 1 && rating <= 5) break;
        cout << "Rating must be from 1 to 5.\n";
    }

    string comment = readLine("Comment: ");

    feedbacks.add(new Feedback(id, rating, comment));
    saveFeedbacks();
    cout << "Thank you for your feedback.\n";
}

void showFeedbacks() {
    if (feedbacks.size() == 0) {
        cout << "No feedback\n";
        return;
    }
    for (int i = 0; i < feedbacks.size(); i++) {
        Feedback* f = feedbacks[i];
        cout << "Booking " << f->bookingId
             << " | Rating " << f->rating << "/5"
             << " | " << f->comment << '\n';
    }
}

// M-4: Reminders (Observer Pattern)
void checkReminders(int userId) {
    Observer* observer = new ReminderObserver();
    time_t now = time(0);
    int reminderCount = 0;

    for (size_t i = 0; i < bookings.size(); i++) {
        Booking* b = bookings[i];
        if (b->getUserId() == userId && !b->getReturned()) {
            double secondsLeft = difftime(b->getEndTime(), now);
            if (secondsLeft <= 3600) {
                int minutesLeft = static_cast<int>(secondsLeft / 60);
                observer->update(b, minutesLeft);
                reminderCount++;
            }
        }
    }

    if (reminderCount == 0) {
        cout << "No reminders\n";
    }

    delete observer;
>>>>>>> origin/muneeb-updated-features
}


void loadPreBookings() {
    ifstream f("prebookings.txt");
    string line;
    prebookings.clear();
    stringstream  ss(line);

    while (getline(f, line)) {
           
        string id, uid, name, st, en;

        if (!getline(ss, id, '|')   ||
            !getline(ss, uid, '|')  ||
            !getline(ss, name, '|') ||
            !getline(ss, st, '|')   ||
            !getline(ss, en, '|'))
            continue;

             try {
            prebookings.push_back(new PreBooking(stoi(id),
                                                 stoi(uid),
                                                 name,
                                                 (time_t)stoll(st),
                                                 (time_t)stoll(en)));

                                                    } catch (...) {
            continue;   // skip a damaged line
        }
    }
}
void preBook(int userId) {
    string name = readLine("Vehicle name: ");
    if (findVehicle(name) == -1) {
        cout << "No such vehicle.\n";
        return;
    }

    cout << "Starts how many hours from now? ";
    int startHours = readNumber();
     cout << "How many hours needed? ";
    int hours = readNumber();
   if (startHours < 0 || hours <= 0) {
        cout << "Invalid hours.\n";
        return;
    }
     time_t start = time(0) + (time_t)startHours * 3600;
    time_t end   = start + (time_t)hours * 3600;


    for (Booking* b : bookings) { if (!b->getReturned() &&
         b->getVehicleName() == name &&
            start < b->getEndTime() &&
            end   > b->getStartTime()) {
            cout << "Vehicle is already booked at that time.\n";
            return;
        }
    }

    for (PreBooking* p : prebookings) {
        if (p->vehicleName == name &&
            start < p->endTime &&
            end   > p->startTime) {
            cout << "Vehicle is already pre-booked at that time.\n";
            return;
        }
    }

    PreBooking* pb = new PreBooking((int)prebookings.size() + 1,
                                    userId, name, start, end);
    prebookings.push_back(pb);
    savePreBookings();
   
     auto fmt = [](time_t t) {
        string s = ctime(&t);
        s.pop_back();
        return s;
    };

     cout << "Pre-booking id " << pb->id << " confirmed.\n";
    cout << "From: " << fmt(start) << "\n";
    cout << "To:   " << fmt(end)   << endl;
}

// ===================== M-3: Feedback =====================
void saveFeedbacks() {
    ofstream f("feedbacks.txt");
    for (Feedback* fb : feedbacks) {
        f << fb->bookingId << '|'
          << fb->rating    << '|'
          << fb->comment   << '\n';
    }
}

void loadFeedbacks() {
    ifstream f("feedbacks.txt");
    string line;
    feedbacks.clear();

    while (getline(f, line)) {
        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;
      
         size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;
      
        try {
            int id     = stoi(line.substr(0, p1));
            int rating = stoi(line.substr(p1 + 1, p2 - p1 - 1));
            feedbacks.push_back(new Feedback(id, rating, line.substr(p2 + 1)));
        } catch (...) {
            continue;   // skip a damaged line
        }
    }
}

void giveFeedback(int userId) {
    cout << "Booking id: ";
    int id = readNumber();

     Booking* b = findBooking(id);
    if (!b || b->getUserId() != userId) {
        cout << "Booking not found.\n";
        return;
    }

    if (!b->getReturned()) {
        cout << "You can give feedback only after returning the vehicle.\n";
        return;
    }

     for (Feedback* f : feedbacks) {
        if (f->bookingId == id) {
            cout << "Feedback already given for this booking.\n";
            return;
        }
    }


    int rating = 0;
     while (true) {
        cout << "Rating (1 to 5): ";
        rating = readNumber();
        if (rating >= 1 && rating <= 5) break;
        cout << "Rating must be from 1 to 5.\n";
    }

    string comment = readLine("Comment: ");

    feedbacks.push_back(new Feedback(id, rating, comment));
    saveFeedbacks();
    cout << "Thank you for your feedback.\n";
}

void showFeedbacks() {                      // Admin menu option
    if (feedbacks.empty()) {
        cout << "No feedback\n";
        return;
    }
     for (Feedback* f : feedbacks) {
        cout << "Booking " << f->bookingId
             << " | Rating " << f->rating << "/5"
             << " | " << f->comment << '\n';
    }
}
// ==========================================
// MAIN FUNCTION (Hamza H-1)
// ==========================================
int main() {
    loadVehicles();
    loadUsers();
    loadBookings();
    loadAccounts();
    loadPreBookings();
    loadFeedbacks();
    mainMenu();
    return 0;
}