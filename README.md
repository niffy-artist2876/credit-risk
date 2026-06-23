# Credit Risk Simulator
A C++ program that models credit risk using Markov Chains.

## How it Works
- Each borrower is assigned a credit rating state (AAA by default) with an exposure and loss rate.
- A markov chain models how borrowers transition between different credit states over time using a historical transition matrix.
- Over a time horizon, the simulator computes each borrower's probability of defaulting, then calculates the total expected loss.
- Summing across all borrowers gives the portfolio's total expected loss over that time horizon.

### Note: Transition matrix data is based on S&P historical averages and a synthetic portfolio.

## Dependencies
- C++ 17
- Cmake 3.15

## How to Run

1. Clone the repository
2. Navigate to the corresponding folder.
3. Run the following commands: 
```bash
cmake -S . -B build
cmake --build build
.\build\Debug\credit-risk.exe
```

## Output
![output](result.png)

### Note: Qt frontend coming soon