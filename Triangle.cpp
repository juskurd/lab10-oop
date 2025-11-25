#include <iostream>
#include <cmath>
#include <Windows.h>
using namespace std;

class Triangle {
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual double median() const = 0;
    virtual ~Triangle() {}
};

class TriangleSides : public Triangle {
protected:
    double a, b, c;
public:
    TriangleSides(double x, double y, double z) : a(x), b(y), c(z) {}

    double perimeter() const override { return a + b + c; }

    double area() const override {
        double p = perimeter() / 2.0;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }

    double median() const override {
        return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
    }
};

class TriangleCoord : public Triangle {
    double x1, y1, x2, y2, x3, y3;
    double dist(double x1, double y1, double x2, double y2) const {
        return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    }
public:
    TriangleCoord(double a1, double b1, double a2, double b2, double a3, double b3)
        : x1(a1), y1(b1), x2(a2), y2(b2), x3(a3), y3(b3) {
    }

    double area() const override {
        return 0.5 * fabs(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
    }

    double perimeter() const override {
        return dist(x1, y1, x2, y2) + dist(x2, y2, x3, y3) + dist(x1, y1, x3, y3);
    }

    double median() const override {
        double sa = dist(x2, y2, x3, y3);
        double sb = dist(x1, y1, x3, y3);
        double sc = dist(x1, y1, x2, y2);
        return 0.5 * sqrt(2 * sb * sb + 2 * sc * sc - sa * sa);
    }
};

class TriangleMedians : public TriangleSides {
public:
    TriangleMedians(double m1, double m2, double m3)
        : TriangleSides(
            (2.0 / 3)* sqrt(2 * m2 * m2 + 2 * m3 * m3 - m1 * m1),
            (2.0 / 3)* sqrt(2 * m1 * m1 + 2 * m3 * m3 - m2 * m2),
            (2.0 / 3)* sqrt(2 * m1 * m1 + 2 * m2 * m2 - m3 * m3)
        ) {
    }
};

double midline(const Triangle* t, double side) {
    return (t->perimeter() - side) / 2.0;
}

class RightTriangle : public TriangleSides {
public:
    RightTriangle(double k1, double k2)
        : TriangleSides(k1, k2, sqrt(k1* k1 + k2 * k2)) {
    }

    double area() const override { return 0.5 * a * b; }

    void radii(double& r, double& R) const {
        r = (a + b - c) / 2.0;
        R = c / 2.0;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    TriangleCoord tc(0, 0, 6, 0, 0, 8);
    TriangleMedians tm(5, 5, 6);
    RightTriangle rt(3, 4);

    Triangle* arr[] = { &tc, &tm, &rt };

    for (int i = 0; i < 3; i++) {
        cout << "Трикутник " << i + 1 << endl;
        cout << "Площа = " << arr[i]->area() << endl;
        cout << "Периметр = " << arr[i]->perimeter() << endl;
        cout << "Медіана = " << arr[i]->median() << endl << endl;
    }

    cout << "Середня лінія, паралельна стороні 5: " << midline(&rt, 5) << endl;

    double r, R;
    rt.radii(r, R);
    cout << "\nПрямокутний 3-4-5:\n";
    cout << "r = " << r << endl;
    cout << "R = " << R << endl;

    return 0;
}