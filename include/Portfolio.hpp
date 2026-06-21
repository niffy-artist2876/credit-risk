#pragma once
#include <vector>
#include "../include/MarkovChain.hpp"
#include "../include/Borrower.hpp"

class Portfolio{
    private:
        std::vector<Borrower> borrowers_;

    public:
        Portfolio(const std::vector<Borrower>& borrowers): borrowers_(borrowers){};

        double totalExpectedLoss(const MarkovChain& mc, int periods) const;

        const std::vector<Borrower>& getBorrowers() const; 

        int size() const;
};