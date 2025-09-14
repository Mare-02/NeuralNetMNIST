#include "Activation.h"

#include <cmath>
#include <algorithm>    // std::max

void Activation::apply(Vector& v, ActivationType type)
{
	for (size_t i = 0; i < v.length(); i++)
	{
		switch (type) {
		case ActivationType::Sigmoid:
			v(i) = 1.0 / (1.0 + exp(-v(i)));
			break;
		case ActivationType::ReLU:
			v(i) = std::max(0.0, v(i));
			break;
		case ActivationType::Softmax: {
			double maxVal = v(0);
			for (size_t j = 1; j < v.length(); j++)
			{
				if (v(j) > maxVal) 
				{
					maxVal = v(j);
				}
			}

			double sum = 0.0;
			for (size_t j = 0; j < v.length(); j++) {
				v(j) = std::exp(v(j) - maxVal); // verschieben für Stabilität
				sum += v(j);
			}
			for (size_t j = 0; j < v.length(); j++) {
				v(j) /= sum;
			}
			break;
		}

		default:
			v(i) = 2;
			break;
		}
	}
}

void Activation::derivative(Vector& v, ActivationType type)
{
	for (size_t i = 0; i < v.length(); i++)
	{
		switch (type) {
		case ActivationType::Sigmoid:
			v(i) = v(i) * (1.0 - v(i));  // v(i) ist hier schon sigmoid output
			break;

		case ActivationType::ReLU:
			v(i) = (v(i) > 0.0) ? 1.0 : 0.0;
			break;

		case ActivationType::Softmax:
			// Sonderfall: in Kombination mit CrossEntropy vereinfachen,
			// sonst müsstest du eine Matrix zurückgeben -> hier lieber leer lassen
			break;

		default:
			break;
		}
	}
}

