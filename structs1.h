#ifndef STRUCTS_H
#define STRUCTS_H

struct Tochca {
    double x, y;
};

struct Circle {
    Tochca center;
    double radius;
};

struct Square {
    Tochca topLeft;
    double side;
};

#endif
