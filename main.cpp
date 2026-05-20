#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

// --------------------------- User Class ---------------------------
class User {
    string username, password;
public:
    User(string uname, string pwd) : username(uname), password(pwd) {}
    int login(string uname, string pwd) {
        if (username == uname && password == pwd) return 1;
        return 0;
    }
    string getName() { return username; }
};

// --------------------------- Payment (abstract base) ---------------------------
class Payment {
protected:
    double amount;
public:
    Payment(double amt) : amount(amt) {}
    virtual void pay() = 0;  // runtime polymorphism
    virtual ~Payment() {}
};

class Mpesa : public Payment {
    string phoneNumber;
public:
    Mpesa(double amt, string phone) : Payment(amt), phoneNumber(phone) {}
    void pay() {
        cout << "Paid $" << amount << " via M-Pesa to " << phoneNumber << endl;
    }
};

class Card : public Payment {
    string cardNumber;
public:
    Card(double amt, string cardNo) : Payment(amt), cardNumber(cardNo) {}
    void pay() {
        string last4 = cardNumber.substr(cardNumber.length()-4);
        cout << "Paid $" << amount << " via Card ****" << last4 << endl;
    }
};

// --------------------------- Base Booking Class ---------------------------
class Booking {
protected:
    string customerName;
    double basePrice;
public:
    Booking(string name, double price) : customerName(name), basePrice(price) {}
    virtual double calculateCost() = 0;  // polymorphism
    virtual void showDetails() = 0;
    virtual ~Booking() {}
    string getCustomerName() { return customerName; }
};

// --------------------------- Vehicles ---------------------------
class Vehicle : public Booking {
protected:
    double distanceKm;
public:
    Vehicle(string name, double price, double dist) : Booking(name, price), distanceKm(dist) {}
    double calculateCost() {
        double discount = (distanceKm / 100) * 0.02 * basePrice;  // 2% per 100km
        return basePrice + (distanceKm * 0.5) - discount;
    }
};

class Train : public Vehicle {
    int firstClass;  // 1 for first class, 0 for regular
public:
    Train(string name, double dist, int fc) : Vehicle(name, 70, dist), firstClass(fc) {}  // 70 per km
    double calculateCost() {
        double cost = Vehicle::calculateCost();
        if (firstClass == 1) cost = cost * 1.5;  // 50% more
        return cost;
    }
    void showDetails() {
        cout << "Train booking for " << customerName << ", Distance: " << distanceKm << "km";
        if (firstClass == 1) cout << ", First Class";
        else cout << ", Regular";
        cout << ", Total: $" << calculateCost() << endl;
    }
};

class Taxi : public Vehicle {
    int ac;  // 1 for AC, 0 for no AC
public:
    Taxi(string name, double dist, int hasAC) : Vehicle(name, 100, dist), ac(hasAC) {}  // 100 per km
    double calculateCost() {
        double cost = Vehicle::calculateCost();
        if (ac == 1) cost = cost * 1.05;  // 5% more for AC
        return cost;
    }
    void showDetails() {
        cout << "Taxi for " << customerName << ", Distance: " << distanceKm << "km";
        if (ac == 1) cout << ", AC ON";
        else cout << ", AC OFF";
        cout << ", Total: $" << calculateCost() << endl;
    }
};

class Aeroplane : public Vehicle {
    int firstClass;
public:
    Aeroplane(string name, double dist, int fc) : Vehicle(name, 150, dist), firstClass(fc) {}  // 150 per km
    double calculateCost() {
        double cost = Vehicle::calculateCost();
        if (firstClass == 1) cost = cost * 1.5;
        return cost;
    }
    void showDetails() {
        cout << "Aeroplane booking for " << customerName << ", Distance: " << distanceKm << "km";
        if (firstClass == 1) cout << ", First Class";
        else cout << ", Economy";
        cout << ", Total: $" << calculateCost() << endl;
    }
};

// --------------------------- Entertainment ---------------------------
class Entertainment : public Booking {
public:
    Entertainment(string name, double price) : Booking(name, price) {}
    virtual double calculateCost() { return basePrice; }
};

class Concert : public Entertainment {
    string genre;
    int ticketCount;
    int isVIP;    // 1 for VIP, 0 for regular
    int isVVIP;   // 1 for VVIP, 0 for regular

    // Ticket availability
    int regularAvailable;
    int vipAvailable;
    int vvipAvailable;

public:
    Concert(string name, string g, int tickets, int vip, int vvip)
        : Entertainment(name, 500), genre(g), ticketCount(tickets), isVIP(vip), isVVIP(vvip),
          regularAvailable(1000), vipAvailable(100), vvipAvailable(10) {}

    double calculateCost() {
        double cost = basePrice * ticketCount;
        if (isVIP == 1) cost = cost * 1.5;
        if (isVVIP == 1) cost = cost * 2;
        if (ticketCount > 5) cost = cost * 0.9;  // 10% discount
        return cost;
    }

    int bookTickets() {
        if (isVVIP == 1) {
            if (vvipAvailable >= ticketCount) {
                vvipAvailable -= ticketCount;
                return 1;
            }
        }
        else if (isVIP == 1) {
            if (vipAvailable >= ticketCount) {
                vipAvailable -= ticketCount;
                return 1;
            }
        }
        else {
            if (regularAvailable >= ticketCount) {
                regularAvailable -= ticketCount;
                return 1;
            }
        }
        return 0;
    }

    void showDetails() {
        cout << "Concert (" << genre << ") for " << customerName << ", Tickets: " << ticketCount;
        if (isVVIP == 1) cout << " VVIP";
        else if (isVIP == 1) cout << " VIP";
        else cout << " Regular";
        cout << ", Total: $" << calculateCost() << endl;
    }
};

class ComedicShow : public Entertainment {
public:
    ComedicShow(string name) : Entertainment(name, 350) {}  // 350 per ticket
    void showDetails() {
        cout << "Comedic show for " << customerName << ", Total: $" << calculateCost() << endl;
    }
};

class Theater : public Entertainment {
public:
    Theater(string name) : Entertainment(name, 300) {}  // 300 per ticket
    void showDetails() {
        cout << "Theater show for " << customerName << ", Total: $" << calculateCost() << endl;
    }
};

// --------------------------- Hotels ---------------------------
class Hotel : public Booking {
protected:
    int nights;
public:
    Hotel(string name, double price, int n) : Booking(name, price), nights(n) {}
    double calculateCost() { return basePrice * nights; }
};

class FourStar : public Hotel {
public:
    FourStar(string name, int n) : Hotel(name, 400, n) {}  // 400 per night
    void showDetails() {
        cout << "4-Star Hotel for " << customerName << ", " << nights << " nights, Total: $" << calculateCost() << endl;
    }
};

class FiveStar : public Hotel {
public:
    FiveStar(string name, int n) : Hotel(name, 500, n) {}  // 500 per night
    void showDetails() {
        cout << "5-Star Hotel for " << customerName << ", " << nights << " nights, Total: $" << calculateCost() << endl;
    }
};

class Airbnb : public Hotel {
public:
    Airbnb(string name, int n) : Hotel(name, 300, n) {}  // 300 per night
    void showDetails() {
        cout << "Airbnb for " << customerName << ", " << nights << " nights, Total: $" << calculateCost() << endl;
    }
};

// --------------------------- Booking System with Stack ---------------------------
class BookingSystem {
    stack<Booking*> bookingHistory;
    vector<User> users;
    User* currentUser;

public:
    BookingSystem() {
        users.push_back(User("admin", "1234"));
        currentUser = NULL;
    }

    int login(string uname, string pwd) {
        for (int i = 0; i < users.size(); i++) {
            if (users[i].login(uname, pwd)) {
                currentUser = &users[i];
                cout << "Login successful! Welcome " << uname << endl;
                return 1;
            }
        }
        cout << "Login failed.\n";
        return 0;
    }

    void addBooking(Booking* b) {
        bookingHistory.push(b);
        cout << "Booking confirmed and added to history.\n";
    }

    void showHistory() {
        if (bookingHistory.empty()) {
            cout << "\nNo bookings yet.\n";
            return;
        }
        cout << "\n--- Booking History (most recent first) ---\n";
        stack<Booking*> temp = bookingHistory;
        while (!temp.empty()) {
            temp.top()->showDetails();
            temp.pop();
        }
    }

    void paymentDemo(double amount, string method, string detail) {
        Payment* p = NULL;
        if (method == "mpesa") {
            p = new Mpesa(amount, detail);
        }
        else if (method == "card") {
            p = new Card(amount, detail);
        }
        if (p != NULL) {
            p->pay();
            delete p;
        }
    }

    ~BookingSystem() {
        while (!bookingHistory.empty()) {
            delete bookingHistory.top();
            bookingHistory.pop();
        }
    }
};

// --------------------------- Main Interactive Program ---------------------------
int main() {
    BookingSystem system;
    string username, password;

    cout << "=== VEHICLE, ENTERTAINMENT & HOTEL BOOKING SYSTEM ===\n";
    cout << "Login\nUsername: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    if (!system.login(username, password)) {
        cout << "Access denied!\n";
        return 0;
    }

    int choice;
    do {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1. Book Vehicle\n";
        cout << "2. Book Entertainment\n";
        cout << "3. Book Hotel\n";
        cout << "4. Show Booking History\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int vehicleType;
            cout << "\n--- VEHICLE BOOKING ---\n";
            cout << "1. Train ($70 per km)\n";
            cout << "2. Taxi ($100 per km)\n";
            cout << "3. Aeroplane ($150 per km)\n";
            cout << "Enter choice: ";
            cin >> vehicleType;

            string name;
            double distance;
            cout << "Customer name: ";
            cin >> name;
            cout << "Distance (km): ";
            cin >> distance;

            if (vehicleType == 1) {  // Train
                int fc;
                cout << "First class? (1 for Yes, 0 for No - 50% extra): ";
                cin >> fc;
                Train* t = new Train(name, distance, fc);
                system.addBooking(t);
                t->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(t->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(t->calculateCost(), "card", cardNo);
                }
            }
            else if (vehicleType == 2) {  // Taxi
                int ac;
                cout << "AC? (1 for Yes - 5% extra, 0 for No): ";
                cin >> ac;
                Taxi* t = new Taxi(name, distance, ac);
                system.addBooking(t);
                t->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(t->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(t->calculateCost(), "card", cardNo);
                }
            }
            else if (vehicleType == 3) {  // Aeroplane
                int fc;
                cout << "First class? (1 for Yes, 0 for No - 50% extra): ";
                cin >> fc;
                Aeroplane* a = new Aeroplane(name, distance, fc);
                system.addBooking(a);
                a->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(a->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(a->calculateCost(), "card", cardNo);
                }
            }
        }
        else if (choice == 2) {
            int entType;
            cout << "\n--- ENTERTAINMENT BOOKING ---\n";
            cout << "1. Concert ($500 per ticket)\n";
            cout << "2. Comedic Show ($350 per ticket)\n";
            cout << "3. Theater ($300 per ticket)\n";
            cout << "Enter choice: ";
            cin >> entType;

            string name;
            cout << "Customer name: ";
            cin >> name;

            if (entType == 1) {  // Concert
                string genre;
                int tickets, vip, vvip;
                cout << "Genre (pop/jazz/rnb): ";
                cin >> genre;
                cout << "Number of tickets: ";
                cin >> tickets;
                cout << "VIP? (1 for Yes - 50% extra, 0 for No): ";
                cin >> vip;
                cout << "VVIP? (1 for Yes - 100% extra, 0 for No): ";
                cin >> vvip;

                if (vip == 1 && vvip == 1) {
                    cout << "Cannot be both VIP and VVIP! Setting to VVIP only.\n";
                    vip = 0;
                }

                Concert* c = new Concert(name, genre, tickets, vip, vvip);
                if (c->bookTickets()) {
                    system.addBooking(c);
                    c->showDetails();

                    int payMethod;
                    cout << "Pay with: 1. M-Pesa  2. Card: ";
                    cin >> payMethod;
                    if (payMethod == 1) {
                        string phone;
                        cout << "Phone number: ";
                        cin >> phone;
                        system.paymentDemo(c->calculateCost(), "mpesa", phone);
                    } else {
                        string cardNo;
                        cout << "Card number: ";
                        cin >> cardNo;
                        system.paymentDemo(c->calculateCost(), "card", cardNo);
                    }
                } else {
                    cout << "Sorry! Not enough tickets available for this category.\n";
                    delete c;
                }
            }
            else if (entType == 2) {
                ComedicShow* cs = new ComedicShow(name);
                system.addBooking(cs);
                cs->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(cs->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(cs->calculateCost(), "card", cardNo);
                }
            }
            else if (entType == 3) {
                Theater* th = new Theater(name);
                system.addBooking(th);
                th->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(th->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(th->calculateCost(), "card", cardNo);
                }
            }
        }
        else if (choice == 3) {
            int hotelType;
            cout << "\n--- HOTEL BOOKING ---\n";
            cout << "1. 4-Star Hotel ($400 per night)\n";
            cout << "2. 5-Star Hotel ($500 per night)\n";
            cout << "3. Airbnb ($300 per night)\n";
            cout << "Enter choice: ";
            cin >> hotelType;

            string name;
            int nights;
            cout << "Customer name: ";
            cin >> name;
            cout << "Number of nights: ";
            cin >> nights;

            if (hotelType == 1) {
                FourStar* h = new FourStar(name, nights);
                system.addBooking(h);
                h->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(h->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(h->calculateCost(), "card", cardNo);
                }
            }
            else if (hotelType == 2) {
                FiveStar* h = new FiveStar(name, nights);
                system.addBooking(h);
                h->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(h->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(h->calculateCost(), "card", cardNo);
                }
            }
            else if (hotelType == 3) {
                Airbnb* h = new Airbnb(name, nights);
                system.addBooking(h);
                h->showDetails();

                int payMethod;
                cout << "Pay with: 1. M-Pesa  2. Card: ";
                cin >> payMethod;
                if (payMethod == 1) {
                    string phone;
                    cout << "Phone number: ";
                    cin >> phone;
                    system.paymentDemo(h->calculateCost(), "mpesa", phone);
                } else {
                    string cardNo;
                    cout << "Card number: ";
                    cin >> cardNo;
                    system.paymentDemo(h->calculateCost(), "card", cardNo);
                }
            }
        }
        else if (choice == 4) {
            system.showHistory();
        }
        else if (choice == 5) {
            cout << "Thank you for using the system!\n";
        }
        else {
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}
