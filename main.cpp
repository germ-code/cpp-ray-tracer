#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Vec3
{
private:
    double x, y, z;

public:
    Vec3(double X = 0.0, double Y = 0.0, double Z = 0.0) : x(X), y(Y), z(Z)
    {
    }

    void setPosition(double X, double Y, double Z)
    {
        x = X;
        y = Y;
        z = Z;
    }

    double getX() const { return x; }
    double getY() const { return y; }
    double getZ() const { return z; }

    double length() const
    {
        return sqrt((x * x) + (y * y) + (z * z));
    }

    Vec3 operator+(const Vec3 &other) const
    {
        return Vec3(x + other.x, y + other.y, z + other.z);
    }

    Vec3 operator-(const Vec3 &other) const
    {
        return Vec3(x - other.x, y - other.y, z - other.z);
    }

    Vec3 operator*(const Vec3 &other) const
    {
        return Vec3(x * other.x, y * other.y, z * other.z);
    }

    Vec3 operator*(double t) const
    {
        return Vec3(x * t, y * t, z * t);
    }

    Vec3 operator/(double t) const
    {
        return Vec3(x / t, y / t, z / t);
    }

    // Vec3 operator*(const Vec3 &other)
    // {
    //     return Vec3(x * other.x, y * other.y, z * other.z);
    // }

    friend ostream &operator<<(ostream &co, const Vec3 &p);
};

ostream &operator<<(ostream &co, const Vec3 &p)
{
    co << p.x << " " << p.y << " " << p.z;
    return co;
}

void writeColor(ostream &out, const Vec3 &obj)
{
    out << int(obj.getX() * 255.999) << " ";
    out << int(obj.getY() * 255.999) << " ";
    out << int(obj.getZ() * 255.999) << endl;
}

Vec3 unitVector(const Vec3 &obj)
{
    return obj / obj.length();
}

class Ray
{
private:
    Vec3 origin;
    Vec3 direction;

public:
    Ray()
    {
    }

    Ray(const Vec3 &org, const Vec3 &dir) : origin(org), direction(dir)
    {
    }

    Vec3 getOrigin() const { return origin; }
    Vec3 getDirection() const { return direction; }

    Vec3 at(double t) const
    {
        return origin + (direction * t); // Forumal to find a point along the ray
    }
};

int main()
{
    // image height and width
    int width = 256;
    int height = 256;

    cout << "P3" << endl;
    cout << width << " " << height << endl;
    cout << "255" << endl;

    for (int j = 0; j < height; j++)
    {
        for (int i = 0; i < width; i++)
        {
            double r, g, b;
            r = (double(i) / (width - 1)); // cast to double so the division keeps the decimal.
            g = (double(j) / (height - 1));
            b = (0.0);

            Vec3 pixelColors(r, g, b);
            writeColor(cout, pixelColors);
        }
    }

    Vec3 *a = new Vec3;
    a->setPosition(0, 0, 0);
    Vec3 *b = new Vec3(0.1, 0.3, 1.0);
    Vec3 c = *a + *b;

    // ADDED: tests print to the terminal with cerr, so image.ppm stays clean
    cerr << "c = " << c << endl;              // expect 0.1 0.3 1
    cerr << "b * 2 = " << (*b * 2.0) << endl; // expect 0.2 0.6 2
    cerr << "b * b = " << (*b * *b) << endl;  // expect 0.01 0.09 1
    cerr << Vec3(3, 4, 0).length() << endl;   // expect 5
    cerr << Vec3(2, 2, 2).length() << endl;   // expect 3.4641

    Ray d(Vec3(0, 0, 0), Vec3(1, 0, 0));
    cerr << d.at(0) << endl; // expected 0 , 0 , 0
    Ray e(Vec3(1, 2, 3), Vec3(1, 0, 0));
    cerr << e.at(0) << endl;  // expected 1 , 2 , 3
    cerr << e.at(2) << endl;  // expected 3 , 2 , 3
    cerr << e.at(-1) << endl; // expected 0 , 2 , 3
    // TEST: unitVectors
    cerr << unitVector(d.getDirection()) << endl; // direction / length
    cerr << "Unit Vector: " << unitVector(Vec3(3, 4, 0)) << " Length: " << unitVector(Vec3(3, 4, 0)).length() << endl;

    delete a;
    delete b;

    return 0;
}