#include "Vector.h"

Vector::Vector(size_t n, bool randomize = false) : size(n), data(n, 0.0)
{
	if (randomize) {
		std::mt19937 gen(std::random_device{}());
		std::uniform_real_distribution<double> dist(-1.0, 1.0);
		for (auto& val : data) val = dist(gen);
	}
}

double& Vector::operator()(size_t i)
{
	return data[i];
}

double Vector::operator()(size_t i) const
{
	return data[i];
}

Vector Vector::operator+(const Vector& other) const 
{
	if (size != other.size) 
	{
		throw std::runtime_error("Vector size mismatch in addition");
	}

	Vector result(size);
	for (size_t i = 0; i<size ;i++) 
	{
		result.data[i] = data[i] + other.data[i];
	}

	return result;
}

Vector Vector::operator-(const Vector& other) const 
{
	if (size != other.size) 
	{
		throw std::runtime_error("Vector size mismatch in subtraction");
	}

	Vector result(size);
	for (size_t i = 0; i < size; i++)
	{
		result.data[i] = data[i] - other.data[i];
	}

	return result;
}

Vector Vector::operator*(double scalar) const 
{
	Vector result(size);
	for (size_t i = 0; i < size; i++)
	{
		result.data[i] = data[i] * scalar;
	}

	return result;
}

double Vector::dot(const Vector& other) const 
{
	if (size != other.size) 
	{
		throw std::runtime_error("Vector size mismatch in dot");
	}

	double dot_product = 0.0;
	for (size_t i = 0; i < size; i++)
	{
		dot_product += data[i] * other.data[i];
	}

	return dot_product;
}

void Vector::apply(const std::function<double(double)>& func) {
	for (int x = 0; x < data.size(); x++)
	{
		data[x] = func(data[x]);
	}
}

void Vector::print() const {
	for (size_t i = 0; i < size; i++) {
		std::cout << data[i] << " ";
	}
	std::cout << "\n";
}
