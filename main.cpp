#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <cctype>
#include <cmath>

using namespace std;

// ==========================================
// FUNCTION LIST (THE CONTRACT - DO NOT CHANGE)
// ==========================================
class Vehicle; class User; class Booking; class PreBooking; class Feedback;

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
class Vehicle{
private:
    string name;
    double ratePerHour;
    bool available;
public:
    Vehicle(string n , double r): name(n),ratePerHour(r) , available(true){}
    
    string getName()const{return name;}
    void setName(string n){ name = n;}
   
    double getRatePerHour()const {return ratePerHour; }
    void setRatePerHour(double rate){ratePerHour = rate; }
    
    bool getAvailable()const{return available;}
    void setAvailable(bool a){available= a;}

    virtual string getType() const = 0;
    virtual ~Vehicle(){}
};

class Bike : public Vehicle{
    public:
    Bike(string name_of_the_Bike, double RatePerHour_Of_Bike) : Vehicle(name_of_the_Bike, RatePerHour_Of_Bike){}
       string getType()const override{return "Bike";}
    
};
class Car : public Vehicle{
public:
    Car(string name_of_the_car, double RatePerHour_of_Car): Vehicle(name_of_the_car , RatePerHour_of_Car){}
    string getType()const override{return "Car";}
};

class Rickshaw : public Vehicle{
public:
    Rickshaw(string name_of_the_Rickshaw,double RatePerHour_of_Rickshaw): Vehicle(name_of_the_Rickshaw , RatePerHour_of_Rickshaw){}
    string getType()const override{return "Rickshaw";}
};

class Van: public Vehicle{
    public:
    Van(string name_of_Van , double RatePerHour_of_Van): Vehicle(name_of_Van , RatePerHour_of_Van){}
    string getType()const override{return "Van";}
};
class Loader : public Vehicle{
    public:
    Loader(string name_of_Loader , double RatePerHour): Vehicle(name_of_Loader , RatePerHour){}
    string getType()const override{return "Loader";}
};
class PickUp : public Vehicle{
    public:
    PickUp(string name_of_PickUp , double RatePerHour_of_PickUp): Vehicle(name_of_PickUp , RatePerHour_of_PickUp){}
    string getType()const override{return "PickUp";}
};
// Hamza: User (H-2) and Booking (H-4)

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

// ==========================================
// REHAN'S FUNCTIONS
// ==========================================


// ==========================================
// HAMZA'S FUNCTIONS
// ==========================================


// ==========================================
// MUNEEB'S FUNCTIONS
// ==========================================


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