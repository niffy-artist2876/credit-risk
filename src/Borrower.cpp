#include "../include/Borrower.hpp"
#include <string>
#include <stdexcept>
#include <vector>
Borrower::Borrower(std::string id, int currentState, double ead, double lgd) : id(id), currentState(currentState), ead(ead), lgd(lgd){
    std::vector<std::pair<bool, std::string>> falseConditions = {{ead < 0 , "Wrong parameter for EAD"}, {(lgd < 0 || lgd > 1), "Wrong parameter for LGD, out of bounds"},  {currentState < 0,  "Wrong parameter for the current state in the Markov Chain,"}};
    for(auto& [cond, str] : falseConditions){
        if(cond) throw std::invalid_argument(str);

    }
}

double Borrower::expectedLoss(double pd) const {
    return ead * lgd * pd;
}
