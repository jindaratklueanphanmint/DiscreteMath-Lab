// Lab2-2.cpp - Functions, Sequences, Summations, and Matrices
// (Rosen, Chapter 2, Sections 2.3, 2.4, 2.6)
// Self-study demonstration. Standard C++17 only; no external dependencies.
//
// All indices printed for sequences and matrices are the mathematical n/i values.
// Internally C++ uses zero-based indexing; the formulas below already use it.
// Finite checks illustrate properties but do not replace general proofs.

#include <cmath>
#include <cstddef>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using Mapping = std::map<int, int>;
using Matrix = std::vector<std::vector<int>>;

class Checker {
public:
    void check(bool condition, const std::string& label) {
        if (condition) {
            std::cout << "[PASS] " << label << '\n';
        } else {
            std::cout << "[FAIL] " << label << '\n';
            ++failures_;
        }
    }

    int failures() const { return failures_; }

private:
    int failures_ = 0;
};

void sectionHeader(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

std::string setToString(const std::set<int>& s) {
    std::ostringstream out;
    out << '{';
    bool first = true;
    for (int value : s) {
        if (!first) out << ", ";
        out << value;
        first = false;
    }
    out << '}';
    return out.str();
}

std::string mapToString(const Mapping& m) {
    std::ostringstream out;
    out << '{';
    bool first = true;
    for (const auto& p : m) {
        if (!first) out << ", ";
        out << p.first << "->" << p.second;
        first = false;
    }
    out << '}';
    return out.str();
}

std::string matrixToString(const Matrix& m) {
    std::ostringstream out;
    out << '{';
    for (std::size_t i = 0; i < m.size(); ++i) {
        if (i != 0) out << ", ";
        out << '{';
        for (std::size_t j = 0; j < m[i].size(); ++j) {
            if (j != 0) out << ", ";
            out << m[i][j];
        }
        out << '}';
    }
    out << '}';
    return out.str();
}

void printMatrix(const std::string& label, const Matrix& m) {
    std::cout << label << " = " << matrixToString(m) << "  ("
              << m.size() << "x" << (m.empty() ? 0 : m.front().size()) << ")\n";
}

std::set<int> domainOf(const Mapping& f) {
    std::set<int> result;
    for (const auto& p : f) result.insert(p.first);
    return result;
}

std::set<int> rangeOf(const Mapping& f) {
    std::set<int> result;
    for (const auto& p : f) result.insert(p.second);
    return result;
}

// A std::map gives exactly one image per key, so multi-valued relations cannot
// be represented directly. We additionally verify the declared domain/codomain.
bool isFunctionInto(const Mapping& f, const std::set<int>& declaredDomain,
                    const std::set<int>& codomain) {
    if (domainOf(f) != declaredDomain) return false;
    for (const auto& p : f) {
        if (codomain.count(p.second) == 0) return false;
    }
    return true;
}

bool isInjective(const Mapping& f) {
    return rangeOf(f).size() == f.size();
}

bool isSurjective(const Mapping& f, const std::set<int>& codomain) {
    return rangeOf(f) == codomain;
}

// Inverse on the range. It is a true inverse on the declared codomain only
// when the function is bijective onto that codomain.
Mapping inverseOnRange(const Mapping& f) {
    Mapping inverse;
    for (const auto& p : f) inverse[p.second] = p.first;
    return inverse;
}

Mapping compose(const Mapping& g, const Mapping& f) {  // (g o f)(x) = g(f(x))
    Mapping result;
    for (const auto& p : f) {
        const auto it = g.find(p.second);
        if (it == g.end()) {
            throw std::invalid_argument("composition domains are incompatible");
        }
        result[p.first] = it->second;
    }
    return result;
}

std::set<int> imageOfSubset(const Mapping& f, const std::set<int>& subset) {
    std::set<int> result;
    for (int x : subset) {
        const auto it = f.find(x);
        if (it != f.end()) result.insert(it->second);
    }
    return result;
}

bool isRectangular(const Matrix& m) {
    if (m.empty()) return true;
    const std::size_t cols = m.front().size();
    for (const auto& row : m) {
        if (row.size() != cols) return false;
    }
    return true;
}

void requireRectangular(const Matrix& m, const std::string& name) {
    if (!isRectangular(m)) throw std::invalid_argument(name + " is not rectangular");
}

std::size_t rowCount(const Matrix& m) { return m.size(); }
std::size_t columnCount(const Matrix& m) { return m.empty() ? 0 : m.front().size(); }

Matrix identityMatrix(std::size_t n) {
    Matrix result(n, std::vector<int>(n, 0));
    for (std::size_t i = 0; i < n; ++i) result[i][i] = 1;
    return result;
}

Matrix zerosLike(const Matrix& m) {
    return Matrix(rowCount(m), std::vector<int>(columnCount(m), 0));
}

Matrix add(const Matrix& a, const Matrix& b) {
    requireRectangular(a, "a");
    requireRectangular(b, "b");
    if (rowCount(a) != rowCount(b) || columnCount(a) != columnCount(b)) {
        throw std::invalid_argument("matrix addition needs equal dimensions");
    }
    Matrix result = a;
    for (std::size_t i = 0; i < rowCount(a); ++i) {
        for (std::size_t j = 0; j < columnCount(a); ++j) result[i][j] += b[i][j];
    }
    return result;
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    requireRectangular(a, "a");
    requireRectangular(b, "b");
    if (columnCount(a) != rowCount(b)) {
        throw std::invalid_argument("matrix multiplication needs compatible dimensions");
    }
    Matrix result(rowCount(a), std::vector<int>(columnCount(b), 0));
    for (std::size_t i = 0; i < rowCount(a); ++i) {
        for (std::size_t k = 0; k < columnCount(a); ++k) {
            for (std::size_t j = 0; j < columnCount(b); ++j) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return result;
}

Matrix transpose(const Matrix& m) {
    requireRectangular(m, "m");
    Matrix result(columnCount(m), std::vector<int>(rowCount(m), 0));
    for (std::size_t i = 0; i < rowCount(m); ++i) {
        for (std::size_t j = 0; j < columnCount(m); ++j) result[j][i] = m[i][j];
    }
    return result;
}

bool isZeroOne(const Matrix& m) {
    for (const auto& row : m) {
        for (int value : row) {
            if (value != 0 && value != 1) return false;
        }
    }
    return true;
}

Matrix booleanProduct(const Matrix& a, const Matrix& b) {
    requireRectangular(a, "a");
    requireRectangular(b, "b");
    if (!isZeroOne(a) || !isZeroOne(b)) {
        throw std::invalid_argument("Boolean product requires zero-one matrices");
    }
    if (columnCount(a) != rowCount(b)) {
        throw std::invalid_argument("Boolean product needs compatible dimensions");
    }
    Matrix result(rowCount(a), std::vector<int>(columnCount(b), 0));
    for (std::size_t i = 0; i < rowCount(a); ++i) {
        for (std::size_t j = 0; j < columnCount(b); ++j) {
            bool value = false;
            for (std::size_t k = 0; k < columnCount(a); ++k) {
                value = value || (a[i][k] == 1 && b[k][j] == 1);
            }
            result[i][j] = value ? 1 : 0;
        }
    }
    return result;
}

Matrix booleanJoin(const Matrix& a, const Matrix& b) {  // elementwise OR
    requireRectangular(a, "a");
    requireRectangular(b, "b");
    if (rowCount(a) != rowCount(b) || columnCount(a) != columnCount(b)) {
        throw std::invalid_argument("Boolean join needs equal dimensions");
    }
    Matrix result = a;
    for (std::size_t i = 0; i < rowCount(a); ++i) {
        for (std::size_t j = 0; j < columnCount(a); ++j) {
            result[i][j] = (a[i][j] == 1 || b[i][j] == 1) ? 1 : 0;
        }
    }
    return result;
}

Matrix booleanMeet(const Matrix& a, const Matrix& b) {  // elementwise AND
    requireRectangular(a, "a");
    requireRectangular(b, "b");
    if (rowCount(a) != rowCount(b) || columnCount(a) != columnCount(b)) {
        throw std::invalid_argument("Boolean meet needs equal dimensions");
    }
    Matrix result = a;
    for (std::size_t i = 0; i < rowCount(a); ++i) {
        for (std::size_t j = 0; j < columnCount(a); ++j) {
            result[i][j] = (a[i][j] == 1 && b[i][j] == 1) ? 1 : 0;
        }
    }
    return result;
}

std::vector<int> arithmeticTerms(std::size_t count) {  // a_n = 2 + 3n
    std::vector<int> result;
    for (std::size_t n = 0; n < count; ++n) result.push_back(2 + 3 * static_cast<int>(n));
    return result;
}

std::vector<int> geometricTerms(std::size_t count) {  // a_n = 2^n, built without pow
    std::vector<int> result;
    int term = 1;
    for (std::size_t n = 0; n < count; ++n) {
        result.push_back(term);
        term *= 2;
    }
    return result;
}

std::vector<int> fibonacciTerms(std::size_t count) {  // F_0=0, F_1=1, F_n=F_(n-1)+F_(n-2)
    std::vector<int> result;
    int previous = 0;
    int current = 1;
    for (std::size_t n = 0; n < count; ++n) {
        result.push_back(previous);
        const int next = previous + current;
        previous = current;
        current = next;
    }
    return result;
}

void printSequence(const std::string& name, const std::vector<int>& terms) {
    std::cout << name << "\n  n:   ";
    for (std::size_t n = 0; n < terms.size(); ++n) std::cout << n << ' ';
    std::cout << "\n  a_n: ";
    for (int value : terms) std::cout << value << ' ';
    std::cout << '\n';
}

int main() {
    Checker checker;

    std::cout << "Lab 2-2: Functions, Sequences, Summations, and Matrices\n";
    std::cout << "Finite examples are checked, but a finite test is not a mathematical proof.\n";

    // ------------------------------------------------------------------
    // Activity 1: Functions (Section 2.3)
    // ------------------------------------------------------------------
    sectionHeader("Activity 1: Functions");
    const std::set<int> domain = {1, 2, 3};
    const std::set<int> codomain = {2, 4, 6};
    const Mapping f = {{1, 2}, {2, 4}, {3, 6}};

    std::cout << "Domain   = " << setToString(domain) << '\n';
    std::cout << "Codomain = " << setToString(codomain) << '\n';
    std::cout << "f        = " << mapToString(f) << '\n';
    checker.check(isFunctionInto(f, domain, codomain), "f maps every domain element exactly once into the codomain");
    checker.check(rangeOf(f) == codomain, "range(f) equals the codomain");
    checker.check(isInjective(f), "f is injective");
    checker.check(isSurjective(f, codomain), "f is surjective");
    checker.check(isInjective(f) && isSurjective(f, codomain), "f is bijective");

    const Mapping inverse = inverseOnRange(f);
    std::cout << "f^-1 (on range) = " << mapToString(inverse) << '\n';
    bool inverseWorks = true;
    for (const auto& p : f) {
        if (inverse.at(p.second) != p.first) inverseWorks = false;
    }
    checker.check(inverseWorks, "inverse undoes f on the range");
    checker.check(rangeOf(inverse) == domain, "inverse range is the original domain");

    const Mapping g = {{2, 10}, {4, 20}, {6, 30}};
    const Mapping gf = compose(g, f);
    std::cout << "g = " << mapToString(g) << '\n';
    std::cout << "(g o f) = " << mapToString(gf) << "  [apply f first, then g]\n";
    bool compositionValid = true;
    for (const auto& p : f) {
        if (gf.at(p.first) != g.at(p.second)) compositionValid = false;
    }
    checker.check(compositionValid, "(g o f)(x) = g(f(x)) for every x in the domain");

    const Mapping identityOnDomain = {{1, 1}, {2, 2}, {3, 3}};
    const Mapping identityOnCodomain = {{2, 2}, {4, 4}, {6, 6}};
    checker.check(compose(f, identityOnDomain) == f && compose(identityOnCodomain, f) == f,
                  "identity functions on domain/codomain leave f unchanged under composition");
    const std::set<int> subset = {1, 3};
    std::cout << "image of " << setToString(subset) << " under f = "
              << setToString(imageOfSubset(f, subset)) << '\n';

    const Mapping h = {{1, 2}, {2, 2}, {3, 4}};
    std::cout << "Contrast h = " << mapToString(h) << " with codomain " << setToString(codomain) << '\n';
    checker.check(!isInjective(h), "h is not injective (1 and 2 share image 2)");
    checker.check(!isSurjective(h, codomain), "h is not surjective (6 has no preimage)");
    const std::set<int> largerCodomain = {2, 4, 6, 8};
    checker.check(isInjective(f) && !isSurjective(f, largerCodomain),
                  "f is injective but not surjective into a larger codomain");
    checker.check(inverseOnRange(h).size() < h.size(),
                  "a non-injective map cannot be inverted on its range");

    const double x = -2.3;
    std::cout << "floor(" << x << ") = " << static_cast<int>(std::floor(x))
              << "; ceil(" << x << ") = " << static_cast<int>(std::ceil(x)) << '\n';
    checker.check(std::floor(x) == -3.0, "floor(-2.3) = -3");
    checker.check(std::ceil(x) == -2.0, "ceil(-2.3) = -2");
    std::cout << "A std::map cannot hold two outputs for one key; multi-valued\n";
    std::cout << "relations need a different representation (e.g. map<int, set<int>>).\n";

    // ------------------------------------------------------------------
    // Activity 2: Sequences (Section 2.4)
    // ------------------------------------------------------------------
    sectionHeader("Activity 2: Sequences (first six terms)");
    const std::vector<int> arithmetic = arithmeticTerms(6);
    const std::vector<int> geometric = geometricTerms(6);
    const std::vector<int> fibonacci = fibonacciTerms(6);
    printSequence("Arithmetic a_n = 2 + 3n (explicit)", arithmetic);
    printSequence("Geometric a_n = 2^n (explicit)", geometric);
    printSequence("Fibonacci F_0=0, F_1=1 (recursive)", fibonacci);

    bool arithmeticStep = true;
    for (std::size_t i = 1; i < arithmetic.size(); ++i) {
        if (arithmetic[i] - arithmetic[i - 1] != 3) arithmeticStep = false;
    }
    checker.check(arithmeticStep, "arithmetic sequence has common difference 3");
    bool geometricStep = true;
    for (std::size_t i = 1; i < geometric.size(); ++i) {
        if (geometric[i] != 2 * geometric[i - 1]) geometricStep = false;
    }
    checker.check(geometricStep, "geometric sequence has common ratio 2");
    bool fibonacciStep = true;
    for (std::size_t i = 2; i < fibonacci.size(); ++i) {
        if (fibonacci[i] != fibonacci[i - 1] + fibonacci[i - 2]) fibonacciStep = false;
    }
    checker.check(fibonacciStep, "Fibonacci recurrence holds for computed terms");
    std::cout << "Explicit definitions compute a_n directly; recursive definitions use\n";
    std::cout << "previous terms. Small integers are used to avoid int overflow.\n";

    // ------------------------------------------------------------------
    // Activity 3: Summations (Section 2.4)
    // ------------------------------------------------------------------
    sectionHeader("Activity 3: Summations (n = 5): loop vs closed form");
    const int n = 5;
    long long loopSumK = 0;
    long long loopSumSq = 0;
    long long loopSumCube = 0;
    long long loopSumPow = 0;
    long long termPow = 1;  // 2^0
    long long loopSumLinear = 0;
    for (int k = 1; k <= n; ++k) {
        loopSumK += k;
        loopSumSq += 1LL * k * k;
        loopSumCube += 1LL * k * k * k;
        loopSumLinear += 2LL * k + 3;
    }
    for (int k = 0; k < n; ++k) {
        loopSumPow += termPow;
        termPow *= 2;
    }

    const long long closedSumK = 1LL * n * (n + 1) / 2;
    const long long closedSumSq = 1LL * n * (n + 1) * (2 * n + 1) / 6;
    const long long closedSumCube = closedSumK * closedSumK;
    const long long closedSumPow = (1LL << n) - 1;
    const long long closedSumLinear = 2 * closedSumK + 3LL * n;

    std::cout << "sum k, k=1..n       : loop = " << loopSumK
              << ", closed n(n+1)/2 = " << closedSumK << '\n';
    std::cout << "sum k^2, k=1..n     : loop = " << loopSumSq
              << ", closed n(n+1)(2n+1)/6 = " << closedSumSq << '\n';
    std::cout << "sum k^3, k=1..n     : loop = " << loopSumCube
              << ", closed [n(n+1)/2]^2 = " << closedSumCube << '\n';
    std::cout << "sum 2^k, k=0..n-1   : loop = " << loopSumPow
              << ", closed 2^n-1 = " << closedSumPow << '\n';
    std::cout << "sum (2k+3), k=1..n  : loop = " << loopSumLinear
              << ", closed 2*sum(k)+3n = " << closedSumLinear << '\n';

    checker.check(loopSumK == closedSumK, "sum k agrees with closed form");
    checker.check(loopSumSq == closedSumSq, "sum k^2 agrees with closed form");
    checker.check(loopSumCube == closedSumCube, "sum k^3 agrees with closed form");
    checker.check(loopSumPow == closedSumPow, "geometric sum 2^k agrees with closed form");
    checker.check(loopSumLinear == closedSumLinear, "linearity: sum(2k+3) = 2*sum(k)+3n");
    std::cout << "Linearity and splitting justify these identities. General geometric sum:\n";
    std::cout << "sum_{k=0}^{n-1} r^k = (r^n - 1)/(r - 1) for r != 1, and n for r = 1.\n";
    std::cout << "Integer arithmetic is used instead of floating-point pow().\n";

    // ------------------------------------------------------------------
    // Activity 4: Matrices (Section 2.6)
    // ------------------------------------------------------------------
    sectionHeader("Activity 4: Matrices (ordinary and Boolean)");
    try {
        const Matrix A = {{1, 2}, {3, 4}};
        const Matrix B = {{2, 0}, {1, 2}};
        const Matrix Cmat = {{1, 1}, {0, 1}};
        const Matrix zero = zerosLike(A);
        const Matrix I = identityMatrix(rowCount(A));

        printMatrix("A", A);
        printMatrix("B", B);
        printMatrix("C", Cmat);

        const Matrix sumAB = add(A, B);
        const Matrix AB = multiply(A, B);
        const Matrix BA = multiply(B, A);
        printMatrix("A+B", sumAB);
        printMatrix("AB", AB);
        printMatrix("BA", BA);
        checker.check(AB != BA, "ordinary multiplication is not commutative for A and B");

        checker.check(add(A, B) == add(B, A), "addition is commutative");
        checker.check(add(add(A, B), Cmat) == add(A, add(B, Cmat)), "addition is associative");
        checker.check(add(A, zero) == A, "additive identity: A + 0 = A");
        checker.check(multiply(A, I) == A && multiply(I, A) == A, "multiplicative identity: AI = IA = A");
        checker.check(multiply(multiply(A, B), Cmat) == multiply(A, multiply(B, Cmat)),
                      "multiplication is associative for these matrices");
        checker.check(multiply(A, add(B, Cmat)) == add(multiply(A, B), multiply(A, Cmat)),
                      "right distributivity: A(B+C) = AB+AC");
        checker.check(multiply(add(A, B), Cmat) == add(multiply(A, Cmat), multiply(B, Cmat)),
                      "left distributivity: (A+B)C = AC+BC");
        checker.check(transpose(transpose(A)) == A, "transpose involution: (A^T)^T = A");
        checker.check(transpose(AB) == multiply(transpose(B), transpose(A)),
                      "transpose of product: (AB)^T = B^T A^T");

        const Matrix incompatible = {{1, 2, 3}};
        bool threw = false;
        try {
            (void)add(A, incompatible);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        checker.check(threw, "incompatible matrix addition is rejected");

        const Matrix Z = {{1, 1}, {0, 1}};
        const Matrix W = {{1, 0}, {1, 1}};
        const Matrix boolZW = booleanProduct(Z, W);
        const Matrix ordinaryZW = multiply(Z, W);
        printMatrix("Z (zero-one)", Z);
        printMatrix("W (zero-one)", W);
        printMatrix("Boolean product Z (.) W", boolZW);
        printMatrix("Ordinary product ZW", ordinaryZW);
        printMatrix("Boolean join Z OR W", booleanJoin(Z, W));
        printMatrix("Boolean meet Z AND W", booleanMeet(Z, W));
        checker.check(isZeroOne(boolZW), "Boolean product entries stay in {0,1}");
        checker.check(boolZW != ordinaryZW, "Boolean and ordinary multiplication differ here");
        std::cout << "Boolean product uses OR over AND, not ordinary sum over product.\n";
        std::cout << "Extensions: elementwise join/meet, Boolean powers, and matrix powers.\n";
    } catch (const std::exception& e) {
        checker.check(false, std::string("matrix operations completed: ") + e.what());
    }

    // ------------------------------------------------------------------
    // Self-study reminders (see skill-lab2.md)
    // ------------------------------------------------------------------
    sectionHeader("Self-study exercises");
    std::cout << "1. Build an injective non-surjective function and a surjective non-injective one.\n";
    std::cout << "2. Generate ten terms of a geometric sequence with ratio 3 and of Fibonacci.\n";
    std::cout << "3. Verify summation formulas for n=1..20; test n=0 as an empty sum.\n";
    std::cout << "4. Multiply a 2x3 by a 3x2 matrix; calculate one entry by hand.\n";
    std::cout << "5. Implement Boolean join/meet and compare Boolean and ordinary products.\n";

    sectionHeader("Summary");
    if (checker.failures() == 0) {
        std::cout << "All finite checks passed.\n";
    } else {
        std::cout << checker.failures() << " check(s) failed.\n";
    }
    return checker.failures() == 0 ? 0 : 1;
}
