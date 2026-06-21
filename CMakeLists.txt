cmake_minimum_required(VERSION 3.15)
project(CreditRisk)
set(CMAKE_CXX_STANDARD 17)
add_executable(credit-risk main.cpp src/Matrix.cpp src/MarkovChain.cpp src/Borrower.cpp src/Dataloader.cpp src/Portfolio.cpp src/Simulator.cpp)
target_include_directories(credit-risk PRIVATE include/)

