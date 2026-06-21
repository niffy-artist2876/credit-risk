#pragma once
#include <vector>
#include <stdexcept>
#include "Matrix.hpp"

class MarkovChain
{
private:
    Matrix transitionMatrix_;
    int numStates_;
    int defaultStateIndex_;

public:
    MarkovChain(const Matrix &P, int defaultStateIndex) : transitionMatrix_(P), numStates_(P.rows()), defaultStateIndex_(defaultStateIndex)
    {
        if (!P.isRowStochastic())
            throw std::invalid_argument("Invalid transition matrix.");
        if (defaultStateIndex < 0 || defaultStateIndex >= numStates_)
            throw std::invalid_argument("Invalid default state index.");
    }
    Matrix getTransitionMatrix(int periods) const;

    std::vector<double> getStateProbabilities(int startState, int periods) const;

    double getDefaultProbability(int startState, int periods) const;

    std::vector<double> getSteadyState() const;
};