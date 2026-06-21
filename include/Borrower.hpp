#pragma once
#include <string>

struct Borrower{
    
        const std::string id;
        const int currentState;
        const double ead, lgd;

        Borrower(std::string id, int currentState, double ead, double lgd);
        
        double expectedLoss(double pd) const;

};