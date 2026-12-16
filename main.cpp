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

// Hamza: User (H-2) and Booking (H-4)

// Muneeb: PreBooking (M-1) and Feedback (M-3) 
// Classes 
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
          startTime(startTime), endTime(endTime) {}
};

class Feedback {
    public:
    int bookingId;
    int rating;
    string comment;


    Feedback(int bookingId, int rating,  const  string& comment)
        : bookingId(bookingId), rating(rating), comment(comment) {}

};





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

// -------Pre-Booking  (M1)--------
void savePreBookings() {
    ofstream f("prebookings.txt");
    for (PreBooking* p : prebookings) {
        f << p->id << '|'
          << p->userId << '|'
          << p->vehicleName << '|'
          << (long long)p->startTime << '|'
          << (long long)p->endTime << '\n';
    }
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