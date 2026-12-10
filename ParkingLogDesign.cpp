
#include <bits/stdc++.h>
using namespace std;

// =====================================================
// ENUMS
// =====================================================

enum class VehicleType {
    MOTORCYCLE,
    CAR,
    TRUCK
};

enum class SpotType {
    MOTORCYCLE,
    COMPACT,
    LARGE
};

// =====================================================
// VEHICLE CLASS
// =====================================================

class Vehicle {
private:
    string license;
    VehicleType type;

public:
    Vehicle(string license, VehicleType type) {
        this->license = license;
        this->type = type;
    }

    VehicleType getType() {
        return type;
    }

    string getLicense() {
        return license;
    }
};

class ParkingSpot {
private:
    string spotId;
    bool isOccupied;
    Vehicle* vehicle;
    SpotType type;

public:
    ParkingSpot(string spotId, SpotType type) {
        this->spotId = spotId;
        this->type = type;
        this->isOccupied = false;
        this->vehicle = nullptr;
    }

    bool parkVehicle(Vehicle* vehicle) {
        if (isOccupied || vehicle == nullptr) {
            return false;
        }
        this->vehicle = vehicle;
        isOccupied = true;

        return true;
    }

    void unparkVehicle() {
        vehicle = nullptr;
        isOccupied = false;
    }

    bool isAvailable() {
        return !isOccupied;
    }

    SpotType getType() {
        return type;
    }

    string getSpotId() {
        return spotId;
    }
};

class ParkingFloor {
private:
    int floorNumber;
    map<SpotType, vector<ParkingSpot*>> spots;
    map<SpotType, int> freeSpots;
public:
    ParkingFloor(int floorNumber) {
        this->floorNumber = floorNumber;
    }

    void addSpot(ParkingSpot* spot) {
        spots[spot->getType()].push_back(spot);
        freeSpots[spot->getType()]++;
    }

    vector<SpotType> getPreferredSpots(VehicleType type) {

        if (type == VehicleType::MOTORCYCLE) {
            return {
                SpotType::MOTORCYCLE,
                SpotType::COMPACT,
                SpotType::LARGE
            };
        }

        if (type == VehicleType::CAR) {
            return {
                SpotType::COMPACT,
                SpotType::LARGE
            };
        }

        return {
            SpotType::LARGE
        };
    }

    ParkingSpot* findSpot(VehicleType type) {
        vector<SpotType> preferredSpots = getPreferredSpots(type);
        for (SpotType spotType : preferredSpots) {
            for (ParkingSpot* spot : spots[spotType]) {
                if (spot->isAvailable()) {
                    return spot;
                }
            }
        }

        return nullptr;
    }

    bool parkVehicle(Vehicle* vehicle) {
        if (vehicle == nullptr) {
            return false;
        }
        ParkingSpot* spot = findSpot(vehicle->getType());
        if (spot == nullptr) {
            return false;
        }
        if (spot->parkVehicle(vehicle)) {
            freeSpots[spot->getType()]--;
            cout << "\nVehicle parked successfully!\n";
            cout << "License: "<< vehicle->getLicense() << endl;
            cout << "Floor: "<< floorNumber << endl;
            cout << "Spot ID: "<< spot->getSpotId() << endl;
            return true;
        }

        return false;
    }

    // Unpark vehicle using license number
    bool unparkVehicle(string license) {
        for (auto& entry : spots) {
            for (ParkingSpot* spot : entry.second) {
                // Findoccupied spot belonging to this vehicle
                if (!spot->isAvailable()) {
                    // We need access to the parked vehicle's license.
                    // Use getVehicle() from ParkingSpot.
                    Vehicle* vehicle = spot->getVehicle();
                    if (vehicle != nullptr &&
                        vehicle->getLicense() == license) {
                        spot->unparkVehicle();
                        freeSpots[spot->getType()]++;
                        cout << "\nVehicle unparked successfully!\n";
                        cout << "License: " << license << endl;
                        return true;
                    }
                }
            }
        }   
        cout << "\nVehicle not found!\n";
        return false;
    }

    int getFreeSpots() {
        int total = 0;
        for (auto& entry : freeSpots) {
            total += entry.second;
        }

        return total;
    }
};

// =====================================================
// PARKING LOT CLASS (SINGLETON)
// =====================================================

class ParkingLot {
private:
    string id;
    vector<ParkingFloor*> levels;
    static ParkingLot* instance;
public:
    static ParkingLog* getInstance(){
        
        if (instance == nullptr) {
            instance = new ParkingLot();
        }
        return instance;
    }

    void addFloor(int floorNumber) {
        ParkingFloor* floor = new ParkingFloor(floorNumber);
        levels.push_back(floor);
    }

    void addParkingSpot(int floorIndex, ParkingSpot* spot) {
        if (floorIndex >= 0 && floorIndex < levels.size()) {
            levels[floorIndex]->addSpot(spot);
        }
        else {
            delete spot;
        }
    }

    void parkVehicle(Vehicle* vehicle) {
        for (ParkingFloor* floor : levels) {
            if (floor->parkVehicle(vehicle)) {
                cout << "Vehicle parked successfully lot is full!"<<endl;
                return;
            }
        }
        cout << "\nParking lot is full!\n";
        return false;
    }

    void unparkVehicle(string license) {
        for (ParkingFloor* floor : levels) {
            if (floor->unparkVehicle(license)) {
                cout<<"Unparked vehicle successfully!"<<endl;
                return;
            }
        }
    }

    int getAvailableSpots() {
        int total = 0;
        for (ParkingFloor* floor : levels) {
            total += floor->getFreeSpots();
        }
        return total;
    }
};


int main() {
    ParkingLot& parkingLot = ParkingLot::getInstance();
    // Create floors
    parkingLot.addFloor(1);
    parkingLot.addFloor(2);

    // Add spots to Floor 1
    parkingLot.addParkingSpot(
        0, new ParkingSpot("S1", SpotType::MOTORCYCLE)
    );

    parkingLot.addParkingSpot(
        0, new ParkingSpot("S2", SpotType::COMPACT)
    );

    parkingLot.addParkingSpot(
        0, new ParkingSpot("S3", SpotType::LARGE)
    );

    // Add spots to Floor 2
    parkingLot.addParkingSpot(
        1, new ParkingSpot("S4", SpotType::COMPACT)
    );

    parkingLot.addParkingSpot(
        1, new ParkingSpot("S5", SpotType::LARGE)
    );

    // Create vehicles
    Vehicle car("WB-01-1234", VehicleType::CAR);

    Vehicle bike("WB-02-5678", VehicleType::MOTORCYCLE);

    Vehicle truck("WB-03-9999", VehicleType::TRUCK);

    // Park vehicles
    parkingLot.parkVehicle(&car);

    parkingLot.parkVehicle(&bike);

    parkingLot.parkVehicle(&truck);

    // Display available spots
    cout << "\nAvailable Spots: "
         << parkingLot.getAvailableSpots() << endl;

    // Unpark vehicles
    parkingLot.unparkVehicle("WB-01-1234");

    parkingLot.unparkVehicle("WB-02-5678");

    // Display available spots again
    cout << "\nAvailable Spots: "
         << parkingLot.getAvailableSpots() << endl;

    return 0;
}
