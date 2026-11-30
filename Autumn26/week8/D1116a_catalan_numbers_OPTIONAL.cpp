/*
 * 16th November drop-in additional tasks — Problem: Catalan Numbers
 * (progeng/16_nov)
 *
 * The Catalan numbers are a sequence of integers that appear in many counting
 * problems (matched brackets, dividing a polygon into triangles, paths through
 * a square grid).
 *
 * A Catalan number can be computed by using the Catalan numbers that come
 * before it. Let Ci denote the i-th Catalan number. Then:
 *     C0 = 1
 *     Cn = sum for i = 0 .. n-1 of  Ci * C(n-1-i),   for n >= 1
 * For example:
 *     C1 = C0C0 = 1
 *     C2 = C0C1 + C1C0 = 2
 *     C3 = C0C2 + C1C1 + C2C0 = 5
 * The first few Catalan numbers are therefore: 1, 1, 2, 5, 14, 42, 132, 429, ...
 *
 * Task
 * Write a C++ function that takes an integer n as input and returns a vector
 * containing all Catalan numbers from C0 to Cn, in order.
 * Your function should have the following declaration:
 *
 *     std::vector<unsigned long> catalan_numbers(int n);
 *
 * We use unsigned long instead of int because Catalan numbers grow quickly and
 * can become very large.
 *
 * Apply functional decomposition
 * Consider first writing a separate function that computes the k-th Catalan
 * number using a vector of all the preceding Catalan numbers (C0 to Ck-1).
 * You can then use this function appropriately to write catalan_numbers().
 *
 * Testing your function
 * Use the main() below. For example, if the user enters 5, the output should be:
 *     C0 = 1
 *     C1 = 1
 *     C2 = 2
 *     C3 = 5
 *     C4 = 14
 *     C5 = 42
 *
 * (Extension = D1116b_expression_counts_OPTIONAL.cpp)
 */

#include <iostream>
#include <vector>

// Write your functions here

int find_ith_catalan(std::vector<unsigned long> previous_numbers){
    int n{static_cast<int>(previous_numbers.size())};    
    unsigned long sum{0};
    for(int i{0}; i<n; i++){
        sum += previous_numbers[i]*previous_numbers[n-1-i];
    }
    return sum;
}

std::vector<unsigned long> catalan_numbers(int n){
    const unsigned long c_0{1};
    std::vector<unsigned long> out{c_0};
    for(int i{0}; i<n; i++){
        out.push_back(find_ith_catalan(out));
    }
    return out;
}

int main() {
    int n;

    std::cout << "Enter n: ";
    std::cin >> n;

    std::vector<unsigned long> numbers = catalan_numbers(n);

    for (int i = 0; i < numbers.size(); i++) {
        std::cout << "C" << i << " = " << numbers[i] << std::endl;
    }

    return 0;
}
