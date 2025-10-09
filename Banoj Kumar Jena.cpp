// main.cpp
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <algorithm>

using std::string;
using std::cout;
using std::endl;
using std::vector;
using std::shared_ptr;
using std::make_shared;
using std::fixed;
using std::setprecision;


// Base Ride class

class Ride {
protected:
    string rideID;
    string pickupLocation;
    string dropoffLocation;
    double distanceKm; // distance in kilometers

public:
    // Constructor
    Ride(const string& id, const string& pickup, const string& dropoff, double distance)
        : rideID(id), pickupLocation(pickup), dropoffLocation(dropoff), distanceKm(distance) {}

    // Virtual destructor for safe polymorphic deletion
    virtual ~Ride() = default;

    // Encapsulated accessors (keeps members protected)
    string getRideID() const { return rideID; }
    string getPickup() const { return pickupLocation; }
    string getDropoff() const { return dropoffLocation; }
    double getDistanceKm() const { return distanceKm; }

    // Virtual methods to be overridden
    virtual double fare() const {
        // Default fare (can be overridden)
        const double baseRatePerKm = 1.0; // default $1 per km
        return baseRatePerKm * distanceKm;
    }

    virtual void rideDetails() const {
        cout << "RideID: " << rideID
             << " | From: " << pickupLocation
             << " -> To: " << dropoffLocation
             << " | Distance: " << distanceKm << " km"
             << " | Fare: $" << fixed << setprecision(2) << fare()
             << endl;
    }
};


// StandardRide subclass

class StandardRide : public Ride {
public:
    StandardRide(const string& id, const string& pickup, const string& dropoff, double distance)
        : Ride(id, pickup, dropoff, distance) {}

    double fare() const override {
        // Simple pricing: base fare + per km
        const double baseFare = 2.0;     // fixed base
        const double perKm = 1.2;        // $1.2 per km
        return baseFare + perKm * distanceKm;
    }

    void rideDetails() const override {
        cout << "[Standard] ";
        Ride::rideDetails();
    }
};


// PremiumRide subclass

class PremiumRide : public Ride {
public:
    PremiumRide(const string& id, const string& pickup, const string& dropoff, double distance)
        : Ride(id, pickup, dropoff, distance) {}

    double fare() const override {
        // Premium pricing: higher per-km + luxury surcharge
        const double baseFare = 5.0;      // higher fixed base
        const double perKm = 2.5;         // $2.5 per km
        const double luxurySurcharge = 3.0;
        return baseFare + perKm * distanceKm + luxurySurcharge;
    }

    void rideDetails() const override {
        cout << "[Premium]  ";
        Ride::rideDetails();
    }
};


// Driver class

class Driver {
private:
    string driverID;
    string name;
    double rating; // average rating
    vector<shared_ptr<Ride>> assignedRides; // encapsulated: private

public:
    Driver(const string& id, const string& name_, double rating_)
        : driverID(id), name(name_), rating(rating_) {}

    // Encapsulated method to add ride
    void addRide(const shared_ptr<Ride>& ride) {
        assignedRides.push_back(ride);
    }

    // Returns number of completed rides
    size_t getNumRides() const {
        return assignedRides.size();
    }

    // Accessor for driver info
    void getDriverInfo() const {
        cout << "DriverID: " << driverID << " | Name: " << name
             << " | Rating: " << fixed << setprecision(2) << rating
             << " | Assigned Rides: " << assignedRides.size() << endl;
    }

    // Print assigned rides and total earnings
    void printAssignedRidesAndEarnings() const {
        cout << "---- Rides completed by " << name << " ----" << endl;
        double total = 0.0;
        for (const auto& r : assignedRides) {
            r->rideDetails();
            total += r->fare();
        }
        cout << "Total earnings (approx): $" << fixed << setprecision(2) << total << endl;
    }
};


// Rider class

class Rider {
private:
    string riderID;
    string name;
    vector<shared_ptr<Ride>> requestedRides; // encapsulated

public:
    Rider(const string& id, const string& name_) : riderID(id), name(name_) {}

    // Rider requests a ride
    void requestRide(const shared_ptr<Ride>& ride) {
        requestedRides.push_back(ride);
    }

    // View ride history
    void viewRides() const {
        cout << "---- Ride history for " << name << " ----" << endl;
        if (requestedRides.empty()) {
            cout << "No rides found." << endl;
            return;
        }
        for (const auto& r : requestedRides) {
            r->rideDetails();
        }
    }

    void getRiderInfo() const {
        cout << "RiderID: " << riderID << " | Name: " << name
             << " | Requested Rides: " << requestedRides.size() << endl;
    }
};


// Demo main: show polymorphism

int main() {
    cout << "=== Ride Sharing System Demo ===" << endl << endl;

    // Create drivers and riders
    Driver d1("D100", "Arjun Kumar", 4.82);
    Rider r1("R200", "Priya Sharma");

    // Create some rides (polymorphic pointers)
    shared_ptr<Ride> ride1 = make_shared<StandardRide>("RID001", "MG Road", "Tech Park", 12.5);
    shared_ptr<Ride> ride2 = make_shared<PremiumRide>("RID002", "Airport", "Downtown Hotel", 22.0);
    shared_ptr<Ride> ride3 = make_shared<StandardRide>("RID003", "Mall", "Cinema", 4.2);

    // Demonstrate polymorphism: store different ride types in a single container
    vector<shared_ptr<Ride>> rides;
    rides.push_back(ride1);
    rides.push_back(ride2);
    rides.push_back(ride3);

    cout << "-- Polymorphic calls to fare() and rideDetails() --" << endl;
    for (const auto& r : rides) {
        // Calls overridden fare() and rideDetails() based on actual type
        r->rideDetails();
    }
    cout << endl;

    // Rider requests rides (encapsulation: requestedRides is private)
    r1.requestRide(ride1);
    r1.requestRide(ride3);
    r1.getRiderInfo();
    r1.viewRides();
    cout << endl;

    // Driver accepts/completes rides (encapsulation: assignedRides is private)
    d1.addRide(ride1);
    d1.addRide(ride2);
    d1.getDriverInfo();
    d1.printAssignedRidesAndEarnings();
    cout << endl;

    // Demonstrate polymorphism again: total fare computation from heterogeneous list
    double totalAllFares = 0.0;
    for (const auto& r : rides) totalAllFares += r->fare();
    cout << "Total fares across all stored rides: $" << fixed << setprecision(2) << totalAllFares << endl;

    cout << endl << "=== End of Demo ===" << endl;
    return 0;
}
