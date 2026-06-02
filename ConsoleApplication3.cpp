#include <iostream>
#include <string>
#include <stdexcept>  // Для out_of_range и invalid_argument

// Говорим: "используй всё из std по умолчанию"
using namespace std;

// ============================================================================
// БАЗОВЫЙ КЛАСС SHAPE (ФИГУРА)
// ============================================================================
class Shape {
protected:
    string name;  // std::string превратился в просто string
public:
    Shape(string n) : name(n) {}
    virtual ~Shape() = default;
    virtual double area() const = 0;
    string getName() const { return name; }
};

// ============================================================================
// КЛАСС CIRCLE (КРУГ)
// ============================================================================
class Circle : public Shape {
private:
    double radius;
public:
    Circle(double r) : Shape("Circle"), radius(r) {
        if (radius <= 0) {
            throw out_of_range("Radius must be greater than 0! You entered: " + to_string(radius));
        }
    }

    double area() const override {
        return 3.14 * radius * radius;
    }
};

// ============================================================================
// КЛАСС RECTANGLE (ПРЯМОУГОЛЬНИК)
// ============================================================================
class Rectangle : public Shape {
private:
    double width, height;
public:
    Rectangle(double w, double h) : Shape("Rectangle"), width(w), height(h) {
        if (width <= 0) {
            throw out_of_range("Width must be greater than 0! You entered: " + to_string(width));
        }
        if (height <= 0) {
            throw out_of_range("Height must be greater than 0! You entered: " + to_string(height));
        }
    }

    double area() const override {
        return width * height;
    }
};

// ============================================================================
// ФУНКЦИЯ БЕЗОПАСНОГО ВВОДА
// ============================================================================
double safeInput(const string& prompt) {
    double value;
    cout << prompt;   // Без std::
    cin >> value;     // Без std::

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        throw invalid_argument("You must enter a NUMBER!");
    }

    return value;
}

// ============================================================================
// ГЛАВНАЯ ФУНКЦИЯ
// ============================================================================
int main() {
    cout << "=== AREA CALCULATION PROGRAM ===\n\n";

    try {
        cout << "--- CIRCLE ---\n";
        double radius = safeInput("Enter radius (>0): ");
        Circle circle(radius);

        cout << "\n--- RECTANGLE ---\n";
        double width = safeInput("Enter width (>0): ");
        double height = safeInput("Enter height (>0): ");
        Rectangle rectangle(width, height);

        cout << "\n=== RESULTS ===\n";
        cout << circle.getName() << ": area = " << circle.area() << "\n";
        cout << rectangle.getName() << ": area = " << rectangle.area() << "\n";

    }
    catch (const out_of_range& e) {
        cout << "\n!!! SIZE ERROR !!!\n";
        cout << e.what() << "\n";
        cout << "Program terminated.\n";
        return 1;
    }
    catch (const invalid_argument& e) {
        cout << "\n!!! INPUT ERROR !!!\n";
        cout << e.what() << "\n";
        cout << "Program terminated.\n";
        return 1;
    }
    catch (const exception& e) {
        cout << "\n!!! UNKNOWN ERROR !!!\n";
        cout << e.what() << "\n";
        cout << "Program terminated.\n";
        return 1;
    }

    cout << "\nProgram completed successfully!\n";
    return 0;
}