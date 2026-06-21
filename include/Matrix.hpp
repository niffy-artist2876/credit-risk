#pragma once
#include <vector>
#include <ostream>

class Matrix{
    private:
        int rows_, cols_;
        std::vector<double> data_;

        Matrix identity(int n) const ;

    public:
        Matrix(int rows, int cols, double initVal=0.0) : rows_(rows), cols_(cols), data_(rows*cols, initVal){};

        double& at(int row, int col);

        int rows() const;
        int cols() const;

        const double& at(int row, int col) const;

        Matrix operator*(const Matrix& other) const;

        Matrix power(int k) const;

        std::vector<double> leftMultiply(const std::vector<double>& v) const;
        
        std::vector<double> multiplyVector(const std::vector<double>& v) const ;

        bool isRowStochastic(double tolerance = 1e-6) const;

        void normalizeRows();

        void print(std::ostream& out) const;



};
