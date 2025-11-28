#include <iostream>
#include <fstream>
using namespace std;

class Shape {
public:
    virtual ~Shape() = default;
    virtual int getType() const = 0;
    virtual void print() const = 0;
    virtual void write(fstream& fs) const = 0;
};

class Circle : public Shape {
private:
    int r, x, y;
public:
    Circle(int r = 0, int x = 0, int y = 0) : r(r), x(x), y(y) {}
    int getType() const override { return 1; }
    void print() const override {
        cout << "Circle: r=" << r << " x=" << x << " y=" << y << endl;
    }
    void write(fstream& fs) const override {
        int t = 1;
        fs.write((char*)&t, sizeof(int));
        fs.write((char*)&r, sizeof(int));
        fs.write((char*)&x, sizeof(int));
        fs.write((char*)&y, sizeof(int));
    }
    static Circle read(fstream& fs) {
        int r, x, y;
        fs.read((char*)&r, sizeof(int));
        fs.read((char*)&x, sizeof(int));
        fs.read((char*)&y, sizeof(int));
        return Circle(r, x, y);
    }
};

class Rectangle : public Shape {
private:
    int x, y, w, h;
public:
    Rectangle(int x = 0, int y = 0, int w = 0, int h = 0)
        : x(x), y(y), w(w), h(h) {
    }
    int getType() const override { return 2; }
    void print() const override {
        cout << "Rectangle: x=" << x << " y=" << y
            << " w=" << w << " h=" << h << endl;
    }
    void write(fstream& fs) const override {
        int t = 2;
        fs.write((char*)&t, sizeof(int));
        fs.write((char*)&x, sizeof(int));
        fs.write((char*)&y, sizeof(int));
        fs.write((char*)&w, sizeof(int));
        fs.write((char*)&h, sizeof(int));
    }
    static Rectangle read(fstream& fs) {
        int x, y, w, h;
        fs.read((char*)&x, sizeof(int));
        fs.read((char*)&y, sizeof(int));
        fs.read((char*)&w, sizeof(int));
        fs.read((char*)&h, sizeof(int));
        return Rectangle(x, y, w, h);
    }
};

class Triangle : public Shape {
private:
    int x1, y1, x2, y2, x3, y3;
public:
    Triangle(int x1 = 0, int y1 = 0, int x2 = 0, int y2 = 0, int x3 = 0, int y3 = 0)
        : x1(x1), y1(y1), x2(x2), y2(y2), x3(x3), y3(y3) {
    }
    int getType() const override { return 3; }
    void print() const override {
        cout << "Triangle: "
            << x1 << "," << y1 << " "
            << x2 << "," << y2 << " "
            << x3 << "," << y3 << endl;
    }
    void write(fstream& fs) const override {
        int t = 3;
        fs.write((char*)&t, sizeof(int));
        fs.write((char*)&x1, sizeof(int));
        fs.write((char*)&y1, sizeof(int));
        fs.write((char*)&x2, sizeof(int));
        fs.write((char*)&y2, sizeof(int));
        fs.write((char*)&x3, sizeof(int));
        fs.write((char*)&y3, sizeof(int));
    }
    static Triangle read(fstream& fs) {
        int a, b, c, d, e, f;
        fs.read((char*)&a, sizeof(int));
        fs.read((char*)&b, sizeof(int));
        fs.read((char*)&c, sizeof(int));
        fs.read((char*)&d, sizeof(int));
        fs.read((char*)&e, sizeof(int));
        fs.read((char*)&f, sizeof(int));
        return Triangle(a, b, c, d, e, f);
    }
};

int main() {
    string path = "shapes.bin";
    fstream fs(path, fstream::out | fstream::binary | fstream::trunc);

    Shape* arr[3];
    arr[0] = new Circle(5, 23, 15);
    arr[1] = new Rectangle(6, 2, 45, 12);
    arr[2] = new Triangle(6, 3, 5, 5, 2, 7);

    for (int i = 0; i < 3; i++)
        arr[i]->write(fs);

    fs.close();

    fstream fr(path, fstream::in | fstream::binary);

    while (true) {
        if (fr.peek() == EOF) break;

        int type;
        fr.read((char*)&type, sizeof(int));
        if (!fr) break;

        if (type == 1) {
            Circle c = Circle::read(fr);
            c.print();
        }
        else if (type == 2) {
            Rectangle r = Rectangle::read(fr);
            r.print();
        }
        else if (type == 3) {
            Triangle t = Triangle::read(fr);
            t.print();
        }
    }

    fr.close();

    for (int i = 0; i < 3; i++)
        delete arr[i];

    return 0;
}
