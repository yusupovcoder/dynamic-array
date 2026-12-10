#ifndef FIGURES_H
#define FIGURES_H

#include "structs.h"

#include <iosfwd>

Point readPoint(std::istream& input, std::ostream& output, const char* label);
void printPoint(std::ostream& output, const Point& point);

Circle readCircle(std::istream& input, std::ostream& output, const char* label);
void printCircle(std::ostream& output, const Circle& circle);
double circleCircumference(const Circle& circle);
double circleArea(const Circle& circle);

Square readSquare(std::istream& input, std::ostream& output, const char* label);
void printSquare(std::ostream& output, const Square& square);
double squarePerimeter(const Square& square);
double squareArea(const Square& square);

#endif

