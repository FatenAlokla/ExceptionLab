/*
* Name: Faten Alokla
 * Date: 4/13/2026
 * Program: Exception Lab - Shape File Parser
 * Description: Implements geometry calculations with input validation (throws invalid_argument)
 * File: GeometryUtils.cpp
 */

#include "GeometryUtils.h"
#include <stdexcept>    // For std::invalid_argument
#include <string>       // For std::to_string

using namespace std;

double calculateArea(double side) {
    if (side <= 0) {
        throw std::invalid_argument("Side cannot be zero or negative: " + std::to_string(side));
    }
    return side * side;
}

double calculateArea(double length, double width) {
    if (length <= 0 || width <= 0) {
        throw std::invalid_argument("Length and width must be positive: length=" +
                                     std::to_string(length) + ", width=" + std::to_string(width));
    }
    return length * width;
}

double calculateCircleArea(double radius) {
    if (radius <= 0) {
        throw std::invalid_argument("Radius cannot be zero or negative: " + std::to_string(radius));
    }
    const double PI = 3.1415926535;
    return PI * radius * radius;
}