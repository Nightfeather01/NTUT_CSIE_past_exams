#include <iostream>
#include <vector>
using namespace std;

class Product {
protected:
    int value;
public:
    Product(int v) : value(v) { value += 10; }
    // Problem 4-1: Pure virtual function declaration
    virtual int computeTax() = 0;/* Problem 4-1 */
    int getValue() {
        return computeTax() + 30;/* Problem 4-2 */
    }
};

class Food : public Product {
public:
    Food(int v) : Product(v) { value += 10; }
    int computeTax() override {
        return value * 2;/* Problem 4-3 */
    }
};

class House : public Product {
public:
    House(int v) : Product(v) {}
    int computeTax() override {
        return value * 0.2 + 10;/* Problem 4-4 */
    }
};

class Car : public Product {
public:
    Car(int v) : Product(v) {}
    int computeTax() override {
        return value % 80 - 18;/* Problem 4-5 */
    }
};

// Problem 4-6: Function parameter
int sumOfComputes(const vector<Product*>& objects) {/* Problem 4-6 */
    int sum = 0;
    for (const auto& obj : objects) {
        // Problem 4-7: Summation logic
        sum += obj->computeTax();/* Problem 4-7 */
    }
    return sum;
}

int main() {
    Food f1(10), f2(20);
    House h1(20), h2(30);
    Car c1(30), c2(10);
    vector<Product*> objects = { &f1, &h1, &c1 };

    cout << f1.computeTax() << endl;  // Output is 60
    cout << h1.computeTax() << endl;  // Output is 16
    cout << c1.computeTax() << endl;  // Output is 22
    cout << f1.getValue() << endl;    // Output is 90
    cout << sumOfComputes(objects) << endl; // Output is 98

    // Answer targets
    cout << f2.computeTax() << endl;  // Problem 4-8 = 80
    cout << h2.computeTax() << endl;  // Problem 4-9 = 18
    cout << c2.computeTax() << endl;  // Problem 4-10 = 2
    cout << f2.getValue() << endl;    // Problem 4-11 = 110

    return 0;
}