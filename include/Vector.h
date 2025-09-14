#pragma once
#include <vector>
#include <stdexcept>
#include <functional>
#include <iostream>
#include <random>

class Vector {
private:
    size_t size;
    std::vector<double> data;
public:
    // Konstruktoren
    Vector(size_t n, bool randomize = false);

    // Zugriff
    double& operator()(size_t i);
    double operator()(size_t i) const;

    size_t length() const;

    // Arithmetik
    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    Vector operator*(double scalar) const;

    // Skalarprodukt (Dot Product)
    double dot(const Vector& other) const;

    // Elementweise Funktion anwenden (z. B. ReLU, Sigmoid)
    void apply(const std::function<double(double)>& func);

    // Ausgabe (Debug)
    void print() const;
};
