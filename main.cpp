#include "include/Dataloader.hpp"
#include "include/MarkovChain.hpp"
#include "include/Portfolio.hpp"
#include "include/Simulator.hpp"
#include <stdexcept>
#include <iostream>

int main()
{
    try
    {
        const Matrix mat = Dataloader::loadTransitionMatrix("data/transition_matrix.csv");

        const MarkovChain mc(mat, 6);

        const std::vector<Borrower> borrowers = Dataloader::loadPortfolio("data/portfolio.csv");

        const Portfolio portfolio(borrowers);

        Simulator runner(portfolio, mc);

        runner.run(5, "data/results.csv");
    }
    catch(const std::exception& e){
        std::cerr << "Caught an error: " << e.what() << "\n";
    }
    std::cout << "Simulation complete, go away now" << "\n";
}
