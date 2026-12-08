# Reed Solomon Encoding
This project is an implementation of Original View Reed Solomon, the original version presented in the paper. The input values are taken as coefficients of an N-Degree polynomial. Several values are then passed through the function and sent.

For decoding, Gao's algorithm is used. This reduces an exponential problem to a polynomial one, making it usable.

All of the math takes place in a 256 element Galois field to ensure numerical accuracy and eliminate floating point error.

## Resources
[Reed-Solomon Error Correcting Codes from the Bottom Up](https://tomverbeure.github.io/2022/08/07/Reed-Solomon.html)

[A New Algorithm for Decoding Reed-Solomon Codes](https://www.math.clemson.edu/~sgao/papers/RS.pdf)

[Lagrange Interpolating Polynomial](https://mathworld.wolfram.com/LagrangeInterpolatingPolynomial.html)
