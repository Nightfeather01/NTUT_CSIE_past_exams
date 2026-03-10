#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

template <class T>
class Box {
private:
    T content;
    // Problem 5-1
    static int boxCount;
public:
    // Problem 5-2
    Box(T c) : content(c) { boxCount++; }
    T getContent() const { return content; }
    static int getCount() { return boxCount; }
    ~Box() { boxCount--; }
};

template <class T>
int Box<T>::boxCount = 0;

class Shape {
protected:
    // Problem 5-3
    string name;
public:
    Shape(string n) : name(n) {}
    virtual string getName() const = 0;
    virtual ~Shape() {}
};

class Square : public Shape {
private:
    int side;
public:
    Square(string n, int s) : Shape(n), side(s) {}
    string getName() const override { return "C:" + name; }
    int getArea() const { return side * side; }
};

class Rectangle : public Shape {
private:
    int length, width;
public:
    Rectangle() : Shape("d"), length(1), width(1) {}
    Rectangle(string n, int l, int w) : Shape(n), length(l), width(w) {}
    string getName() const override { return "R:" + name; }
    double getArea() const { return (double)length * width; }
};

int main() {
    try {
        Box<Square> sBox1(Square("S1", 3));
        Box<Square> sBox2(Square("S2", 2));
        Box<Rectangle> rBox(Rectangle("R1", 4, 5));
        Rectangle rect;

        cout << "RName: " << rect.getName() << endl;//Problem 5-4 Ourput = RName: R:d
        cout << "RArea: " << rect.getArea() << endl;// Problem 5-5 Output = RArea: 1
        cout << "SArea: " << sBox1.getContent().getArea() << endl;// Problem 5-6 Output = SArea: 9
        cout << "RArea: " << rBox.getContent().getArea() << endl;// Problem 5-7 Output = RArea: 20
        cout << "sBoxes: " << Box<Square>::getCount() << endl;// Problem 5-8 Output = sBoxes: 2
        cout << "rBoxes: " << Box<Rectangle>::getCount() << endl;// Problem 5-9 Output = rBoxes: 1

        Square square = sBox1.getContent();
        Rectangle rectangle = rBox.getContent();
        vector<Shape*> shapes = { &square, &rectangle };

        for (auto shape : shapes) cout << shape->getName() << endl;
        // Problem 5-10 Output = 
        // C:S1
        // R:R1
        cout << shapes.at(2)->getName() << endl;// Problem 5-11 Output = E: Out of Index

    }
    catch (const exception& e) {
        cout << "E: " << "Out of Index" << endl;
    }
    return 0;
}