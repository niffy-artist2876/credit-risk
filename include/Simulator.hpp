#pragma once
#include "../include/Portfolio.hpp"
#include "../include/MarkovChain.hpp"
#include <string>

class Simulator{
    private:
        Portfolio portfolio_;
        MarkovChain mc_;
    
        public:

            Simulator(const Portfolio& portfolio, const MarkovChain& mc) : portfolio_(portfolio), mc_(mc){}
            void run(int periods, const std::string& result_filepath) const;
};