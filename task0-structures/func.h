#ifndef FUNC_H
#define FUNC_H

#include "structs.h"

constexpr double GEOMETRY_EPSILON = 1e-5;

bool pointsCoincide(const Point& first, const Point& second);

bool pointInsideCircle(const Point& point, const Circle& circle);
bool pointOnCircle(const Point& point, const Circle& circle);
bool pointInsideSquare(const Point& point, const Square& square);
bool pointOnSquare(const Point& point, const Square& square);

bool circlesIntersect(const Circle& first, const Circle& second);
bool squaresIntersect(const Square& first, const Square& second);
bool circleIntersectsSquare(const Circle& circle, const Square& square);

bool circleInsideCircle(const Circle& first, const Circle& second);
bool squareInsideSquare(const Square& first, const Square& second);
bool squareInsideCircle(const Square& square, const Circle& circle);
bool circleInsideSquare(const Circle& circle, const Square& square);

#endif

