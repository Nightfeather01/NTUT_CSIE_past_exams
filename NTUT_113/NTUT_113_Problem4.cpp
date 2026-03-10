#include <iostream>
#include <string>
using namespace std;

class Shape { /* Abstract Class */
protected:
    string c; // color
    int w; // weight
public:
    string getC() { return "white"; };
    virtual int getW() { return 0; }; // virtual function
    virtual int getV() = 0;// Problem 4-1: Pure virtual function definition
};

class Cube : public Shape {
private:
    int s; // side
public:
    Cube(string v1, int v2, int v3) : s(v3) { setC(v1); setW(v2); };
    void setC(string v) { c = v; };
    void setW(int v) { w = v; }
    int getS() { return s; };
    string getC() { return c; };
    string getC(Cube* o) { return c + o->getC(); }; // function overloading
    virtual int getW() { return w; }; // virtual function
    virtual int getV() { return s * s * s; };

    // Problem 4-2: Operator overloading
    Cube operator + (Cube &o) {
        return Cube(getC() + o.c, getW() + o.w, getS() + o.s);
    }
};

int main() {
    Shape* p1 = new Cube("cyan", 1, 2);
    Cube* p2 = new Cube("blue", 3, 4);
    Cube cube = Cube("red", 5, 6) + *p2;

    cout << p1->getC() << endl;          // Problem 4-3 Output = white
    cout << p1->getW() << endl;          // Problem 4-4 Output = 1
    cout << p2->getC() << endl;          // Problem 4-5 Output = blue
    cout << p2->getW() << endl;          // Problem 4-6 Output = 3 
    cout << cube.getC() << endl;         // Problem 4-7 Output = redblue
    cout << cube.getC(p2) << endl;       // Problem 4-8 Output = redblueblue
    cout << cube.getV() << endl;         // Problem 4-9 Output = 1000

    delete p1;
    delete p2;
    return 0;
}