#include "../include/MarkovChain.hpp"
#include "../include/Matrix.hpp"

#include <vector>
#include <limits>
#include <algorithm>

#define MAX_ITERATIONS 1000

Matrix MarkovChain::getTransitionMatrix(int periods) const
{
    return transitionMatrix_.power(periods);
}

std::vector<double> MarkovChain::getStateProbabilities(int startState, int periods) const
{
    if (startState < 0 || startState >= numStates_)
        throw std::invalid_argument("Start state out of bounds.");
    Matrix Pk = transitionMatrix_.power(periods);
    std::vector<double> stateProbabilities(numStates_);
    for (int j = 0; j < numStates_; j++)
    {
        stateProbabilities[j] = Pk.at(startState, j);
    }
    return stateProbabilities;
}

double MarkovChain::getDefaultProbability(int startState, int periods) const
{
    auto stateProbabilities = getStateProbabilities(startState, periods);
    return stateProbabilities[defaultStateIndex_];
}

std::vector<double> MarkovChain::getSteadyState() const
{
    std::vector<double> uniDistVector(numStates_);

    for (int i = 0; i < numStates_; i++)
    {
        uniDistVector[i] = 1.0 / numStates_;
    }
    std::vector<double> nextUniDistVector(numStates_);

    for (int i = 0; i < MAX_ITERATIONS; i++)
    {
        nextUniDistVector = transitionMatrix_.multiplyVector(uniDistVector);
        double maxAbsDiff = -std::numeric_limits<double>::infinity();

        for (int j = 0; j < numStates_; j++)
        {
            maxAbsDiff = std::max(maxAbsDiff, std::abs(uniDistVector[j] - nextUniDistVector[j]));
        }

        if (maxAbsDiff < 1e-8)
            return nextUniDistVector;

        else
        {
            uniDistVector = nextUniDistVector;
            continue;
        }
    }

    throw std::runtime_error("Steady state did not converge");
};
