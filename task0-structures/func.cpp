#include "func.h"

#include <algorithm>
#include <cmath>

namespace {
double distanceBetween(const Point& first, const Point& second) {
    return std::hypot(first.x - second.x, first.y - second.y);
}

struct Bounds {
    double left;
    double right;
    double bottom;
    double top;
};

Bounds boundsOf(const Square& square) {
    return {square.topLeft.x, square.topLeft.x + square.side,
            square.topLeft.y - square.side, square.topLeft.y};
}

bool verticalMeetsHorizontal(double x, double yLow, double yHigh,
                             double horizontalY, double xLow, double xHigh) {
    return x >= xLow - GEOMETRY_EPSILON &&
           x <= xHigh + GEOMETRY_EPSILON &&
           horizontalY >= yLow - GEOMETRY_EPSILON &&
           horizontalY <= yHigh + GEOMETRY_EPSILON;
}

bool circleCrossesVerticalSegment(const Circle& circle, double x,
                                  double yLow, double yHigh) {
    const double dx = std::abs(x - circle.center.x);
    if (dx > circle.radius + GEOMETRY_EPSILON) {
        return false;
    }
    const double remaining = std::max(0.0, circle.radius * circle.radius - dx * dx);
    const double offset = std::sqrt(remaining);
    const double y1 = circle.center.y - offset;
    const double y2 = circle.center.y + offset;
    return (y1 >= yLow - GEOMETRY_EPSILON && y1 <= yHigh + GEOMETRY_EPSILON) ||
           (y2 >= yLow - GEOMETRY_EPSILON && y2 <= yHigh + GEOMETRY_EPSILON);
}

bool circleCrossesHorizontalSegment(const Circle& circle, double y,
                                    double xLow, double xHigh) {
    const double dy = std::abs(y - circle.center.y);
    if (dy > circle.radius + GEOMETRY_EPSILON) {
        return false;
    }
    const double remaining = std::max(0.0, circle.radius * circle.radius - dy * dy);
    const double offset = std::sqrt(remaining);
    const double x1 = circle.center.x - offset;
    const double x2 = circle.center.x + offset;
    return (x1 >= xLow - GEOMETRY_EPSILON && x1 <= xHigh + GEOMETRY_EPSILON) ||
           (x2 >= xLow - GEOMETRY_EPSILON && x2 <= xHigh + GEOMETRY_EPSILON);
}
}

bool pointsCoincide(const Point& first, const Point& second) {
    return std::abs(first.x - second.x) < GEOMETRY_EPSILON &&
           std::abs(first.y - second.y) < GEOMETRY_EPSILON;
}

bool pointInsideCircle(const Point& point, const Circle& circle) {
    return distanceBetween(point, circle.center) <
           circle.radius - GEOMETRY_EPSILON;
}

bool pointOnCircle(const Point& point, const Circle& circle) {
    return std::abs(distanceBetween(point, circle.center) - circle.radius) <=
           GEOMETRY_EPSILON;
}

bool pointInsideSquare(const Point& point, const Square& square) {
    const Bounds b = boundsOf(square);
    return point.x > b.left + GEOMETRY_EPSILON &&
           point.x < b.right - GEOMETRY_EPSILON &&
           point.y > b.bottom + GEOMETRY_EPSILON &&
           point.y < b.top - GEOMETRY_EPSILON;
}

bool pointOnSquare(const Point& point, const Square& square) {
    const Bounds b = boundsOf(square);
    const bool withinX = point.x >= b.left - GEOMETRY_EPSILON &&
                         point.x <= b.right + GEOMETRY_EPSILON;
    const bool withinY = point.y >= b.bottom - GEOMETRY_EPSILON &&
                         point.y <= b.top + GEOMETRY_EPSILON;
    if (!withinX || !withinY) {
        return false;
    }
    return std::abs(point.x - b.left) <= GEOMETRY_EPSILON ||
           std::abs(point.x - b.right) <= GEOMETRY_EPSILON ||
           std::abs(point.y - b.bottom) <= GEOMETRY_EPSILON ||
           std::abs(point.y - b.top) <= GEOMETRY_EPSILON;
}

bool circlesIntersect(const Circle& first, const Circle& second) {
    const double centers = distanceBetween(first.center, second.center);
    return centers <= first.radius + second.radius + GEOMETRY_EPSILON &&
           centers + GEOMETRY_EPSILON >=
               std::abs(first.radius - second.radius);
}

bool squaresIntersect(const Square& first, const Square& second) {
    const Bounds a = boundsOf(first);
    const Bounds b = boundsOf(second);
    return verticalMeetsHorizontal(a.left, a.bottom, a.top,
                                   b.bottom, b.left, b.right) ||
           verticalMeetsHorizontal(a.left, a.bottom, a.top,
                                   b.top, b.left, b.right) ||
           verticalMeetsHorizontal(a.right, a.bottom, a.top,
                                   b.bottom, b.left, b.right) ||
           verticalMeetsHorizontal(a.right, a.bottom, a.top,
                                   b.top, b.left, b.right) ||
           verticalMeetsHorizontal(b.left, b.bottom, b.top,
                                   a.bottom, a.left, a.right) ||
           verticalMeetsHorizontal(b.left, b.bottom, b.top,
                                   a.top, a.left, a.right) ||
           verticalMeetsHorizontal(b.right, b.bottom, b.top,
                                   a.bottom, a.left, a.right) ||
           verticalMeetsHorizontal(b.right, b.bottom, b.top,
                                   a.top, a.left, a.right);
}

bool circleIntersectsSquare(const Circle& circle, const Square& square) {
    const Bounds b = boundsOf(square);
    return circleCrossesVerticalSegment(circle, b.left, b.bottom, b.top) ||
           circleCrossesVerticalSegment(circle, b.right, b.bottom, b.top) ||
           circleCrossesHorizontalSegment(circle, b.bottom, b.left, b.right) ||
           circleCrossesHorizontalSegment(circle, b.top, b.left, b.right);
}

bool circleInsideCircle(const Circle& first, const Circle& second) {
    return distanceBetween(first.center, second.center) + first.radius <=
           second.radius + GEOMETRY_EPSILON;
}

bool squareInsideSquare(const Square& first, const Square& second) {
    const Bounds a = boundsOf(first);
    const Bounds b = boundsOf(second);
    return a.left >= b.left - GEOMETRY_EPSILON &&
           a.right <= b.right + GEOMETRY_EPSILON &&
           a.bottom >= b.bottom - GEOMETRY_EPSILON &&
           a.top <= b.top + GEOMETRY_EPSILON;
}

bool squareInsideCircle(const Square& square, const Circle& circle) {
    const Bounds b = boundsOf(square);
    const Point corners[] = {{b.left, b.bottom}, {b.left, b.top},
                             {b.right, b.bottom}, {b.right, b.top}};
    for (const Point& corner : corners) {
        if (distanceBetween(corner, circle.center) >
            circle.radius + GEOMETRY_EPSILON) {
            return false;
        }
    }
    return true;
}

bool circleInsideSquare(const Circle& circle, const Square& square) {
    const Bounds b = boundsOf(square);
    return circle.center.x - circle.radius >= b.left - GEOMETRY_EPSILON &&
           circle.center.x + circle.radius <= b.right + GEOMETRY_EPSILON &&
           circle.center.y - circle.radius >= b.bottom - GEOMETRY_EPSILON &&
           circle.center.y + circle.radius <= b.top + GEOMETRY_EPSILON;
}

