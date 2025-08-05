 #include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
    #include <ctime>
#include <stdexcept>

using namespace std;

// Forward declarations
class Customer;
class Stylist;
class Service;
class Appointment;

// Exception classes (Lecture 12)
class SalonException : public exception {
private:
    string message;
public:
    SalonException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Service class - represents salon services
class Service {
private:
    string name;
    int duration; // in minutes
    double price;

public:
    // Constructors
    Service() : name(""), duration(0), price(0.0) {}
    Service(const string& n, int d, double p) : name(n), duration(d), price(p) {}

    // Getters
    string getName() const { return name; }
    int getDuration() const { return duration; }
    double getPrice() const { return price; }

    // Setters
    void setName(const string& n) { name = n; }
    void setDuration(int d) { duration = d; }
    void setPrice(double p) { price = p; }

    // Display service information
    void display() const {
        cout << left << setw(20) << name
             << setw(15) << duration << " min"
             << "$" << fixed << setprecision(2) << price << endl;
    }
};

// Customer class
class Customer {
private:
    int customerId;
    string name;
    string phone;

public:
    Customer() : customerId(0), name(""), phone("") {}
    Customer(int id, const string& n, const string& p)
        : customerId(id), name(n), phone(p) {}

    // Getters
    int getId() const { return customerId; }
    string getName() const { return name; }
    string getPhone() const { return phone; }

    // Setters
    void setId(int id) { customerId = id; }
    void setName(const string& n) { name = n; }
    void setPhone(const string& p) { phone = p; }

    void display() const {
        cout << "ID: " << customerId << ", Name: " << name << ", Phone: " << phone << endl;
    }
};

// Stylist class
class Stylist {
private:
    int stylistId;
    string name;
    bool isAvailable;
    double totalEarnings;

public:
    Stylist() : stylistId(0), name(""), isAvailable(true), totalEarnings(0.0) {}
    Stylist(int id, const string& n)
        : stylistId(id), name(n), isAvailable(true), totalEarnings(0.0) {}

    // Getters
    int getId() const { return stylistId; }
    string getName() const { return name; }
    bool getAvailability() const { return isAvailable; }
    double getTotalEarnings() const { return totalEarnings; }

    // Setters
    void setAvailability(bool available) { isAvailable = available; }
    void addEarnings(double amount) { totalEarnings += amount; }

    void display() const {
        cout << "ID: " << stylistId << ", Name: " << name
             << ", Available: " << (isAvailable ? "Yes" : "No")
             << ", Earnings: $" << fixed << setprecision(2) << totalEarnings << endl;
    }
};

// Appointment class
class Appointment {
private:
    int appointmentId;
    int customerId;
    int stylistId;
    string serviceName;
    string date;
    string time;
    bool isWalkIn;
    double cost;

public:
    Appointment() : appointmentId(0), customerId(0), stylistId(0),
                   serviceName(""), date(""), time(""), isWalkIn(false), cost(0.0) {}

    Appointment(int appId, int custId, int stylId, const string& service,
                const string& d, const string& t, bool walkIn, double c)
        : appointmentId(appId), customerId(custId), stylistId(stylId),
          serviceName(service), date(d), time(t), isWalkIn(walkIn), cost(c) {}

    // Getters
    int getAppointmentId() const { return appointmentId; }
    int getCustomerId() const { return customerId; }
    int getStylistId() const { return stylistId; }
    string getServiceName() const { return serviceName; }
    string getDate() const { return date; }
    string getTime() const { return time; }
    bool getIsWalkIn() const { return isWalkIn; }
    double getCost() const { return cost; }

    // Setters
    void setDate(const string& d) { date = d; }
    void setTime(const string& t) { time = t; }
    void setStylistId(int id) { stylistId = id; }

    void display() const {
        cout << "Appointment ID: " << appointmentId
             << ", Customer ID: " << customerId
             << ", Stylist ID: " << stylistId
             << ", Service: " << serviceName
             << ", Date: " << date
             << ", Time: " << time
             << ", Walk-in: " << (isWalkIn ? "Yes" : "No")
             << ", Cost: $" << fixed << setprecision(2) << cost << endl;
    }
};

// Main Salon Management System class
class SalonManagementSystem {
private:
    vector<Customer> customers;
    vector<Stylist> stylists;
    vector<Service> services;
    vector<Appointment> appointments;

    int nextCustomerId;
    int nextAppointmentId;
    double totalRevenue;

    // File I/O methods (Lecture 4)
    void loadData() {
        // Load services from file
        ifstream serviceFile("services.txt");
        if (serviceFile.is_open()) {
            string line;
            while (getline(serviceFile, line)) {
                istringstream iss(line);
                string name;
                int duration;
                double price;
                if (iss >> name >> duration >> price) {
                    services.push_back(Service(name, duration, price));
                }
            }
            serviceFile.close();
        }

        // Initialize default services if file doesn't exist
        if (services.empty()) {
            services.push_back(Service("Haircut", 30, 25.00));
            services.push_back(Service("Hair_Wash", 15, 10.00));
            services.push_back(Service("Hair_Color", 90, 75.00));
            services.push_back(Service("Highlights", 120, 95.00));
            services.push_back(Service("Perm", 150, 85.00));
            services.push_back(Service("Styling", 45, 35.00));
        }

        // Initialize stylists
        stylists.push_back(Stylist(1, "Sarah"));
        stylists.push_back(Stylist(2, "Mike"));
        stylists.push_back(Stylist(3, "Emily"));
        stylists.push_back(Stylist(4, "David"));
    }

    void saveData() {
        // Save appointments to file
        ofstream appointmentFile("appointments.txt");
        if (appointmentFile.is_open()) {
            for (const auto& app : appointments) {
                appointmentFile << app.getAppointmentId() << " "
                               << app.getCustomerId() << " "
                               << app.getStylistId() << " "
                               << app.getServiceName() << " "
                               << app.getDate() << " "
                               << app.getTime() << " "
                               << app.getIsWalkIn() << " "
                               << app.getCost() << endl;
            }
            appointmentFile.close();
        }
    }

    // Helper function to find available stylist
    int findAvailableStylist() {
        for (auto& stylist : stylists) {
            if (stylist.getAvailability()) {
                return stylist.getId();
            }
        }
        return -1; // No available stylist
    }

    // Helper function to get service by name
    Service* getServiceByName(const string& serviceName) {
        for (auto& service : services) {
            if (service.getName() == serviceName) {
                return &service;
            }
        }
        return nullptr;
    }

    // Helper function to get stylist by ID
    Stylist* getStylistById(int id) {
        for (auto& stylist : stylists) {
            if (stylist.getId() == id) {
                return &stylist;
            }
        }
        return nullptr;
    }

public:
    // Constructor
    SalonManagementSystem() : nextCustomerId(1), nextAppointmentId(1), totalRevenue(0.0) {
        loadData();
    }

    // Destructor
    ~SalonManagementSystem() {
        saveData();
    }

    // Functionality #1: Book appointments
    void bookAppointment() {
        try {
            string customerName, phone, serviceName, date, time;
            int stylistId;
            bool isWalkIn;

            cout << "Book Appointment" << endl;
            cout << "Customer Name: ";
            cin.ignore();
            getline(cin, customerName);
            cout << "Phone Number: ";
            getline(cin, phone);

            // Add customer
            Customer newCustomer(nextCustomerId++, customerName, phone);
            customers.push_back(newCustomer);

            // Show available services
            cout << "\nAvailable Services:" << endl;
            cout << left << setw(20) << "Service" << setw(15) << "Duration" << "Price" << endl;
            cout << string(50, ' ') << endl;
            for (const auto& service : services) {
                service.display();
            }

            cout << "\nEnter service name: ";
            getline(cin, serviceName);

            Service* selectedService = getServiceByName(serviceName);
            if (!selectedService) {
                throw SalonException("Service not found");
            }

            cout << "Is this a walk-in? (1 for yes, 0 for no): ";
            cin >> isWalkIn;

            if (isWalkIn) {
                // Find available stylist for walk-in
                stylistId = findAvailableStylist();
                if (stylistId == -1) {
                    throw SalonException("No available stylists for walk-in");
                }
                date = "Today";
                time = "Now";
            } else {
                cout << "Enter date: ";
                cin >> date;
                cout << "Enter time: ";
                cin >> time;

                // Show available stylists
                cout << "\nAvailable Stylists:" << endl;
                for (const auto& stylist : stylists) {
                    if (stylist.getAvailability()) {
                        stylist.display();
                    }
                }

                cout << "Enter stylist ID: ";
                cin >> stylistId;

                if (!getStylistById(stylistId)) {
                    throw SalonException("Stylist not found");
                }
            }

            // Create appointment
            Appointment newAppointment(nextAppointmentId++, newCustomer.getId(),
                                     stylistId, serviceName, date, time,
                                     isWalkIn, selectedService->getPrice());
            appointments.push_back(newAppointment);

            // Update stylist earnings and availability
            Stylist* stylist = getStylistById(stylistId);
            if (stylist) {
                stylist->addEarnings(selectedService->getPrice());
                if (isWalkIn) {
                    stylist->setAvailability(false); // Busy with walk-in
                }
            }

            totalRevenue += selectedService->getPrice();

            cout << "\nAppointment booked successfully" << endl;
            newAppointment.display();

        } catch (const SalonException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    // Functionality #2: View all services
    void viewServices() {
        cout << "Salon Services" << endl;
        cout << left << setw(20) << "Service" << setw(15) << "Duration" << "Price" << endl;
        cout << string(50, ' ') << endl;
        for (const auto& service : services) {
            service.display();
        }
    }

    // Functionality #3: View stylists and their availability
    void viewStylists() {
        cout << "Salon Stylists" << endl;
        for (const auto& stylist : stylists) {
            stylist.display();
        }
    }

    // Functionality #4: Process walk-in customers
    void processWalkIn() {
        try {
            int availableStylistId = findAvailableStylist();
            if (availableStylistId == -1) {
                throw SalonException("No available stylists for walk-in customers");
            }

            cout << "Process Walk-in Customer" << endl;
            cout << "Available stylist found: ID " << availableStylistId << endl;

            // Show available stylist details
            Stylist* stylist = getStylistById(availableStylistId);
            if (stylist) {
                cout << "Stylist: " << stylist->getName() << endl;
                bookAppointment(); // Use existing booking system
            }

        } catch (const SalonException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    // Functionality #5: Cancel appointments
    void cancelAppointment() {
        try {
            if (appointments.empty()) {
                throw SalonException("No appointments to cancel");
            }

            cout << "Cancel Appointment" << endl;
            cout << "Current Appointments:" << endl;
            for (const auto& app : appointments) {
                app.display();
            }

            int appointmentId;
            cout << "\nEnter appointment ID to cancel: ";
            cin >> appointmentId;

            auto it = find_if(appointments.begin(), appointments.end(),
                [appointmentId](const Appointment& app) {
                    return app.getAppointmentId() == appointmentId;
                });

            if (it != appointments.end()) {
                // Free up stylist and adjust earnings
                Stylist* stylist = getStylistById(it->getStylistId());
                if (stylist) {
                    stylist->setAvailability(true);
                    // Note: In real system, you might want to handle earnings adjustment
                }

                totalRevenue -= it->getCost();
                appointments.erase(it);
                cout << "Appointment cancelled successfully" << endl;
            } else {
                throw SalonException("Appointment not found");
            }

        } catch (const SalonException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    // Functionality #6: Monitor revenue and earnings
    void viewFinancialReport() {
        cout << "Financial Report" << endl;
        cout << "Total Salon Revenue: $" << fixed << setprecision(2) << totalRevenue << endl;
        cout << "\nStylist Earnings:" << endl;
        cout << string(40, ' ') << endl;

        for (const auto& stylist : stylists) {
            cout << stylist.getName() << ": $" << fixed << setprecision(2)
                 << stylist.getTotalEarnings() << endl;
        }

        cout << "\nTotal Appointments: " << appointments.size() << endl;
        cout << "Active Customers: " << customers.size() << endl;
    }

    // Functionality #7: View all appointments (manage salon activity)
    void viewAllAppointments() {
        cout << "All Appointments" << endl;
        if (appointments.empty()) {
            cout << "No appointments scheduled." << endl;
            return;
        }

        for (const auto& app : appointments) {
            app.display();
        }
    }

    // Functionality #8: Update appointment
    void updateAppointment() {
        try {
            if (appointments.empty()) {
                throw SalonException("No appointments to update!");
            }

            cout << "Update Appointment" << endl;
            viewAllAppointments();

            int appointmentId;
            cout << "\nEnter appointment ID to update: ";
            cin >> appointmentId;

            auto it = find_if(appointments.begin(), appointments.end(),
                [appointmentId](Appointment& app) {
                    return app.getAppointmentId() == appointmentId;
                });

            if (it != appointments.end()) {
                string newDate, newTime;
                cout << "Enter new date: ";
                cin >> newDate;
                cout << "Enter new time: ";
                cin >> newTime;

                it->setDate(newDate);
                it->setTime(newTime);

                cout << "Appointment updated successfully" << endl;
                it->display();
            } else {
                throw SalonException("Appointment not found");
            }

        } catch (const SalonException& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    // Main menu system
    void displayMenu() {
        cout << "    HAIR SALON MANAGEMENT SYSTEM" << endl;
        cout << "1. Book Appointment" << endl;
        cout << "2. View Services" << endl;
        cout << "3. View Stylists" << endl;
        cout << "4. Process Walk-in Customer" << endl;
        cout << "5. Cancel Appointment" << endl;
        cout << "6. View Financial Report" << endl;
        cout << "7. View All Appointments" << endl;
        cout << "8. Update Appointment" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter your choice: ";
    }

    void run() {
        int choice;

        cout << "Welcome to Hair Salon Management System" << endl;

        do {
            displayMenu();
            cin >> choice;

            switch (choice) {
                case 1:
                    bookAppointment();
                    break;
                case 2:
                    viewServices();
                    break;
                case 3:
                    viewStylists();
                    break;
                case 4:
                    processWalkIn();
                    break;
                case 5:
                    cancelAppointment();
                    break;
                case 6:
                    viewFinancialReport();
                    break;
                case 7:
                    viewAllAppointments();
                    break;
                case 8:
                    updateAppointment();
                    break;
                case 9:
                    cout << "Thank you for using Hair Salon Management System" << endl;
                    saveData();
                    break;
                default:
                    cout << "Invalid choice, Please try again." << endl;
            }

        } while (choice != 9);
    }
};

// Main function
int main() {
    try {
        SalonManagementSystem salon;
        salon.run();
    } catch (const exception& e) {
        cout << "System Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}