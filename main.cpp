#include <iostream>
#include <vector>
#include <cmath>
#include <windows.h>
using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class Triangle {
protected:
    double a, b;
    double angle;

public:
    Triangle() : a(0), b(0), angle(0) {}
    Triangle(double side1, double side2, double ang) : a(side1), b(side2), angle(ang) {}
    virtual ~Triangle() {}

    virtual double area() const = 0;
    virtual double thirdSide() const = 0;

    virtual void display() const {
        cout << "Сторони: a = " << a << " см, b = " << b << " см, кут = " << angle << "°\n";
    }


    void setSides(double side1, double side2) { a = side1; b = side2; }
    void setAngle(double ang) { angle = ang; }


    double getArea() const { return area(); }
    double getA() const { return a; }
    double getB() const { return b; }
    double getAngle() const { return angle; }
};


class RightTriangle : public Triangle {
public:
    RightTriangle() : Triangle() { angle = 90; }
    RightTriangle(double side1, double side2) : Triangle(side1, side2, 90) {}

    double area() const override { return 0.5 * a * b; }
    double thirdSide() const override { return sqrt(a*a + b*b); }

    void display() const override {
        cout << "Прямокутний трикутник:\n";
        Triangle::display();
        cout << "Гіпотенуза (третя сторона) = " << thirdSide() << " см\n";
        cout << "Площа = " << area() << " см^2\n";
    }
};


class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle() : Triangle() {}
    IsoscelesTriangle(double side1, double side2, double ang) : Triangle(side1, side2, ang) {}

    double area() const override { return 0.5 * a * b * sin(angle * M_PI / 180.0); }
    double thirdSide() const override { return sqrt(a*a + b*b - 2*a*b*cos(angle*M_PI/180.0)); }

    void display() const override {
        cout << "Рівнобедрений трикутник:\n";
        Triangle::display();
        cout << "Третя сторона = " << thirdSide() << " см\n";
        cout << "Площа = " << area() << " см^2\n";
    }
};


void addTriangle(vector<Triangle*>& triangles) {
    int type;
    cout << "\nВиберіть тип трикутника:\n1 - Прямокутний\n2 - Рівнобедрений\nВаш вибір: ";
    cin >> type;

    Triangle* t = nullptr;

    if(type == 1) {
        double a, b;
        cout << "Введіть першу сторону (в см): ";
        cin >> a;
        cout << "Введіть другу сторону (в см): ";
        cin >> b;

        t = new RightTriangle(a, b);
    }
    else if(type == 2) {
        double a, b, angle;
        cout << "Введіть першу сторону (в см): ";
        cin >> a;
        cout << "Введіть другу сторону (в см): ";
        cin >> b;
        cout << "Введіть кут між сторонами (в градусах): ";
        cin >> angle;

        t = new IsoscelesTriangle(a, b, angle);
    }
    else {
        cout << "Невірний вибір!\n";
        return;
    }

    triangles.push_back(t);


    cout << "\n---- Обчислення для нового трикутника ----\n";
    t->display();
}

void displayAll(const vector<Triangle*>& triangles) {
    if(triangles.empty()) {
        cout << "\nНемає трикутників для відображення.\n";
        return;
    }

    cout << "\n---- Всі трикутники ----\n";
    for(size_t i=0; i<triangles.size(); i++) {
        cout << i+1 << ". ";
        triangles[i]->display();
    }
}

void searchByArea(const vector<Triangle*>& triangles, double minArea) {
    cout << "\n---- Трикутники з площею >= " << minArea << " см^2 ----\n";
    bool found = false;
    for(size_t i=0; i<triangles.size(); i++) {
        if(triangles[i]->getArea() >= minArea) {
            cout << i+1 << ". ";
            triangles[i]->display();
            found = true;
        }
    }
    if(!found) cout << "Трикутників з такою площею не знайдено.\n";
}

void editTriangle(vector<Triangle*>& triangles) {
    if(triangles.empty()) {
        cout << "\nНемає трикутників для редагування.\n";
        return;
    }

    int index;
    displayAll(triangles);
    cout << "\nВведіть номер трикутника для редагування: ";
    cin >> index;
    if(index < 1 || index > triangles.size()) {
        cout << "Невірний номер!\n";
        return;
    }
    Triangle* t = triangles[index-1];
    double a, b, angle;
    cout << "Введіть нову першу сторону (в см): ";
    cin >> a;
    cout << "Введіть нову другу сторону (в см): ";
    cin >> b;
    t->setSides(a, b);

    cout << "Введіть новий кут (в градусах): ";
    cin >> angle;
    t->setAngle(angle);

    cout << "Трикутник оновлено.\n";


    cout << "\n---- Обчислення для оновленого трикутника ----\n";
    t->display();
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Triangle*> triangles;
    int choice;

    do {
        cout << "\n---- Меню ----\n";
        cout << "1 - Додати трикутник\n";
        cout << "2 - Показати всі трикутники\n";
        cout << "3 - Пошук за площею\n";
        cout << "4 - Редагувати трикутник\n";
        cout << "0 - Вихід\nВаш вибір: ";
        cin >> choice;

        switch(choice) {
            case 1: addTriangle(triangles); break;
            case 2: displayAll(triangles); break;
            case 3: {
                double minArea;
                cout << "Введіть мінімальну площу для пошуку: ";
                cin >> minArea;
                searchByArea(triangles, minArea);
                break;
            }
            case 4: editTriangle(triangles); break;
            case 0: break;
            default: cout << "Невірний вибір!\n";
        }
    } while(choice != 0);


    for(Triangle* t : triangles) delete t;

    return 0;
}
