#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <mutex>
#include <stdexcept>
using namespace std;

enum VehicleType {
    BIKE,
    CAR,
    TRUCK
};

class Vehicle {
public:
    virtual string getVehicleNumber() = 0;
    virtual VehicleType getVehicleType() = 0;
    virtual ~Vehicle() {}
};

class Car : public Vehicle {
private:
    string carNumber;
public:
    Car(string vehicleNumber) {
        this->carNumber = vehicleNumber;
    }
    string getVehicleNumber() override {
        return carNumber;
    }
    VehicleType getVehicleType() override {
        return CAR;
    }
};

class Bike : public Vehicle {
private:
    string bikeNumber;
public:
    Bike(string vehicleNumber) {
        this->bikeNumber = vehicleNumber;
    }
    string getVehicleNumber() override {
        return bikeNumber;
    }
    VehicleType getVehicleType() override {
        return BIKE;
    }
};

class Truck: public Vehicle{
    private:
    string truckNumber;
public:
    Truck(string vehicleNumber) {
        this->truckNumber = vehicleNumber;
    }
    string getVehicleNumber() override {
        return truckNumber;
    }
    VehicleType getVehicleType() override {
        return TRUCK;
    }
};


class ParkingSpot {
private:
    string id;
    VehicleType vehicleType;
    Vehicle* vehicle;
    mutex mtx;

public:
    ParkingSpot(string id, VehicleType vehicleType) {
        this->id = id;
        this->vehicleType = vehicleType;
        this->vehicle = nullptr;
    }

    bool parkVehicle(Vehicle* vehicle) {
        lock_guard<mutex> lock(mtx);

        if (this->vehicle == nullptr &&
            this->vehicleType == vehicle->getVehicleType()) {
            this->vehicle = vehicle;
            return true;
        }

        return false;
    }

    void removeVehicle() {
        lock_guard<mutex> lock(mtx);
        this->vehicle = nullptr;
    }

    bool isSpotAvailable() {
        lock_guard<mutex> lock(mtx);
        return this->vehicle == nullptr;
    }

    string getId() {
        return this->id;
    }

    VehicleType getVehicleType() {
        return this->vehicleType;
    }
};

class Ticket {
private:
    string ticketId;
    ParkingSpot* spot;
    Vehicle* vehicle;
    time_t entryTime;

    time_t exitTime;
    double charges;
public:
    Ticket(ParkingSpot* spot, Vehicle* vehicle) {
        static int counter = 0;
        this->ticketId = "T" + to_string(++counter);
        this->spot = spot;
        this->vehicle = vehicle;
        this->entryTime = time(nullptr);
        this->exitTime = 0;
        this->charges = 0;
    }

    void closeTicket(double charges) {
        this->charges = charges;
    }

    // Setters
    void setExitTime(time_t exitTime) {
        this->exitTime = exitTime;
    }

    // Getters.
    string getTicketId() {
        return ticketId;
    }
    ParkingSpot* getSpot() {
        return spot;
    }
    Vehicle* getVehicle() {
        return vehicle;
    }
    time_t getEntryTime() {
        return entryTime;
    }
    time_t getExitTime() {
        return exitTime;
    }
    double getCharges() {
        return charges;
    }
};

class PricingStrategy {
public:
    virtual double calculatePrice(Ticket* ticket) = 0;
    virtual ~PricingStrategy() {}
};

class HourlyPricingStrategy : public PricingStrategy {
private:
    double ratePerHour;
public:
    HourlyPricingStrategy(double rate) {
        this->ratePerHour = rate;
    }

    double calculatePrice(Ticket* ticket) override {
        long hours = (long)(
            difftime(ticket->getExitTime(), ticket->getEntryTime()) / 3600
        );

        return max(hours, 1L) * ratePerHour;
    }
};

class ParkingFloor {
private:
    string floorId;
    vector<ParkingSpot*> parkingSpots;
public:
    ParkingFloor(string floorId, vector<ParkingSpot*> parkingSpots){
        this->floorId = floorId;
        this->parkingSpots = parkingSpots;
    }
    vector<ParkingSpot*> getParkingSpots() {
        return parkingSpots;
    }
    string getFloorId() {
        return floorId;
    }
};

// ParkingLotService was not in the Java code, this is a simple version.
class ParkingLotService {
private:
    vector<ParkingFloor*> floors;
    PricingStrategy* strategy;
public:
    ParkingLotService(vector<ParkingFloor*> floors, PricingStrategy* strategy){
        this->floors = floors;
        this->strategy = strategy;
    }
    Ticket* parkVehicle(Vehicle* vehicle) {
        for (ParkingFloor* floor : floors) {
            for (ParkingSpot* spot : floor->getParkingSpots()) {
                if (spot->parkVehicle(vehicle)) {
                    return new Ticket(spot, vehicle);
                }
            }
        }
        throw runtime_error("No parking spot available");
    }

    double unparkVehicle(Ticket* ticket) {
        ticket->setExitTime(time(nullptr));
        double charges = strategy->calculatePrice(ticket);
        ticket->closeTicket(charges);
        ticket->getSpot()->removeVehicle();
        return charges;
    }
};

class ParkingLotApplication {
private:
    ParkingLotService* service;
public:
    ParkingLotApplication(ParkingLotService* service){
        this->service = service;
    }

    Ticket* parkVehicle(Vehicle* vehicle) {
        return service->parkVehicle(vehicle);
    }

    double unparkVehicle(Ticket* ticket) {
        return service->unparkVehicle(ticket);
    }
};

int main() {
    ParkingSpot spot1("00-S1", CAR);
    ParkingSpot spot2("01-S2", BIKE);

    ParkingFloor groundFloor("Ground", {&spot1});
    ParkingFloor firstFloor("First", {&spot2});

    // Create pricing strategy.
    HourlyPricingStrategy strategy(20);

    ParkingLotService service({&groundFloor, &firstFloor}, &strategy);
    ParkingLotApplication application(&service);

    // create vehicles to park
    Bike bike("ABC01");
    Car car("ABC02");

    // park bike
    Ticket* bikeTicket = application.parkVehicle(&bike);
    cout << "Bike Parked at spot: " << bikeTicket->getSpot()->getId() << endl;

    // park car
    Ticket* carTicket = application.parkVehicle(&car);
    cout << "Car Parked at spot: " << carTicket->getSpot()->getId() << endl;

    // Unparking vehicles.
    cout << "Fare: " << application.unparkVehicle(bikeTicket) << endl;
    cout << "Fare: " << application.unparkVehicle(carTicket) << endl;

    delete bikeTicket;
    delete carTicket;
    return 0;
}