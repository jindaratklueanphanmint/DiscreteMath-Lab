// Lab2-1.cpp - Basic Structures: Sets (Rosen, Chapter 2, Sections 2.1, 2.2, 2.5)
// Self-study demonstration. Standard C++17 only; no external dependencies.
//
// Notation used in the console output (plain ASCII for portability):
//   union(A,B)      = A U B
//   intersect(A,B)  = A n B
//   minus(A,B)      = A - B
//   complement(A,U) = A^c (relative to the declared universe U)
//   symDiff(A,B)    = A triangle B
//   isSubset(A,B)   = A subseteq B
//
// A finite example check is evidence, not a general proof. Identities below are
// tested on specific sets; a mathematical proof must reason about arbitrary sets.

#include <cstddef>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using Set = std::set<int>;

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

std::string setToString(const Set& s) {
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

void printSet(const std::string& label, const Set& s) {
    std::cout << label << " = " << setToString(s) << "; size = " << s.size() << '\n';
}

Set setUnion(const Set& a, const Set& b) {
    Set result = a;
    result.insert(b.begin(), b.end());
    return result;
}

Set intersect(const Set& a, const Set& b) {
    Set result;
    for (int value : a) {
        if (b.count(value) != 0) result.insert(value);
    }
    return result;
}

Set minus(const Set& a, const Set& b) {
    Set result;
    for (int value : a) {
        if (b.count(value) == 0) result.insert(value);
    }
    return result;
}

// Complement is always relative to an explicitly declared universe.
Set complement(const Set& s, const Set& universe) {
    return minus(universe, s);
}

Set symDiff(const Set& a, const Set& b) {
    return setUnion(minus(a, b), minus(b, a));
}

bool isSubset(const Set& a, const Set& b) {
    for (int value : a) {
        if (b.count(value) == 0) return false;
    }
    return true;
}

bool isProperSubset(const Set& a, const Set& b) {
    return isSubset(a, b) && a.size() < b.size();
}

// Power sets grow as 2^n; cap the input so this demonstration stays small.
std::vector<Set> powerSet(const Set& s) {
    const std::size_t n = s.size();
    if (n > 16) {
        throw std::invalid_argument("powerSet is limited to at most 16 elements");
    }
    const std::vector<int> elements(s.begin(), s.end());
    const std::size_t total = static_cast<std::size_t>(1ULL << n);

    std::vector<Set> result;
    result.reserve(total);
    for (std::size_t mask = 0; mask < total; ++mask) {
        Set subset;
        for (std::size_t i = 0; i < n; ++i) {
            if ((mask & (1ULL << i)) != 0) subset.insert(elements[i]);
        }
        result.push_back(subset);
    }
    return result;
}

std::vector<std::pair<int, int>> cartesianProduct(const Set& a, const Set& b) {
    std::vector<std::pair<int, int>> result;
    for (int x : a) {
        for (int y : b) result.emplace_back(x, y);
    }
    return result;
}

void printPairs(const std::string& label, const std::vector<std::pair<int, int>>& pairs) {
    std::ostringstream out;
    out << label << " = {";
    bool first = true;
    for (const auto& p : pairs) {
        if (!first) out << ", ";
        out << '(' << p.first << ',' << p.second << ')';
        first = false;
    }
    out << "}; count = " << pairs.size();
    std::cout << out.str() << '\n';
}

void sectionHeader(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

int main() {
    Checker checker;

    std::cout << "Lab 2-1: Sets, Set Operations, and Cardinality\n";
    std::cout << "Roster notation lists elements; set-builder notation states a rule.\n";
    std::cout << "std::set<int> stores sorted, unique elements; count() tests membership.\n";

    // ------------------------------------------------------------------
    // Activity 1: Sets and representations (Section 2.1)
    // ------------------------------------------------------------------
    sectionHeader("Activity 1: Sets and representations");

    const Set U = {1, 2, 3, 4, 5, 6};
    const Set A = {1, 2, 3};
    const Set B = {3, 4, 5};
    const Set C = {2, 4, 6};
    const Set empty;

    printSet("Universe U", U);
    printSet("A", A);
    printSet("B", B);
    printSet("C", C);
    printSet("Empty set", empty);

    checker.check(A.count(2) == 1, "2 is an element of A");
    checker.check(A.count(5) == 0, "5 is not an element of A");
    checker.check(isSubset(A, U), "A is a subset of U");
    checker.check(isSubset(B, U), "B is a subset of U");
    checker.check(isProperSubset(A, U), "A is a proper subset of U");
    checker.check(!isSubset(A, B), "A is not a subset of B");
    checker.check(isSubset(empty, A), "empty set is a subset of A");
    checker.check(A != B, "A and B are not equal sets");

    try {
        const std::vector<Set> pA = powerSet(A);
        std::cout << "P(A) has " << pA.size() << " subsets:\n";
        for (std::size_t i = 0; i < pA.size(); ++i) {
            std::cout << "  P(A)[" << i << "] = " << setToString(pA[i]) << '\n';
        }
        checker.check(pA.size() == (1ULL << A.size()), "power-set count matches 2^|A|");
    } catch (const std::exception& e) {
        checker.check(false, std::string("power-set generation failed: ") + e.what());
    }

    const auto axb = cartesianProduct(A, B);
    printPairs("A x B", axb);
    checker.check(axb.size() == A.size() * B.size(), "Cartesian product count matches |A|*|B|");

    // ------------------------------------------------------------------
    // Activity 2: Set operations and identities (Section 2.2)
    // ------------------------------------------------------------------
    sectionHeader("Activity 2: Set operations and identities (U = {1,2,3,4,5,6})");

    printSet("union(A,B)", setUnion(A, B));
    printSet("intersect(A,B)", intersect(A, B));
    printSet("minus(A,B)", minus(A, B));
    printSet("minus(B,A)", minus(B, A));
    printSet("complement(A,U)", complement(A, U));
    printSet("symDiff(A,B)", symDiff(A, B));

    // Identity laws
    checker.check(setUnion(A, empty) == A, "Identity: A U empty = A");
    checker.check(intersect(A, U) == A, "Identity: A n U = A");

    // Domination laws
    checker.check(setUnion(A, U) == U, "Domination: A U U = U");
    checker.check(intersect(A, empty) == empty, "Domination: A n empty = empty");

    // Idempotent laws
    checker.check(setUnion(A, A) == A, "Idempotent: A U A = A");
    checker.check(intersect(A, A) == A, "Idempotent: A n A = A");

    // Double complement
    checker.check(complement(complement(A, U), U) == A, "Double complement: (A^c)^c = A");

    // Commutative laws
    checker.check(setUnion(A, B) == setUnion(B, A), "Commutative: A U B = B U A");
    checker.check(intersect(A, B) == intersect(B, A), "Commutative: A n B = B n A");

    // Associative laws
    checker.check(setUnion(setUnion(A, B), C) == setUnion(A, setUnion(B, C)),
                  "Associative: (A U B) U C = A U (B U C)");
    checker.check(intersect(intersect(A, B), C) == intersect(A, intersect(B, C)),
                  "Associative: (A n B) n C = A n (B n C)");

    // Distributive laws
    checker.check(intersect(A, setUnion(B, C)) ==
                      setUnion(intersect(A, B), intersect(A, C)),
                  "Distributive: A n (B U C) = (A n B) U (A n C)");
    checker.check(setUnion(A, intersect(B, C)) ==
                      intersect(setUnion(A, B), setUnion(A, C)),
                  "Distributive: A U (B n C) = (A U B) n (A U C)");

    // De Morgan laws
    const Set Ac = complement(A, U);
    const Set Bc = complement(B, U);
    checker.check(complement(setUnion(A, B), U) == intersect(Ac, Bc),
                  "De Morgan: (A U B)^c = A^c n B^c");
    checker.check(complement(intersect(A, B), U) == setUnion(Ac, Bc),
                  "De Morgan: (A n B)^c = A^c U B^c");

    // Absorption laws
    checker.check(setUnion(A, intersect(A, B)) == A, "Absorption: A U (A n B) = A");
    checker.check(intersect(A, setUnion(A, B)) == A, "Absorption: A n (A U B) = A");

    // Complement laws
    checker.check(setUnion(A, Ac) == U, "Complement: A U A^c = U");
    checker.check(intersect(A, Ac) == empty, "Complement: A n A^c = empty");

    // Difference and symmetric difference
    checker.check(minus(A, B) == intersect(A, complement(B, U)),
                  "Difference: A - B = A n B^c");
    checker.check(symDiff(A, B) == setUnion(minus(A, B), minus(B, A)),
                  "Symmetric difference: A triangle B = (A-B) U (B-A)");

    // ------------------------------------------------------------------
    // Activity 3: Cardinality (Section 2.5)
    // ------------------------------------------------------------------
    sectionHeader("Activity 3: Cardinality");

    const std::vector<Set> pA = powerSet(A);
    const auto product = cartesianProduct(A, B);
    const Set unionAB = setUnion(A, B);
    const Set overlap = intersect(A, B);

    std::cout << "|A| = " << A.size() << ", |B| = " << B.size() << '\n';
    std::cout << "|P(A)| = " << pA.size() << " = 2^" << A.size() << '\n';
    std::cout << "|A x B| = " << product.size() << " = " << A.size() << " * " << B.size() << '\n';
    std::cout << "|A U B| = " << unionAB.size() << " = " << A.size() << " + " << B.size()
              << " - " << overlap.size() << '\n';

    checker.check(pA.size() == (1ULL << A.size()), "|P(A)| = 2^|A|");
    checker.check(product.size() == A.size() * B.size(), "|A x B| = |A|*|B|");
    checker.check(unionAB.size() == A.size() + B.size() - overlap.size(),
                  "Inclusion-exclusion: |A U B| = |A|+|B|-|A n B|");

    const Set D = {11, 12, 13};
    const std::vector<std::pair<int, int>> bijection = {{1, 11}, {2, 12}, {3, 13}};
    printPairs("bijection A -> D", bijection);
    printSet("D", D);
    std::set<int> images;
    bool injective = true;
    for (const auto& p : bijection) {
        if (!images.insert(p.second).second) injective = false;
    }
    checker.check(injective, "bijection A -> D is one-to-one");
    checker.check(images == D, "bijection A -> D is onto D");
    std::cout << "Equal finite cardinality means a bijection exists between the sets.\n";
    std::cout << "Infinite sets need a different argument: N and even N have equal cardinality\n";
    std::cout << "via n -> 2n, while R is uncountable. A finite enumeration cannot prove an\n";
    std::cout << "infinite-set claim.\n";

    // ------------------------------------------------------------------
    // Self-study reminders (see skill-lab2.md)
    // ------------------------------------------------------------------
    sectionHeader("Self-study exercises");
    std::cout << "1. Predict results, then change A and B to disjoint sets; repeat with A empty.\n";
    std::cout << "2. Implement generalized union/intersection for a collection of sets\n";
    std::cout << "   (define a universe if the intersection is over an empty collection).\n";
    std::cout << "3. Verify both De Morgan laws for every pair of subsets of {1,2,3}.\n";
    std::cout << "   This is still only a finite test, not a proof for all sets.\n";
    std::cout << "4. Construct a bijection between two five-element sets.\n";

    sectionHeader("Summary");
    if (checker.failures() == 0) {
        std::cout << "All finite checks passed.\n";
    } else {
        std::cout << checker.failures() << " check(s) failed.\n";
    }
    return checker.failures() == 0 ? 0 : 1;
}
