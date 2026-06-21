#pragma once
#include "Matrix.hpp"
#include <vector>
#include "Borrower.hpp"

class Dataloader
{
public:
    static Matrix loadTransitionMatrix(const std::string &filepath);

    static std::vector<Borrower> loadPortfolio(const std::string &filepath);
};