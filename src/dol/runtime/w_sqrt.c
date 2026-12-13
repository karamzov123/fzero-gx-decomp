extern double __ieee754_sqrt(double);

double sqrt(double x) {
    return __ieee754_sqrt(x);
}
