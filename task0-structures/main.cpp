#include "figures.h"
#include "func.h"

#include <iomanip>
#include <iostream>

int main() {
    std::cout << std::fixed << std::setprecision(3);

    const Point point = readPoint(std::cin, std::cout, "Point");
    const Circle firstCircle = readCircle(std::cin, std::cout, "First circle");
    const Circle secondCircle = readCircle(std::cin, std::cout, "Second circle");
    const Square firstSquare = readSquare(std::cin, std::cout, "First square");
    const Square secondSquare = readSquare(std::cin, std::cout, "Second square");

    std::cout << "\nPoint: ";
    printPoint(std::cout, point);
    std::cout << "\nFirst circle: ";
    printCircle(std::cout, firstCircle);
    std::cout << "\n  Circumference: " << circleCircumference(firstCircle)
              << "\n  Area: " << circleArea(firstCircle) << '\n';
    std::cout << "Second circle: ";
    printCircle(std::cout, secondCircle);
    std::cout << "\nFirst square: ";
    printSquare(std::cout, firstSquare);
    std::cout << "\n  Perimeter: " << squarePerimeter(firstSquare)
              << "\n  Area: " << squareArea(firstSquare) << '\n';
    std::cout << "Second square: ";
    printSquare(std::cout, secondSquare);
    std::cout << "\n\n";

    std::cout << std::boolalpha;
    std::cout << "Point strictly inside first circle: "
              << pointInsideCircle(point, firstCircle) << '\n';
    std::cout << "Point on first circle: "
              << pointOnCircle(point, firstCircle) << '\n';
    std::cout << "Point strictly inside first square: "
              << pointInsideSquare(point, firstSquare) << '\n';
    std::cout << "Point on first square: "
              << pointOnSquare(point, firstSquare) << '\n';

    std::cout << "\nCircle contours intersect: "
              << circlesIntersect(firstCircle, secondCircle) << '\n';
    std::cout << "Square contours intersect: "
              << squaresIntersect(firstSquare, secondSquare) << '\n';
    std::cout << "Circle and square contours intersect: "
              << circleIntersectsSquare(firstCircle, firstSquare) << '\n';

    std::cout << "\nFirst circle inside second circle: "
              << circleInsideCircle(firstCircle, secondCircle) << '\n';
    std::cout << "First square inside second square: "
              << squareInsideSquare(firstSquare, secondSquare) << '\n';
    std::cout << "First square inside first circle: "
              << squareInsideCircle(firstSquare, firstCircle) << '\n';
    std::cout << "First circle inside first square: "
              << circleInsideSquare(firstCircle, firstSquare) << '\n';

    return 0;
}

