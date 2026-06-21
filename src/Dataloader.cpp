#include "../include/Dataloader.hpp"
#include "../include/Borrower.hpp"
#include "../include/Matrix.hpp"
#include <fstream>
#include <sstream>
#include <vector>

Matrix Dataloader::loadTransitionMatrix(const std::string& filepath){
    std::ifstream transMatrix(filepath);
    
    if(!transMatrix) throw std::runtime_error("Transition matrix could not be loaded.");
    std::string token;
    std::vector<double> row;
    std::string line;
    std::vector<std::vector<double>> matrix;
    
    while(std::getline(transMatrix, line)){
        std::stringstream ss(line);
        while(std::getline(ss, token, ',')){
            if (!token.empty() && token.back() == '\r') token.pop_back();
            row.push_back(std::stod(token));
        }
        matrix.push_back(row);
        row.clear();
    }
    Matrix res(matrix.size(), matrix[0].size());
    for(int i = 0; i<matrix.size(); i++){
        for(int j = 0; j<matrix[0].size(); j++){
            res.at(i, j) = matrix[i][j];
        }
    }
    res.normalizeRows();
    return res;
    
}


std::vector<Borrower> Dataloader::loadPortfolio(const std::string& filepath){
    std::ifstream portfolio_file(filepath);

    if(!portfolio_file) throw std::runtime_error("Portfolio could not be loaded.");

    std::string token;
    std::string line;
    std::vector<Borrower> portfolio;
    std::getline(portfolio_file, line);
    while(std::getline(portfolio_file, line)){
        std::stringstream ss(line);
        std::getline(ss, token, ',');
        std::string id = token;
        std::getline(ss, token, ',');
        const int currentState = std::stoi(token);
        std::getline(ss, token, ',');
        double ead = std::stod(token);
        std::getline(ss, token, ',');
        double lgd = std::stod(token);
        Borrower b(id, currentState, ead, lgd);
        portfolio.push_back(b);
    }
    return portfolio;
}