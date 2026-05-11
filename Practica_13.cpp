#include <iostream>
#include <cstring>
#include <string.h>

using namespace std;

//d) Класс  однонаправленный список list.Дополнительно перегрузить
//следующие операции :
//+ добавить элемент в конец(list + item);
//-- удалить элемент из конца(типа list--);
//!=  проверка на неравенство.

class List {
private:
    struct Node {
        int data;
        Node* next;

        Node(int value) {
            data = value;
            next = nullptr;
        }
    };
    Node* head;

public:

    List() {
        head = nullptr;
    }
    ~List() {

        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        cout << "List object was deleted" << endl;
    }

    List& operator+(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }

        return *this;
    }

    List& operator--(int) {

        if (head == nullptr) {
            return *this;
        }

        if (head->next == nullptr) {

            delete head;
            head = nullptr;

            return *this;
        }
        Node* temp = head;
        while (temp->next->next != nullptr) {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
        return *this;
    }

    bool operator!=(const List& other) const {
        Node* a = head;
        Node* b = other.head;
        while (a != nullptr && b != nullptr) {
            if (a->data != b->data) {
                return true;
            }
            a = a->next;
            b = b->next;
        }
        if (a != nullptr || b != nullptr) {
            return true;
        }
        return false;
    }

    void print() const {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

//=============================================================================

//e) Разработайте иерархию классов галактические объекты(приватные
//члены сконструировать самостоятельно).Добавьте статические члены по
//подсчету максимального размера такого объекта.Разработайте не менее 2 - х
//виртуальных функций

class GalacticObject {
    string name;
    double radius;
    double mass;

    static double maxRadius;
    static double maxMass;
    static string maxRadiusName;
    static string maxMassName;
public:
    GalacticObject(string name = "Unknown", double radius = 0.0, double mass = 0.0) {
        this->name = name;
        this->radius = radius >= 0 ? radius : 0;
        this->mass = mass >= 0 ? mass : 0;
        if (radius > maxRadius) {
            maxRadius = radius;
            maxRadiusName = name;
        }
        if (mass > maxMass) {
            maxMass = mass;
            maxMassName = name;
        }
    }
    virtual ~GalacticObject() {
        cout << "Object " << name << " was deleted" << endl;
    }

    virtual void show();
    virtual string getType();
    virtual bool isHabitable();

    string getName() const {
        return name;
    }

    double getRadius() const {
        return radius;
    }
    double getMass() const {
        return mass;
    }

    static double getMaxRadius() {
        return maxRadius;
    }
    static double getMaxMass() {
        return maxMass;
    }

    static string getMaxRadiusName() {
        return maxRadiusName;
    }
    static string getMaxMassName() {
        return maxMassName;
    }
};

double GalacticObject::maxRadius = 0.0;
double GalacticObject::maxMass = 0.0;
string GalacticObject::maxRadiusName = "Unknown";
string GalacticObject::maxMassName = "Unknown";

string GalacticObject::getType() {
    return "Galacitc Object";
}
bool GalacticObject::isHabitable() {
    return false;
}

void GalacticObject::show()
{
    cout << "Class\t" << getType()<< endl;
    cout << "Name\t" << name << endl;
    cout << "Radius\t" << radius << endl;
    cout << "Mass\t" << mass << endl;
}

class Star : public GalacticObject {
    string spectralClass;
public:
    Star(string name = "Unknown", double radius = 0.0, double mass = 0.0, string spectralClass = "Unknown") :
        GalacticObject(name, radius, mass) {
        this->spectralClass = spectralClass;
    }
    void show() {
        GalacticObject::show();
        cout << "Speactral Class: " << spectralClass << endl;
    }
    string getType() {
        return GalacticObject::getType() + " -> Star";
    }

    string getspectarlClass() const{
        return spectralClass;
    }
};

class Planet : public GalacticObject {
private:
    bool hasAtmosphere;
public:
    Planet(string name = "Unknown", double radius = 0.0, double mass = 0.0, bool hasAtmosphere = false)
        : GalacticObject(name, radius, mass) {
        this->hasAtmosphere = hasAtmosphere;
    }

    void show() {
        GalacticObject::show();
        cout << "Atmosphere: " << (hasAtmosphere ? "yes" : "no") << endl;
        cout << "Habitable: " << (isHabitable() ? "yes" : "no") << endl;
    }

    bool isHabitable() {
        return hasAtmosphere && (getRadius() > 5000 && getRadius() < 15000);
    }

    string getType() {
        return GalacticObject::getType() + " -> Planet";
    }

    bool getAtmosphere() const{
        return hasAtmosphere;
    }
};

class Satellite : public Planet {
private:
    string parentPlanet;
public:
    Satellite(string name = "Unknown", double radius = 0.0, double mass = 0.0, bool hasAtmosphere = 0, string parentPlanet = "Unknown") :
        Planet(name, radius, mass, hasAtmosphere) {
        this->parentPlanet = parentPlanet;
    }

    void show() {
        Planet::show();
        cout << "Parent planet: " << parentPlanet << endl;
    }

    string getType() {
        return Planet::getType() + " -> Satellite";
    }

    string getParent() const{
        return parentPlanet;
    }
};

//=============================================================================

//f) Создайте шаблонный класс однонаправленного списка галактических
//объектов и булевых значений.Продемонстрируйте работу класса и все его
//операции.

template <typename T>
class TemplateList {
    struct Node {
        T data;
        Node* next;
        Node(T value) {
            data = value;
            next = nullptr;
        }
    };
    Node* head;

public:
    TemplateList() {
        head = nullptr;
    }

    ~TemplateList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        cout << "TemplateList object was deleted" << endl;
    }

    TemplateList& operator+(T value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        return *this;
    }

    TemplateList& operator--(int) {
        if (head == nullptr) {
            return *this;
        }
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            return *this;
        }
        Node* temp = head;
        while (temp->next->next != nullptr) {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
        return *this;
    }

    bool operator!=(const TemplateList& other) const {
        Node* a = head;
        Node* b = other.head;
        while (a != nullptr && b != nullptr) {
            if (a->data != b->data) {
                return true;
            }
            a = a->next;
            b = b->next;
        }
        if (a != nullptr || b != nullptr) {
            return true;
        }
        return false;
    }

    void print() const {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    void printObjects() const {
        Node* temp = head;
        while (temp != nullptr) {
            temp->data->show();
            cout << "-------------------" << endl;
            temp = temp->next;
        }
    }
};

//=============================================================================
// Демонстрация работы классов
//=============================================================================

int main()
{
    cout << "Task D" << endl;
    List lst1;
    lst1 + 10 + 20 + 30 + 40;
    cout << "lst1: ";
    lst1.print();
    lst1--;
    lst1--;
    cout << "lst1 после двух --: ";
    lst1.print();
    List lst2;
    lst2 + 10 + 20;
    cout << "lst2: ";
    lst2.print();
    if (lst1 != lst2) {
        cout << "Списки не равны" << std::endl;
    }
    else {
        cout << "Списки равны" << std::endl;
    }
    cout << "-----------------" << endl;
//=============================================================================

    cout << "Task E" << endl;
    cout << "Galactic Objects:" << endl;
    GalacticObject milkyway("Milky way", 70000000, 7000000);
    Star sun("Sun", 696340, 333000, "G2V");
    Star betelgeuse("Betelgeuse", 700000, 500000, "M2");
    Planet earth("Earth", 6371, 1, true);
    Planet mars("Mars", 3390, 0.5, false);
    Satellite moon("Moon", 1737, 0.012, false, "Earth");
    cout << "-----------------" << endl;
    sun.show();
    cout << "-----------------" << endl;
    earth.show();
    cout << "-----------------" << endl;
    moon.show();
    cout << "-----------------" << endl;
    cout << "\nMax values:\n";
    cout << "Max radius: " << GalacticObject::getMaxRadius() << " has " << GalacticObject::getMaxRadiusName() << endl;
    cout << "Max mass: " << GalacticObject::getMaxMass() << " has " << GalacticObject::getMaxMassName() << endl;
    cout << "-----------------" << endl;
//=============================================================================

    cout << "Task F" << endl;
    TemplateList<bool> boolList1;
    TemplateList<bool> boolList2;
    boolList1 + true;
    boolList1 + false;
    boolList1 + true;
    boolList2 + true;
    boolList2 + false;
    cout << "boolList1: ";
    boolList1.print();
    cout << "boolList2: ";
    boolList2.print();
    boolList1--;
    cout << "boolList1 after delete: ";
    boolList1.print();
    if (boolList1 != boolList2) {
        cout << "Bool lists are not equal" << endl;
    }
    else {
        cout << "Bool lists are equal" << endl;
    }
    TemplateList<GalacticObject*> galaxyList1;
    TemplateList<GalacticObject*> galaxyList2;
    galaxyList1 + &milkyway;
    galaxyList1 + &sun;
    galaxyList1 + &earth;
    galaxyList1 + &moon;
    galaxyList2 + &betelgeuse;
    galaxyList2 + &mars;
    cout << "galaxyList1:" << endl;
    galaxyList1.printObjects();
    cout << "galaxyList2:" << endl;
    galaxyList2.printObjects();
    galaxyList1--;
    cout << "galaxyList1 after delete:" << endl;
    galaxyList1.printObjects();
    if (galaxyList1 != galaxyList2) {
        cout << "Galaxy lists are not equal" << endl;
    }
    else {
        cout << "Galaxy lists are equal" << endl;
    }

    cout << "-----------------" << endl;
    cout << "\nDestructor working:" << endl;
    return 0;
}