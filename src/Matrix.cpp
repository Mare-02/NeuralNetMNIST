#include "Matrix.h"

Matrix::Matrix(size_t r, size_t c, bool randomize/* = false*/) : rows(r), cols(c), data(r* c, 0.0)
{
	if (randomize) {
		std::mt19937 gen(std::random_device{}());
		std::uniform_real_distribution<double> dist(-1.0, 1.0);
		for (auto& val : data) val = dist(gen);
	}
}

double& Matrix::operator()(size_t r, size_t c)
{
	return data[r * cols + c];
}

double Matrix::operator()(size_t r, size_t c) const
{
	return data[r * cols + c];
}

Matrix Matrix::operator+(const Matrix& other) const
{
	if (cols != other.cols || rows != other.rows) 
	{
		throw std::runtime_error("Dimension mismatch for addition");
	}

	Matrix result(rows, cols);
	for (size_t i = 0; i < data.size(); i++)
		result.data[i] = data[i] + other.data[i];

	return result;
}

Matrix Matrix::operator*(double scalar) const
{
	Matrix result(rows, cols);
	for (size_t i = 0; i < data.size(); i++)
		result.data[i] = data[i] * scalar;

	return result;
}

Matrix Matrix::operator*(const Matrix& other) const
{
	if (cols != other.rows) 
	{
		throw std::runtime_error("Dimension mismatch for multiplication");
	}

	Matrix result(rows, other.cols);

	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < other.cols; j++)
		{
			double sum = 0.0;
			for (size_t k = 0; k < cols; k++) 
			{
				sum += (*this)(i, k) * other(k, j);
			}

			result(i, j) = sum;
		}
	}

	return result;
}

void Matrix::apply(const std::function<double(double)>& func) {
	for (int x=0; x<data.size();x++) 
	{
		data[x] = func(data[x]);
	}
}

void Matrix::print() const {
	for (size_t i = 0; i < rows; i++) {
		for (size_t j = 0; j < cols; j++) {
			std::cout << (*this)(i, j) << " ";
		}
		std::cout << "\n";
	}
}

size_t Matrix::numRows() const
{
	return rows;
}

size_t Matrix::numCols() const
{
	return cols;
}
