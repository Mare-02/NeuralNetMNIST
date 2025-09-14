#pragma once
#include <vector>
#include <stdexcept>
#include <functional>
#include <random>
#include <iostream>

class Matrix {
private:
    size_t rows, cols;
	std::vector<double> data;
public:
    Matrix(size_t r, size_t c, bool randomize = false);
    
    double& operator()(size_t r, size_t c);
    double operator()(size_t r, size_t c) const;

    Matrix operator+(const Matrix& other) const;
    Matrix operator*(double scalar) const;  // skalar
    Matrix operator*(const Matrix& other) const;

    void apply(const std::function<double(double)>& func);

    void print() const;

    size_t numRows() const;
    size_t numCols() const;
};