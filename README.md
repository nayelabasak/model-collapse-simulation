# Model Collapse Simulation (C++)

C++ numerical simulations accompanying my article on recursive model collapse.

## Structure
- **`01_gaussian_variance_decay.cpp`**: Monte Carlo verification of Gaussian variance decay, $\sigma_t^2 = \left(\frac{N-1}{N}\right)^t \sigma_0^2$.
- **`docs/`**: Theoretical article covering the Gaussian shrinking bell, probability simplex boundary extinction, and $\alpha$-mixture stabilization.

## Compile & Run
```bash
g++ -O2 -std=c++17 01_gaussian_variance_decay.cpp -o variance_decay
./variance_decay
