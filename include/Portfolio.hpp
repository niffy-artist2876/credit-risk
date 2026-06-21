#pragma once
#include <vector>
#include "MarkovChain.hpp"
#include "Borrower.hpp"

class Portfolio{
    private:
        std::vector<Borrower> borrowers_;

    public:
        Portfolio(std::vector<Borrower> borrowers): borrowers_(borrowers){};

        double totalExpectedLoss(const MarkovChain& mc, int periods) const;

        int size() const;
};