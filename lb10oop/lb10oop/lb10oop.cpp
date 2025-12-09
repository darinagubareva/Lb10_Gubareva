#include <iostream>
#include <cmath>
#include <stdexcept>
#include <locale>
#include <windows.h>

using namespace std;

class Triangle {
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual double median(int side) const = 0;
    virtual double midLineParallelToSide(int side) const = 0;
    virtual void print() const = 0;
    virtual ~Triangle() {}
};

class TriangleByVertices : public Triangle {
private:
    double x1, y1, x2, y2, x3, y3;

    double sideLength(double xa, double ya, double xb, double yb) const {
        return sqrt((xb - xa) * (xb - xa) + (yb - ya) * (yb - ya));
    }

    double getSide(int side) const {
        if (side == 1) return sideLength(x2, y2, x3, y3);
        if (side == 2) return sideLength(x1, y1, x3, y3);
        if (side == 3) return sideLength(x1, y1, x2, y2);
        throw invalid_argument("Неправильний номер сторони");
    }

public:
    TriangleByVertices(double x1, double y1, double x2, double y2, double x3, double y3)
        : x1(x1), y1(y1), x2(x2), y2(y2), x3(x3), y3(y3) {
    }

    double area() const override {
        return abs((x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2.0);
    }

    double perimeter() const override {
        return getSide(1) + getSide(2) + getSide(3);
    }

    double median(int side) const override {
        double a, b, c;
        if (side == 1) {
            a = getSide(1);
            b = getSide(2);
            c = getSide(3);
        }
        else if (side == 2) {
            a = getSide(2);
            b = getSide(1);
            c = getSide(3);
        }
        else if (side == 3) {
            a = getSide(3);
            b = getSide(1);
            c = getSide(2);
        }
        else {
            throw invalid_argument("Неправильний номер сторони");
        }
        return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
    }

    double midLineParallelToSide(int side) const override {
        return getSide(side) / 2.0;
    }

    void print() const override {
        cout << "Трикутник за вершинами: (" << x1 << "," << y1 << "), ("
            << x2 << "," << y2 << "), (" << x3 << "," << y3 << ")" << endl;
    }
};

class TriangleBySides : public Triangle {
private:
    double a, b, c;

public:
    TriangleBySides(double side1, double side2, double side3)
        : a(side1), b(side2), c(side3) {
        if (a + b <= c || a + c <= b || b + c <= a || a <= 0 || b <= 0 || c <= 0) {
            throw invalid_argument("Сторони не утворюють трикутник");
        }
    }

    double area() const override {
        double p = (a + b + c) / 2.0;
        return sqrt(p * (p - a) * (p - b) * (p - c));
    }

    double perimeter() const override {
        return a + b + c;
    }

    double median(int side) const override {
        if (side == 1) return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
        if (side == 2) return 0.5 * sqrt(2 * a * a + 2 * c * c - b * b);
        if (side == 3) return 0.5 * sqrt(2 * a * a + 2 * b * b - c * c);
        throw invalid_argument("Неправильний номер сторони");
    }

    double midLineParallelToSide(int side) const override {
        if (side == 1) return a / 2.0;
        if (side == 2) return b / 2.0;
        if (side == 3) return c / 2.0;
        throw invalid_argument("Неправильний номер сторони");
    }

    void print() const override {
        cout << "Трикутник за сторонами: a=" << a << ", b=" << b << ", c=" << c << endl;
    }

protected:
    double getA() const { return a; }
    double getB() const { return b; }
    double getC() const { return c; }
};

class TriangleByMedians : public TriangleBySides {
public:
    TriangleByMedians(double m1, double m2, double m3)
        : TriangleBySides(
            (2.0 / 3.0)* sqrt(2 * m2 * m2 + 2 * m3 * m3 - m1 * m1),
            (2.0 / 3.0)* sqrt(2 * m1 * m1 + 2 * m3 * m3 - m2 * m2),
            (2.0 / 3.0)* sqrt(2 * m1 * m1 + 2 * m2 * m2 - m3 * m3)
        ) {
    }

    void print() const override {
        cout << "Трикутник, побудований за медіанами" << endl;
        TriangleBySides::print();
    }
};

class RightTriangle : public TriangleBySides {
private:
    bool isRight() const {
        double side1 = getA();
        double side2 = getB();
        double side3 = getC();

        double a = side1, b = side2, c = side3;

        if (a > c) { double temp = a; a = c; c = temp; }
        if (b > c) { double temp = b; b = c; c = temp; }
        if (a > b) { double temp = a; a = b; b = temp; }

        double diff = c * c - (a * a + b * b);
        return diff > -0.0001 && diff < 0.0001;
    }

public:
    RightTriangle(double side1, double side2, double side3)
        : TriangleBySides(side1, side2, side3) {
        if (!isRight()) {
            throw invalid_argument("Трикутник не є прямокутним");
        }
    }

    double inscribedRadius() const {
        double a = getA(), b = getB(), c = getC();

        double side1 = a, side2 = b, side3 = c;
        if (side1 > side3) { double temp = side1; side1 = side3; side3 = temp; }
        if (side2 > side3) { double temp = side2; side2 = side3; side3 = temp; }
        if (side1 > side2) { double temp = side1; side1 = side2; side2 = temp; }

        return (side1 + side2 - side3) / 2.0;
    }

    double circumscribedRadius() const {
        double a = getA(), b = getB(), c = getC();

        double side1 = a, side2 = b, side3 = c;
        if (side1 > side3) { double temp = side1; side1 = side3; side3 = temp; }
        if (side2 > side3) { double temp = side2; side2 = side3; side3 = temp; }
        if (side1 > side2) { double temp = side1; side1 = side2; side2 = temp; }

        return side3 / 2.0;
    }

    void print() const override {
        cout << "Прямокутний трикутник: ";
        TriangleBySides::print();
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "ukrainian");

    try {
        TriangleByVertices t1(0, 0, 3, 0, 0, 4);
        t1.print();
        cout << "Площа: " << t1.area() << endl;
        cout << "Периметр: " << t1.perimeter() << endl;
        cout << "Медіана до сторони 1: " << t1.median(1) << endl;
        cout << "Середня лінія || стороні 1: " << t1.midLineParallelToSide(1) << endl;

        cout << endl;

        TriangleBySides t2(3, 4, 5);
        t2.print();
        cout << "Площа: " << t2.area() << endl;
        cout << "Медіана до сторони 2: " << t2.median(2) << endl;

        cout << endl;

        TriangleByMedians t3(3.0, 4.0, 5.0);
        t3.print();
        cout << "Площа: " << t3.area() << endl;

        cout << endl;

        RightTriangle rt(3, 4, 5);
        rt.print();
        cout << "Радіус вписаного кола: " << rt.inscribedRadius() << endl;
        cout << "Радіус описаного кола: " << rt.circumscribedRadius() << endl;

    }
    catch (const exception& e) {
        cerr << "Помилка: " << e.what() << endl;
    }

    system("pause");
    return 0;
}