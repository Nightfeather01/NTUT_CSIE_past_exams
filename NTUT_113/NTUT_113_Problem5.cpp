#include <vector>
#include <iostream>
#include <string>
using namespace std;

class Vehicle {
private:
    int rentPrice;
protected:
    int GetRentPrice() const { return this->rentPrice; }
public:
    void SetRentPrice(int _rentPrice) {
        if (_rentPrice < 0) throw string("not be negative");
        this->rentPrice = _rentPrice;
    }
    Vehicle(int _rentPrice) { SetRentPrice(_rentPrice); }
    virtual int Rent(int hour) = 0;
    virtual ~Vehicle() {}
};

class UBicycle final : public Vehicle {
public:
    UBicycle(int rentPrice) : Vehicle(rentPrice) {}
    UBicycle& operator = (const UBicycle& bicycle) {
        this->SetRentPrice(bicycle.GetRentPrice());
        return *this;
    }
    int Rent(int hour) override { return GetRentPrice() * hour; }
    ~UBicycle() {}
};

class EBicycle final : public Vehicle {
private:
    int battery;
public:
    EBicycle(int rentPrice, int battery) : Vehicle(rentPrice) {
        this->battery = battery;
    }

    // Problem 5-1: Battery fee calculation
    int GetChargeFee() { return battery * 5; } // Based on test01 output, factor is 5

    // Problem 5-2: Total rent for EBicycle
    int Rent(int hour) override {
        return GetRentPrice() * hour + GetChargeFee();
    }

    EBicycle& operator = (const EBicycle& bicycle) {
        this->SetRentPrice(bicycle.GetRentPrice());
        this->battery = bicycle.battery;
        return *this;
    }
    ~EBicycle() {}
};

class ParkingSystem {
private:
    vector<Vehicle*> vehicles;// Problem 5-3
public:
    ParkingSystem(vector<Vehicle*>& vehicles) { this->vehicles = vehicles; }
    ~ParkingSystem() {}

    int GetTotalRentPrice(int hour) {// Problem 5-4
        int total = 0;
        for (int i = 0; i < vehicles.size(); i++)
            total += vehicles[i]-> Rent(hour);// Problem 5-5
        return total;
    }
};

void test01() {
    EBicycle* eBil = new EBicycle(10, 5);
    UBicycle* uBil = new UBicycle(5);
    vector<Vehicle*> vehicles = { eBil, uBil };
    ParkingSystem parkingSystem(vehicles);
    cout << parkingSystem.GetTotalRentPrice(5) << ", ";
    cout << parkingSystem.GetTotalRentPrice(10) << endl;
    delete eBil;
    delete uBil;
}

void test02() {
    EBicycle* eBil = new EBicycle(15, 1);
    UBicycle* uBil = new UBicycle(10);
    UBicycle uBi2 = *uBil; // Using copy
    vector<Vehicle*> vehicles = { eBil, uBil, &uBi2 };
    ParkingSystem parkingSystem(vehicles);

    cout << parkingSystem.GetTotalRentPrice(1) << endl; // Problem 5-6 Output = 200

    try {
        UBicycle* uBi3 = new UBicycle(-5);
    }
    catch (string e) {
        cout << e << endl; // Problem 5-7 Output = not be negative
    }
    delete eBil;
    delete uBil;
}

int main() {
    test01();
    test02();
    return 0;
}