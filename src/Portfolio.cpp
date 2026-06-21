#include "../include/Portfolio.hpp"
#include "../include/MarkovChain.hpp"
double Portfolio::totalExpectedLoss(const MarkovChain& mc, int periods) const{
    double expectedLossPDsum = 0;
    for(const auto& borrower: borrowers_){
        double prob = mc.getDefaultProbability(borrower.currentState,periods);
        expectedLossPDsum += borrower.expectedLoss(prob); 
    }
    return expectedLossPDsum;
}

int Portfolio::size() const{
    return borrowers_.size();
}