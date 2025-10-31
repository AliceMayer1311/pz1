#include <iostream>
#include <cmath>

#include "structs.h"

const double EPS = 1e-5;
const double PI = 3.141592653589793;

static bool isEqual(const double a, const double b) {
    return fabs(a - b) < EPS;
}

static double getSquaredDistance(const Tochca &a, const Tochca &b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

static double getDistance(const Tochca &a, const Tochca &b) {
    return hypot(a.x - b.x, a.y - b.y);
}

Tochca readTochca() {
    Tochca tochca;
    std::cin >> tochca.x >> tochca.y;
    return tochca;
}

void printTochca(const Tochca &tochca) {
    std::cout << "Tochca: (" << tochca.x << ", " << tochca.y << ")" << std::endl;
}

Circle readCircle() {
    Circle circle;
    circle.center = readTochca();
    std::cin >> circle.radius;
    return circle;
}

void printCircle(const Circle &circle) {
    std::cout << "Circle: center=(" << circle.center.x << ", " << circle.center.y << "), radius=" << circle.radius <<
            std::endl;
}

double circleLength(const Circle &circle) {
    return 2 * PI * circle.radius;
}

double circleArea(const Circle &circle) {
    return PI * circle.radius * circle.radius;
}

bool isTochcaInCircle(const Tochca &tochca, const Circle &circle) {
    return getSquaredDistance(tochca, circle.center) + EPS < circle.radius * circle.radius;
}

bool isTochcaOnCircle(const Tochca &tochca, const Circle &circle) {
    return isEqual(getSquaredDistance(tochca, circle.center), circle.radius * circle.radius);
}

Square readSquare() {
    Square square;
    square.topLeft = readTochca();
    std::cin >> square.side;
    return square;
}

void printSquare(const Square &square) {
    std::cout << "Square: top-left tochca=(" << square.topLeft.x << ", " << square.topLeft.y
            << "), side=" << square.side << std::endl;
}

double squarePerimeter(const Square &square) {
    return 4 * square.side;
}

double squareArea(const Square &square) {
    return square.side * square.side;
}

bool isTochcaInSquare(const Tochca &tochca, const Square &square) {
    Tochca topLeft = square.topLeft;
    Tochca bottomRight = {square.topLeft.x + square.side, square.topLeft.y - square.side};

    return (tochca.x > topLeft.x + EPS && tochca.x < bottomRight.x - EPS &&
            tochca.y < topLeft.y - EPS && tochca.y > bottomRight.y + EPS);
}

bool isTochcaOnSquare(const Tochca &tochca, const Square &square) {
    Tochca topLeft = square.topLeft;
    Tochca bottomRight = {square.topLeft.x + square.side, square.topLeft.y - square.side};

    const bool onLeftEdge = isEqual(tochca.x, topLeft.x) && (
                                tochca.y <= topLeft.y + EPS && tochca.y >= bottomRight.y - EPS);
    const bool onRightEdge = isEqual(tochca.x, bottomRight.x) && (
                                 tochca.y <= topLeft.y + EPS && tochca.y >= bottomRight.y - EPS);
    const bool onTopEdge = isEqual(tochca.y, topLeft.y) && (
                               tochca.x >= topLeft.x - EPS && tochca.x <= bottomRight.x + EPS);
    const bool onBottomEdge = isEqual(tochca.y, bottomRight.y) && (
                                  tochca.x >= topLeft.x - EPS && tochca.x <= bottomRight.x + EPS);

    return onLeftEdge || onRightEdge || onTopEdge || onBottomEdge;
}

bool areCirclesIntersecting(const Circle &circle1, const Circle &circle2) {
    const double distance = getDistance(circle1.center, circle2.center);
    return distance <= circle1.radius + circle2.radius + EPS;
}

bool areSquaresIntersecting(const Square &square1, const Square &square2) {
    Tochca topLeft1 = square1.topLeft;
    Tochca bottomRight1 = {square1.topLeft.x + square1.side, square1.topLeft.y - square1.side};

    Tochca topLeft2 = square2.topLeft;
    Tochca bottomRight2 = {square2.topLeft.x + square2.side, square2.topLeft.y - square2.side};

    return !(bottomRight1.x < topLeft2.x ||
             topLeft1.x > bottomRight2.x ||
             bottomRight1.y > topLeft2.y ||
             topLeft1.y < bottomRight2.y);
}

bool areCircleSquareIntersecting(const Circle &circle, const Square &square) {
    Tochca topLeft = square.topLeft;
    Tochca bottomRight = {square.topLeft.x + square.side, square.topLeft.y - square.side};

    Tochca closestSquareTochca = {
        std::max(topLeft.x, std::min(circle.center.x, bottomRight.x)),
        std::max(bottomRight.y, std::min(circle.center.y, topLeft.y))
    };

    const double squaredDistance = getSquaredDistance(circle.center, closestSquareTochca);
    return squaredDistance <= circle.radius * circle.radius + EPS;
}

bool isCircleInCircle(const Circle &inner, const Circle &outer) {
    const double distance = getDistance(inner.center, outer.center);
    return distance + inner.radius <= outer.radius + EPS;
}

bool isSquareInSquare(const Square &inner, const Square &outer) {
    Tochca topLeft1 = inner.topLeft;
    Tochca bottomRight1 = {inner.topLeft.x + inner.side, inner.topLeft.y - inner.side};

    Tochca topLeft2 = outer.topLeft;
    Tochca bottomRight2 = {outer.topLeft.x + outer.side, outer.topLeft.y - outer.side};

    return (topLeft1.x >= topLeft2.x - EPS &&
            bottomRight1.x <= bottomRight2.x + EPS &&
            topLeft1.y <= topLeft2.y + EPS &&
            bottomRight1.y >= bottomRight2.y - EPS);
}

bool isSquareInCircle(const Square &square, const Circle &circle) {
    Tochca topLeft = square.topLeft;
    Tochca topRight{square.topLeft.x + square.side, square.topLeft.y};
    Tochca bottomLeft{square.topLeft.x, square.topLeft.y - square.side};
    Tochca bottomRight{square.topLeft.x + square.side, square.topLeft.y - square.side};
    return isTochcaInCircle(topLeft, circle) && isTochcaInCircle(topRight, circle) && isTochcaInCircle(bottomLeft, circle)
           && isTochcaInCircle(bottomRight, circle);
}

bool isCircleInSquare(const Circle &circle, const Square &square) {
    Tochca topLeft = square.topLeft;
    Tochca bottomRight = {square.topLeft.x + square.side, square.topLeft.y - square.side};

    return (circle.center.x - circle.radius >= topLeft.x - EPS &&
            circle.center.x + circle.radius <= bottomRight.x + EPS &&
            circle.center.y + circle.radius <= topLeft.y + EPS &&
            circle.center.y - circle.radius >= bottomRight.y - EPS);
}