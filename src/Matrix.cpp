#include "../include/Matrix.hpp"
#include <stdexcept>
#include <cmath>
#include <iomanip>
#include <vector>

int Matrix::rows() const{
    return rows_;
}

int Matrix::cols() const{
    return cols_;
}

double& Matrix::at(int row, int col){
    return data_[row*cols_ + col];
}

const double& Matrix::at(int row, int col) const{
    return data_[row*cols_ + col];
}; 

Matrix Matrix::operator*(const Matrix& other) const {
    if(cols_ != other.rows_) throw std::invalid_argument("Dimensions incompatible for multiplication.");

    Matrix result(rows_, other.cols_, 0.0);

    for(int i = 0; i<rows_; i++){
        for(int j = 0; j<other.cols_; j++){
            for(int k = 0; k<cols_; k++){
                result.at(i, j) += this->at(i, k) * other.at(k, j);
            }
        }
    }

    return result;
}

Matrix Matrix::identity(int n) const{
    Matrix id(n, n, 0.0);
    for(int i = 0; i<n; i++){
        id.at(i, i) = 1.0;
    }
    return id;

}

Matrix Matrix::power(int k) const{
    if(cols_ != rows_) throw std::invalid_argument("Not a square matrix.");

    Matrix result = identity(rows_);

    Matrix base = *this;

    while(k>0){
        if(k%2) result = result*base;
        base = base*base;
        k/=2;
    }
    return result;
}

std::vector<double> Matrix::leftMultiply(const std::vector<double>& v) const{
    if(v.size()!= cols_) throw std::invalid_argument("Dimensions incompatible for multiplication.");
    std::vector<double> result(cols_, 0.0);
    for(int j = 0; j<cols_; j++){
        for(int i = 0; i<rows_; i++){
            result[j] += this->at(i, j) * v[i];
        }
    }
    return result;
}

std::vector<double> Matrix::multiplyVector(const std::vector<double>& v) const{
    if(v.size()!= cols_) throw std::invalid_argument("Dimensions incompatible for multiplication.");
    std::vector<double> result(rows_, 0.0);
    for(int i = 0; i<rows_; i++){
        for(int j = 0; j<cols_; j++){
            result[i] += this->at(i, j) * v[j];
        }
    }
    return result;
}

bool Matrix::isRowStochastic(double tolerance) const{
    
    for(int i = 0; i<rows_; i++){
        double rowSum = 0.0;
        for(int j = 0; j<cols_; j++){
            if(this->at(i, j)<0) return false;
            rowSum += this->at(i, j);
        }
        if(std::abs(rowSum-1.0)>tolerance) return false;
    }
    return true;
}

void Matrix::normalizeRows(){
    for(int i = 0; i<rows_; i++){
        double rowSum = 0.0;
        for(int j = 0; j<cols_; j++){
            rowSum += this->at(i, j);
        }

        if(rowSum==0.0) throw std::runtime_error("Division by zero");

        for(int j = 0; j<cols_; j++){
            this->at(i, j)/=rowSum;
        }
    }
}

void Matrix::print(std::ostream& out) const{
    for(int i = 0; i<rows_; i++){
        for(int j = 0; j<cols_; j++){
            out << std::setw(10) << std::setprecision(4) << std::fixed << this->at(i, j);
        }
        out << "\n";
    }
}