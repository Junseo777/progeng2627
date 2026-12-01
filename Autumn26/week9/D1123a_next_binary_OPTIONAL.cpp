/*
 * 23rd November drop-in additional tasks — Problem: Binary Matrices
 * (a) Finding the Next Binary Number   (progeng/23_nov)
 *
 * An application stores binary numbers in a matrix containing only 0s and 1s.
 * Each row represents a binary number, with the leftmost digit being the most
 * significant. A matrix with n columns can store binary numbers in the range
 * 0 to 2^n - 1, with one number in each row. However, the matrix does not
 * necessarily contain all the numbers in this range, nor does it have to
 * start from zero.
 *
 * The numbers are expected to appear in order, without gaps. In other words,
 * each row should represent the number immediately following the one in the
 * previous row. However, the numbers may sometimes be out of order, and the
 * application needs to be able to detect this.
 *
 * Example matrices from the page (each column = one matrix; first three in
 * order, fourth not in order — its first wrong row is row 6, counting from 0):
 *     2x1      4x2      6x4        9x5
 *     0        0 0      0 1 0 1    0 1 0 1 0
 *     1        0 1      0 1 1 0    0 1 0 1 1
 *              1 0      0 1 1 1    0 1 1 0 0
 *              1 1      1 0 0 0    0 1 1 0 1
 *                       1 0 0 1    0 1 1 1 0
 *                       1 0 1 0    0 1 1 1 1
 *                                  1 0 0 0 1
 *                                  1 0 0 0 0
 *                                  1 0 0 1 0
 *
 * (a) As a first step towards solving this problem, write a function called
 * next_binary() that takes a vector of integers representing a binary number
 * and modifies it to contain the next binary number in order.
 * For example, if the vector contains 0101 (5), the function should change it
 * to 0110 (6). Similarly, 0111 (7) should become 1000 (8).
 * Think about how adding one to a binary number affects its digits, starting
 * from the rightmost digit.
 *
 * The main() below should output:
 *     1000
 *
 * If the number already consists entirely of 1s, the function should change
 * all its digits to 0s. For example, 1111 becomes 0000.
 * Test your function with different binary numbers, including numbers ending
 * in 0, numbers ending in several 1s, and numbers consisting entirely of 1s.
 */

#include <iostream>
#include <vector>

// Write next_binary() here

int i_first_zero(const std::vector<int>& v_ints){
    for(int i=v_ints.size()-1; i>=0; i--){
        if(v_ints[i]==0){
            return i;
        }
    }
    return -1;
} 


void next_binary(std::vector<int>& v_ints){
    int i_first_0{i_first_zero(v_ints)};
    if(i_first_0 == -1){
        for(std::size_t i{0}; i<v_ints.size(); i++){
            v_ints[i] = 0;
        }
    }
    else{
        v_ints[i_first_0] = 1;
        for(int i{i_first_0 + 1}; i<v_ints.size(); i++){
            v_ints[i] = 0;   
        }
    }
}
       
    

int main() {
    std::vector<int> number = {0, 1, 1, 1};

    next_binary(number);

    for (int i = 0; i < number.size(); i++) {
        std::cout << number[i];
    }

    std::cout << std::endl;

    return 0;
}
