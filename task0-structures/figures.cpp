#include "figures.h"

#include <cmath>
#include <iomanip>
#include <istream>
#include <limits>
#include <ostream>

namespace {
double readPositive(std::istream& input, std::ostream& output,
                    const char* prompt) {
    double value = 0.0;
    while (true) {
        output << prompt;
        if (input >> value && std::isfinite(value) && value > 0.0) {
            return value;
        }
        output << "Please enter a finite number greater than zero.\n";
        input.clear();
        input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
}

Point readPoint(std::istream& input, std::ostream& output, const char* label) {
    Point point{};
    output << label << " (x y): ";
    while (!(input >> point.x >> point.y) || !std::isfinite(point.x) ||
           !std::isfinite(point.y)) {
        output << "Please enter two finite coordinates (x y): ";
        input.clear();
        input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return point;
}

void printPoint(std::ostream& output, const Point& point) {
    output << '(' << point.x << ", " << point.y << ')';
}

Circle readCircle(std::istream& input, std::ostream& output, const char* label) {
    Circle circle{};
    output << label << '\n';
    circle.center = readPoint(input, output, "  Center");
    circle.radius = readPositive(input, output, "  Radius: ");
    return circle;
}

void printCircle(std::ostream& output, const Circle& circle) {
    output << "center=";
    printPoint(output, circle.center);
    output << ", radius=" << circle.radius;
}

double circleCircumference(const Circle& circle) {
    return 2.0 * std::acos(-1.0) * circle.radius;
}

double circleArea(const Circle& circle) {
    const double pi = std::acos(-1.0);
    return pi * circle.radius * circle.radius;
}

Square readSquare(std::istream& input, std::ostream& output, const char* label) {
    Square square{};
    output << label << '\n';
    square.topLeft = readPoint(input, output, "  Top-left corner");
    square.side = readPositive(input, output, "  Side length: ");
    return square;
}

void printSquare(std::ostream& output, const Square& square) {
    output << "top-left=";
    printPoint(output, square.topLeft);
    output << ", side=" << square.side;
}

double squarePerimeter(const Square& square) {
    return 4.0 * square.side;
}

double squareArea(const Square& square) {
    return square.side * square.side;
}

