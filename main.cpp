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
#include <limits>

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
double calculateBill(Booking* b, bool includeSecurity);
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
    virtual void setCapacity(int c) { (void)c; }

    virtual void displayInfo(ostream& out) const {
        out << "Vehicle Type: " << getType() << endl;
        out << "Vehicle Name: " << name << endl;
        out << "Rate per Hour: " << ratePerHour << endl;
        out << "Rate per Day: " << ratePerHour * 24 << endl;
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

    void displayInfo(ostream& out) const override {
        Vehicle::displayInfo(out);
        out << "Capacity: " << capacityKg << " kg" << endl;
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

class Person {
protected:
    string name;
    string phone;
public:
    Person(string n, string p) : name(n), phone(p) {}
    string getName() const { return name; }
    string getPhone() const { return phone; }
    virtual ~Person() {}
};

class Loginable {
protected:
    string password;
public:
    Loginable(string pw) : password(pw) {}
    bool checkPassword(string pw) const { return password == pw; }
    string getPassword() const { return password; }
    virtual ~Loginable() {}
};

// ---- Rehan (R-5): Admin. Uses multiple inheritance (Person and Loginable) ----
class Admin : public Person, public Loginable {
    string adminId;
public:
    Admin() : Person("Admin", ""), Loginable(""), adminId("admin") {}
    string getId() const { return adminId; }
    void setCredentials(const string& id, const string& pw) {
        adminId = id;
        password = pw;
    }
};
// Hamza: User (H-2) and Booking (H-4)
class User : public Person, public Loginable {
   		int id;
   		string cnic;
        string address;
        string purpose;
   	public:
        User(int i, string n, string p, string c, string a, string purposeText, string pw)
            : Person(n, p), Loginable(pw), id(i), cnic(c), address(a), purpose(purposeText) {}
        User(int i, string n, string p, string c, string pw)
            : Person(n, p), Loginable(pw), id(i), cnic(c), address(""), purpose("") {}
      int getId() const {return id;}
	  string getCnic() const {return cnic;}  
      string getAddress() const { return address; }
      string getPurpose() const { return purpose; }
};

class Bill {
public:
    double vehicleFee(double rate, int hours) const {
        return rate * hours;
    }

    double insuranceFee(double rate, int hours, bool insured) const {
        return insured ? vehicleFee(rate, hours) * 0.10 : 0.0;
    }

    double securityFee(double rate) const {
        return rate * 4;
    }

    double driverFee(int hours, bool withDriver) const {
        return withDriver ? 200.0 * hours : 0.0;
    }

    double total(double rate, int hours, bool insured, bool withDriver,
                 bool includeSecurity) const {
        double amount = vehicleFee(rate, hours) +
                        insuranceFee(rate, hours, insured) +
                        driverFee(hours, withDriver);
        return includeSecurity ? amount + securityFee(rate) : amount;
    }
};

class Booking {
    int id;
    int userId;
    string vehicleName;
    string vehicleType;
    double ratePerHour;
    int hours;
    bool returned;
    bool withDriver;
    bool insured;
    time_t startTime;
    time_t endTime;
    User* customer;
    Bill bill;

public:
    Booking(int bid, int uid, string vName, string vType, double rate, int hrs,
            bool ret = false, bool hasInsurance = false, bool driver = false,
            time_t start = time(0), User* bookingCustomer = nullptr)
        : id(bid), userId(uid), vehicleName(vName), vehicleType(vType),
          ratePerHour(rate), hours(hrs), returned(ret), withDriver(driver),
          insured(hasInsurance), startTime(start),
          endTime(start == 0 ? 0 : start + static_cast<time_t>(hrs) * 3600),
          customer(bookingCustomer) {
        if (bid <= 0 || uid <= 0 || hrs <= 0 || !(rate > 0) ||
            rate > numeric_limits<double>::max() || start < 0) {
            throw invalid_argument("Invalid booking data");
        }
    }

    int getId() const { return id; }
    int getUserId() const { return userId; }
    string getVehicleName() const { return vehicleName; }
    string getVehicleType() const { return vehicleType; }
    double getRatePerHour() const { return ratePerHour; }
    int getHours() const { return hours; }
    bool getReturned() const { return returned; }
    bool getWithDriver() const { return withDriver; }
    bool getInsured() const { return insured; }
    time_t getStartTime() const { return startTime; }
    time_t getEndTime() const { return endTime; }
    User* getCustomer() const { return customer; }
    double getBill(bool includeSecurity) const {
        return bill.total(ratePerHour, hours, insured, withDriver, includeSecurity);
    }

    void setReturned(bool r) { returned = r; }
    void setWithDriver(bool driver) { withDriver = driver; }
    void setCustomer(User* bookingCustomer) { customer = bookingCustomer; }
    void setTimes(time_t s, time_t e) {
        startTime = s;
        endTime = e;
    }
};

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
    int id;
    int userId;
    string vehicleName;
    time_t startTime;
    time_t endTime;

    PreBooking(int id, int userId, const string& vehicleName,
               time_t startTime, time_t endTime)
        : id(id), userId(userId), vehicleName(vehicleName),
          startTime(startTime), endTime(endTime) {
        if (id <= 0 || userId <= 0 || vehicleName.empty() ||
            startTime < 0 || endTime <= startTime) {
            throw invalid_argument("Invalid pre-booking data");
        }
    }
};

class Feedback {
public:
    int bookingId;
    int rating;
    string comment;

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

// ==========================================
// GLOBAL LISTS
// ==========================================
vector<Vehicle*> vehicles;
vector<User*> users;
vector<Booking*> bookings;
vector<double> incomes;
vector<double> costs;
list<PreBooking*> prebookings;
Array<Feedback*> feedbacks;
map<string, double> rates;
Admin admin;

void loadAdminCredentials() {
    ifstream file("admin.txt");
    if (!file) {
        ofstream out("admin.txt");
        if (!out) throw runtime_error("Cannot create admin.txt");
        out << "admin 1234\n";
        if (!out) throw runtime_error("Cannot write admin.txt");
        admin.setCredentials("admin", "1234");
        return;
    }

    string id, password;
    if (!(file >> id >> password) || id.empty() || password.empty()) {
        throw runtime_error("admin.txt must contain an id and password");
    }
    admin.setCredentials(id, password);
}

// ==========================================
// REHAN'S FUNCTIONS
// ==========================================
// extra functions of Rehan (not in the contract list above)
void loadRates();   void saveRates();   double getRate(string type);   void updateRate();
string fixCase(string s);   void showVehicles();   void showVehiclesSorted();   void freeAll();
// R-9: prints one vehicle with cout << vehicle (operator overloading)
ostream& operator<<(ostream& out, const Vehicle& v) {
    v.displayInfo(out);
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
    if (!getline(cin, s)) {
        if (cin.eof()) throw runtime_error("Input ended");
        throw runtime_error("Could not read input");
    }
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
        if (!isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    return true;
}

// R-4: true if the user types y or Y
bool askYesNo(string label) {
    while (true) {
        string s = readLine(label);
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "Please answer y or n.\n";
    }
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
    file.close();
    if (!file) throw runtime_error("Cannot write rates.txt");
}

// R-15: reads rates.txt. If it does not exist, it starts with the normal rates
void loadRates() {
    rates["Bike"] = 200;
    rates["Car"] = 500;
    rates["Rickshaw"] = 300;
    rates["Van"] = 800;
    rates["Loader"] = 900;
    rates["Pickup"] = 1001;

    ifstream file("rates.txt");
    if (!file) {
        saveRates();
        return;
    }
    string type;
    double rate;
    while (file >> type >> rate) {
        if (rates.find(type) != rates.end() && rate > 0 &&
            rate <= numeric_limits<double>::max()) {
            rates[type] = rate;
        }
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
    file.close();
    if (!file) throw runtime_error("Cannot write vehicles.txt");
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
    if (name.empty() || name.find('|') != string::npos) {
        cout << "Vehicle name cannot be empty or contain '|'.\n";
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
    if (!vehicles[i]->getAvailable()) {
        cout << "Cannot rename a rented vehicle.\n";
        return;
    }
    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        if ((*it)->vehicleName == oldName && (*it)->endTime > time(0)) {
            cout << "Cannot rename a vehicle with a future pre-booking.\n";
            return;
        }
    }
    string newName = readLine("New name: ");
    if (newName.empty() || newName.find('|') != string::npos) {
        cout << "Vehicle name cannot be empty or contain '|'.\n";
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
    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        if ((*it)->vehicleName == name && (*it)->endTime > time(0)) {
            cout << "Vehicle has a future pre-booking and cannot be deleted.\n";
            return;
        }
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
    file.close();
    if (!file) throw runtime_error("Cannot write accounts.txt");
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

void viewCustomers() {
    if (users.empty()) {
        cout << "No customers\n";
        return;
    }
    for (size_t i = 0; i < users.size(); i++) {
        cout << "ID: " << users[i]->getId()
             << " | Name: " << users[i]->getName()
             << " | Phone: " << users[i]->getPhone()
             << " | CNIC: " << users[i]->getCnic()
             << " | Address: " << users[i]->getAddress()
             << " | Purpose: " << users[i]->getPurpose() << '\n';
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
    for (size_t i = 0; i < bookings.size(); i++) delete bookings[i];
    for (size_t i = 0; i < users.size(); i++) delete users[i];
    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        delete *it;
    }
    for (int i = 0; i < feedbacks.size(); i++) {
        delete feedbacks[i];
    }
    vehicles.clear();
    users.clear();
    bookings.clear();
    prebookings.clear();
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
             << users[i]->getAddress() << '|' << users[i]->getPurpose() << '|'
             << users[i]->getPassword() << '\n';
    }
    file.close();
    if (!file) throw runtime_error("Cannot write users.txt");
}

void loadUsers() {
    ifstream file("users.txt");
    if (!file) return;
    string line;
    int lineNumber = 0;
    while (getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;
        vector<string> fields;
        string field;
        stringstream ss(line);
        while (getline(ss, field, '|')) fields.push_back(field);
        try {
            if (fields.size() == 7) {
                users.push_back(new User(stoi(fields[0]), fields[1], fields[2],
                                         fields[3], fields[4], fields[5], fields[6]));
            } else if (fields.size() == 5) {
                users.push_back(new User(stoi(fields[0]), fields[1], fields[2],
                                         fields[3], fields[4]));
            } else {
                cerr << "Skipping malformed users.txt record at line "
                     << lineNumber << ".\n";
            }
        } catch (const invalid_argument& e) {
            cerr << "Skipping invalid users.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
        } catch (const out_of_range& e) {
            cerr << "Skipping invalid users.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
        }
    }
}

// readLine is a helper function made by Rehan
void registerUser() {
    string name = readLine("Full name: ");
    if (name.empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }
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
    string address = readLine("Address: ");
    if (address.empty()) {
        cout << "Address cannot be empty.\n";
        return;
    }
    string purpose = readLine("Rental purpose: ");
    if (purpose.empty()) {
        cout << "Purpose cannot be empty.\n";
        return;
    }
    if (name.find('|') != string::npos || address.find('|') != string::npos ||
        purpose.find('|') != string::npos) {
        cout << "Name, address, and purpose cannot contain '|'.\n";
        return;
    }
    string pass = readLine("Create password: ");
    if (pass.empty() || pass.find('|') != string::npos) {
        cout << "Password cannot be empty or contain '|'.\n";
        return;
    }
    int newId = 1;
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->getId() >= newId) newId = users[i]->getId() + 1;
    }
    users.push_back(new User(newId, name, phone, cnic, address, purpose, pass));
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
             << (bookings[i]->getReturned() ? 1 : 0) << '|'
             << (bookings[i]->getWithDriver() ? 1 : 0) << '|'
             << (bookings[i]->getInsured() ? 1 : 0) << '|'
             << static_cast<long long>(bookings[i]->getStartTime()) << '\n';
    }
    file.close();
    if (!file) throw runtime_error("Cannot write bookings.txt");
}

void loadBookings() {
    ifstream file("bookings.txt");
    if (!file) return;
    string line;
    int lineNumber = 0;
    while (getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;
        vector<string> fields;
        string field;
        stringstream ss(line);
        while (getline(ss, field, '|')) fields.push_back(field);
        if (fields.size() < 7) {
            cerr << "Skipping malformed bookings.txt record at line "
                 << lineNumber << ".\n";
            continue;
        }
        try {
            int userId = stoi(fields[1]);
            User* customer = nullptr;
            for (size_t i = 0; i < users.size(); i++) {
                if (users[i]->getId() == userId) {
                    customer = users[i];
                    break;
                }
            }
            bool withDriver = fields.size() >= 8 && stoi(fields[7]) == 1;
            bool insured = fields.size() >= 9 && stoi(fields[8]) == 1;
            time_t start = fields.size() >= 10
                ? static_cast<time_t>(stoll(fields[9]))
                : 0;
            Booking* booking = new Booking(
                stoi(fields[0]), userId, fields[2], fields[3], stod(fields[4]),
                stoi(fields[5]), stoi(fields[6]) == 1, insured, withDriver, start, customer
            );
            bookings.push_back(booking);
        } catch (const invalid_argument& e) {
            cerr << "Skipping invalid bookings.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
        } catch (const out_of_range& e) {
            cerr << "Skipping invalid bookings.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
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
        time_t nextReturn = 0;
        bool unknownReturnTime = false;
        for (size_t i = 0; i < bookings.size(); i++) {
            Booking* booking = bookings[i];
            if (!booking->getReturned() &&
                (type == "All" || booking->getVehicleType() == type)) {
                if (booking->getEndTime() == 0) {
                    unknownReturnTime = true;
                } else if (nextReturn == 0 || booking->getEndTime() < nextReturn) {
                    nextReturn = booking->getEndTime();
                }
            }
        }
        if (nextReturn != 0) {
            string returnTime = ctime(&nextReturn);
            if (!returnTime.empty() && returnTime[returnTime.size() - 1] == '\n') {
                returnTime.erase(returnTime.size() - 1);
            }
            cout << "Earliest expected return: " << returnTime << '\n';
        }
        if (unknownReturnTime) {
            cout << "An active legacy booking has no saved return timestamp; its return time is unknown.\n";
        } else if (nextReturn == 0) {
            cout << "No active booking has an expected return time.\n";
        }
    }
}
// ---- Hamza (H-5): Billing, Rent & Return ----
double calculateBill(Booking* b) {
    return calculateBill(b, false);
}

double calculateBill(Booking* b, bool includeSecurity) {
    if (!b) throw invalid_argument("Booking cannot be null");
    return b->getBill(includeSecurity);
}

double calculatePenalty(Booking* b, int lateHours, double damage, bool lost) {
    if (!b) throw invalid_argument("Booking cannot be null");
    if (lateHours < 0 || damage < 0) {
        throw invalid_argument("Late hours and damage cost cannot be negative");
    }
    double penalty = 0;
    if (lateHours > 0) {
        penalty += lateHours * (b->getRatePerHour() * 0.5);
    }
    if (damage > 0) {
        penalty += damage;
    }
    if (lost) {
        penalty += b->getRatePerHour() * 100;
    }
    return penalty;
}

void printReceipt(Booking* b) {
    double baseFee = b->getRatePerHour() * b->getHours();
    double insurance = b->getInsured() ? calculateInsurance(baseFee) : 0.0;
    double driverFee = b->getWithDriver() ? 200.0 * b->getHours() : 0.0;
    double security = getSecurityFee(b->getRatePerHour());
    cout << "\n----- RECEIPT -----" << endl;
    cout << "Booking ID: " << b->getId() << endl;
    cout << "Vehicle: " << b->getVehicleName() << " (" << b->getVehicleType() << ")" << endl;
    cout << "Hours: " << b->getHours() << " @ Rs " << b->getRatePerHour() << "/hr" << endl;
    cout << "Base Fee: Rs " << baseFee << endl;
    if (b->getInsured()) cout << "Insurance (10%): Rs " << insurance << endl;
    else cout << "Insurance: Not selected" << endl;
    if (b->getWithDriver()) cout << "Driver (Rs 200/hr): Rs " << driverFee << endl;
    cout << "Security Deposit (refundable): Rs " << security << endl;
    cout << "Total Payable Now: Rs " << calculateBill(b, true) << endl;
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
    cout << "Duration unit (1 = hours, 2 = days): ";
    int unit = readNumber();
    if (unit != 1 && unit != 2) {
        cout << "Choose hours or days.\n";
        return;
    }
    cout << (unit == 1 ? "How many hours? " : "How many days? ");
    int duration = readNumber();
    if (duration <= 0 || (unit == 2 && duration > numeric_limits<int>::max() / 24)) {
        cout << "Duration must be a positive, supported value.\n";
        return;
    }
    int hours = unit == 1 ? duration : duration * 24;
    bool insured = askYesNo("Add insurance (10% of vehicle fee)? (y/n): ");
    bool withDriver = askYesNo("Add a driver (Rs 200 per hour)? (y/n): ");
    time_t start = time(0);
    time_t end = start + static_cast<time_t>(hours) * 3600;

    for (size_t i = 0; i < bookings.size(); i++) {
        Booking* active = bookings[i];
        if (!active->getReturned() && active->getVehicleName() == name &&
            (active->getEndTime() == 0 ||
             (start < active->getEndTime() && end > active->getStartTime()))) {
            cout << "This vehicle has an active booking during that rental period.\n";
            if (active->getEndTime() == 0) {
                cout << "Its return time is unknown because the older booking has no timestamp.\n";
            }
            return;
        }
    }

    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        PreBooking* reservation = *it;
        if (reservation->vehicleName == name &&
            start < reservation->endTime && end > reservation->startTime) {
            cout << "This vehicle has a pre-booking during that rental period.\n";
            return;
        }
    }

    User* customer = nullptr;
    int newId = 1;
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->getId() == userId) customer = users[i];
    }
    for (size_t i = 0; i < bookings.size(); i++) {
        if (bookings[i]->getId() >= newId) newId = bookings[i]->getId() + 1;
    }
    Booking* b = new Booking(newId, userId, name, type,
                             vehicles[idx]->getRatePerHour(), hours, false,
                             insured, withDriver, start, customer);

    cout << "\n----- BILL ESTIMATE -----\n";
    cout << "Vehicle fee: Rs " << b->getRatePerHour() * hours << '\n';
    cout << "Insurance: Rs " << (insured ? calculateInsurance(b->getRatePerHour() * hours) : 0) << '\n';
    cout << "Driver: Rs " << (withDriver ? 200.0 * hours : 0) << '\n';
    cout << "Security deposit (refundable): Rs " << getSecurityFee(b->getRatePerHour()) << '\n';
    cout << "Estimated total: Rs " << calculateBill(b, true) << "\n";
    if (!askYesNo("Confirm this rental? (y/n): ")) {
        delete b;
        cout << "Rental cancelled.\n";
        return;
    }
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
    cout << "Rental, insurance and driver: Rs " << bill << endl;
    cout << "Penalty: Rs " << penalty << endl;
    cout << "Security Refund: Rs " << security << endl;
    cout << "Final Income Recorded: Rs " << finalTotal << endl;
    cout << "--------------------------\n" << endl;
}

void cancelBooking(int userId) {
    cout << "Enter Booking ID to cancel: ";
    int id = readNumber();
    Booking* b = findBooking(id);
    if (!b || b->getUserId() != userId || b->getReturned()) {
        cout << "Active booking not found.\n";
        return;
    }
    b->setReturned(true);
    setStatus(b->getVehicleName(), true);
    saveBookings();
    cout << "Booking #" << id << " cancelled and vehicle returned to availability.\n";
}

// ---- Hamza (H-1): User & Main Menus ----
void userMenu(int userId) {
    int choice = -1;
    while (choice != 0) {
        cout << "\n--- User Menu ---" << endl;
        cout << "1 Show all vehicles" << endl;
        cout << "2 Show available vehicles by type" << endl;
        cout << "3 Rent a vehicle" << endl;
        cout << "4 Return a vehicle" << endl;
        cout << "5 Pre-book a vehicle" << endl;
        cout << "6 Give feedback" << endl;
        cout << "7 Add a driver" << endl;
        cout << "8 Check reminders" << endl;
        cout << "9 Cancel a booking" << endl;
        cout << "0 Logout" << endl;
        cout << "Choice: ";
        choice = readNumber();
        try {
            if (choice == 1) showVehicles("All", false);
            else if (choice == 2) {
                string type = fixCase(readLine("Vehicle type (Bike, Car, Rickshaw, Van, Loader, Pickup): "));
                showVehicles(type, true);
            }
            else if (choice == 3) rentVehicle(userId);
            else if (choice == 4) returnVehicle(userId);
            else if (choice == 5) preBook(userId);
            else if (choice == 6) giveFeedback(userId);
            else if (choice == 7) addDriver(userId);
            else if (choice == 8) checkReminders(userId);
            else if (choice == 9) cancelBooking(userId);
            else if (choice != 0) cout << "Wrong choice.\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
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
        try {
            if (choice == 1) registerUser();
            else if (choice == 2) {
                int uid = loginUser();
                if (uid != -1) userMenu(uid);
            }
            else if (choice == 3) adminLogin();
            else if (choice == 0) cout << "Goodbye!\n";
            else cout << "Wrong choice.\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
}

// ==========================================
// MUNEEB'S FUNCTIONS
// ==========================================

// M-1: Pre-Booking (STL list)
void savePreBookings() {
    ofstream f("prebookings.txt");
    if (!f) {
        throw runtime_error("Cannot open prebookings.txt");
    }
    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        PreBooking* p = *it;
        f << p->id << '|'
          << p->userId << '|'
          << p->vehicleName << '|'
          << (long long)p->startTime << '|'
          << (long long)p->endTime << '\n';
    }
    f.close();
    if (!f) throw runtime_error("Cannot write prebookings.txt");
}

void loadPreBookings() {
    ifstream f("prebookings.txt");
    if (!f) {
        return;
    }
    string line;
    int lineNumber = 0;
    prebookings.clear();

    while (getline(f, line)) {
        lineNumber++;
        if (line.empty()) continue;
        stringstream ss(line);
        string id, uid, name, st, en;

        if (!getline(ss, id, '|')   ||
            !getline(ss, uid, '|')  ||
            !getline(ss, name, '|') ||
            !getline(ss, st, '|')   ||
            !getline(ss, en, '|')) {
            cerr << "Skipping malformed prebookings.txt record at line "
                 << lineNumber << ".\n";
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
        } catch (const invalid_argument& e) {
            cerr << "Skipping invalid prebookings.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
        } catch (const out_of_range& e) {
            cerr << "Skipping invalid prebookings.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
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
            (b->getEndTime() == 0 ||
             (start < b->getEndTime() && end > b->getStartTime()))) {
            if (b->getEndTime() == 0) {
                cout << "Vehicle has an active booking with an unknown return time.\n";
            } else {
                cout << "Vehicle is already booked at that time.\n";
            }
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

    int id = 1;
    for (list<PreBooking*>::iterator it = prebookings.begin(); it != prebookings.end(); ++it) {
        if ((*it)->id >= id) id = (*it)->id + 1;
    }
    PreBooking* pb = new PreBooking(id, userId, name, start, end);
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
    double newTotal = calculateBill(b, true);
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
    if (!f) throw runtime_error("Cannot write feedbacks.txt");
}

void loadFeedbacks() {
    ifstream f("feedbacks.txt");
    if (!f) {
        return;
    }
    string line;
    int lineNumber = 0;

    while (getline(f, line)) {
        lineNumber++;
        size_t p1 = line.find('|');
        if (p1 == string::npos) {
            cerr << "Skipping malformed feedbacks.txt record at line "
                 << lineNumber << ".\n";
            continue;
        }

        size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) {
            cerr << "Skipping malformed feedbacks.txt record at line "
                 << lineNumber << ".\n";
            continue;
        }

        try {
            int id     = stoi(line.substr(0, p1));
            int rating = stoi(line.substr(p1 + 1, p2 - p1 - 1));
            if (id <= 0 || rating < 1 || rating > 5) {
                cerr << "Skipping invalid feedbacks.txt record at line "
                     << lineNumber << ".\n";
                continue;
            }
            feedbacks.add(new Feedback(id, rating, line.substr(p2 + 1)));
        } catch (const invalid_argument& e) {
            cerr << "Skipping invalid feedbacks.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
        } catch (const out_of_range& e) {
            cerr << "Skipping invalid feedbacks.txt record at line " << lineNumber
                 << ": " << e.what() << '\n';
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
            if (b->getEndTime() == 0) {
                cout << "[REMINDER] Booking #" << b->getId()
                     << " has no saved return timestamp; contact the admin to confirm its return time.\n";
                reminderCount++;
                continue;
            }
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
}
// ==========================================
// MAIN FUNCTION (Hamza H-1)
// ==========================================
int main() {
    try {
        loadAdminCredentials();
        loadVehicles();
        loadUsers();
        loadBookings();
        loadAccounts();
        loadPreBookings();
        loadFeedbacks();
        mainMenu();
    } catch (const exception& e) {
        cerr << "Fatal error: " << e.what() << '\n';
        freeAll();
        return 1;
    }
    freeAll();
    return 0;
}
