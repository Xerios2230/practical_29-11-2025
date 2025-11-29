#include <iostream>
#include <windows.h>
#include <cmath>
using namespace std;

struct rectangle {
    int height;
    int width;
};

struct Point {
    double x;
    double y;
};

struct Fraction {
    int numerator;
    int denominator;
};

void showRectangle(rectangle r);
void moveRec(rectangle r);
void resizeRectangle(rectangle& r);

void showPoint(Point p);
double distance(Point a, Point b);

void showFraction(Fraction f);
Fraction simplify(Fraction f);
Fraction add(Fraction a, Fraction b);
Fraction subtract(Fraction a, Fraction b);
Fraction multiply(Fraction a, Fraction b);
Fraction divide(Fraction a, Fraction b);
int gcd(int a, int b);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // 1
    rectangle r1{ 5, 20 };
    showRectangle(r1);
    moveRec(r1);
    resizeRectangle(r1);
    showRectangle(r1);

	// 2
    Point p1{ 0, 0 };
    Point p2{ 0, 0 };

    cout << "Введіть координати першої точки (x y): ";
    cin >> p1.x >> p1.y;

    cout << "Введіть координати другої точки (x y): ";
    cin >> p2.x >> p2.y;

    showPoint(p1);
    showPoint(p2);

    cout << "Відстань між точками: " << distance(p1, p2) << endl;

	// 3
    Fraction f1, f2;

    cout << "Введіть перший дріб (чисельник знаменник): ";
    cin >> f1.numerator >> f1.denominator;

    cout << "Введіть другий дріб (чисельник знаменник): ";
    cin >> f2.numerator >> f2.denominator;

    cout << "\nПерший дріб: "; showFraction(f1);
    cout << "Другий дріб: "; showFraction(f2);
    cout << "\nСума: "; showFraction(add(f1, f2));
    cout << "Різниця: "; showFraction(subtract(f1, f2));
    cout << "Множення: "; showFraction(multiply(f1, f2));
    cout << "Ділення: "; showFraction(divide(f1, f2));
}

void showRectangle(rectangle r)
{
    for (int i = 0; i < r.height; i++)
    {
        for (int j = 0; j < r.width; j++)
        {
            cout << " * ";
        }
        cout << endl;
    }
}

void moveRec(rectangle r)
{
    int h, w;
    cout << "Enter h: ";
    cin >> h;

    cout << "Enter w: ";
    cin >> w;

    for (int i = 0; i < r.height + h; i++)
    {
        for (int j = 0; j < r.width + w; j++)
        {
            if (i < h || j < w)
                cout << "   ";
            else
                cout << " * ";
        }
        cout << endl;
    }
}

void resizeRectangle(rectangle& r)
{
    cout << "Enter new height: ";
    cin >> r.height;
    cout << "Enter new width: ";
    cin >> r.width;
}

void showPoint(Point p)
{
    cout << "Точка: (" << p.x << ", " << p.y << ")" << endl;
}

double distance(Point a, Point b)
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

void showFraction(Fraction f)
{
    f = simplify(f);

    if (f.numerator >= f.denominator && f.denominator != 1) {
        int whole = f.numerator / f.denominator;
        int remainder = f.numerator % f.denominator;
        if (remainder != 0)
            cout << whole << " " << remainder << "/" << f.denominator << endl;
        else
            cout << whole << endl;
    }
    else {
        cout << f.numerator << "/" << f.denominator << endl;
    }
}

Fraction simplify(Fraction f)
{
    int g = gcd(abs(f.numerator), abs(f.denominator));
    f.numerator /= g;
    f.denominator /= g;
    if (f.denominator < 0) {
        f.denominator *= -1;
        f.numerator *= -1;
    }
    return f;
}

int gcd(int a, int b)
{
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

Fraction add(Fraction a, Fraction b)
{
    Fraction result;
    result.numerator = a.numerator * b.denominator + b.numerator * a.denominator;
    result.denominator = a.denominator * b.denominator;
    return simplify(result);
}

Fraction subtract(Fraction a, Fraction b)
{
    Fraction result;
    result.numerator = a.numerator * b.denominator - b.numerator * a.denominator;
    result.denominator = a.denominator * b.denominator;
    return simplify(result);
}

Fraction multiply(Fraction a, Fraction b)
{
    Fraction result;
    result.numerator = a.numerator * b.numerator;
    result.denominator = a.denominator * b.denominator;
    return simplify(result);
}

Fraction divide(Fraction a, Fraction b)
{
    Fraction result;
    result.numerator = a.numerator * b.denominator;
    result.denominator = a.denominator * b.numerator;
    return simplify(result);
}