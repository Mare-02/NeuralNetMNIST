#include "Loss.h"

double Loss::forward(const Vector& predicted, const Vector& target, LossType type)
{
    double loss = 0.0;

    switch (type) {
    case LossType::MSE:
        for (int i = 0; i < predicted.length(); i++) {
            double diff = predicted(i) - target(i);
            loss += diff * diff;
        }
        loss /= predicted.length();
        break;

    case LossType::CrossEntropy:
        
        for (int i = 0; i < predicted.length(); i++) {
            if (target(i) == 1.0) {
                loss = -std::log(predicted(i));
                break;
            }
        }
        break;

    default:
        break;
    }

    return loss;
}

Vector Loss::backward(const Vector& predicted, const Vector& target, LossType type)
{
    Vector grad(predicted.length());

    switch (type) {
    case LossType::MSE:
        for (int i = 0; i < predicted.length(); i++) {
            grad(i) = (2.0 / predicted.length()) * (predicted(i) - target(i));
        }
        break;
    case LossType::CrossEntropy:
        for (int i = 0; i < predicted.length(); i++) {
            grad(i) = predicted(i) - target(i);
        }
        break;
    default:
        break;
    }

    return grad;
}
