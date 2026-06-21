#include "../include/Simulator.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

void Simulator::run(int periods, const std::string& result_filepath) const{

    std::ofstream csv_file(result_filepath);

    if (!csv_file.is_open()) {
        std::cerr << "Error: Could not create or open the file!" << std::endl;
        return;
    }

    std::cout << "ID          State     PD        EL" << "\n";
    csv_file << "ID          State     PD        EL\n";

    std::cout << "-----------------------------------------" << "\n";
    csv_file << "-----------------------------------------\n";

    const std::vector<Borrower> borrowers = portfolio_.getBorrowers();
    double totalEL = 0;
    for(const auto& borrower : borrowers){
         double pd = mc_.getDefaultProbability(borrower.currentState, periods);
         int state = borrower.currentState;
         double el = borrower.expectedLoss(pd);
         totalEL += el;
          std::cout << std::left << std::setw(12) << borrower.id 
          << std::setw(10) << state 
          << std::setw(12) << pd 
          << std::setw(15) << el << "\n";         
         csv_file << std::left << std::setw(12) << borrower.id 
          << std::setw(10) << state 
          << std::setw(12) << pd 
          << std::setw(15) << el << "\n";  
    }
    std::cout << "-----------------------------------------" << "\n";
    csv_file << "-----------------------------------------\n";

    
    std::cout << "Total Expected Loss:        " << std::fixed << std::setprecision(2) << totalEL << "\n";
    csv_file << "Total Expected Loss:        "  << std::fixed << std::setprecision(2) << totalEL << "\n";

}