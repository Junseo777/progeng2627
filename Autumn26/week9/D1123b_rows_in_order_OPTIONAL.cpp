/*
 * 23rd November drop-in additional tasks — Problem: Binary Matrices
 * (b) Checking Whether the Rows Are in Order   (progeng/23_nov)
 *
 * (Problem description and example matrices: see D1123a_next_binary_OPTIONAL.cpp)
 *
 * Write a function called rows_in_order() that takes a binary matrix and
 * checks whether each row represents the binary number immediately following
 * the number in the previous row.
 *
 * The function should return true if all rows are in order, and false
 * otherwise. It should also use a reference parameter to report the index of
 * the first row that is not in the correct order. If all rows are in order,
 * this index should be -1.
 *
 * You should use the next_binary() function from part (a) in a meaningful way
 * when implementing rows_in_order().
 *
 * The main() below should output:
 *     Rows are not in order
 *     First incorrect row: 6
 *
 * Write the function and test it using different binary matrices, including
 * matrices that are correctly ordered and matrices where the numbers are not
 * in the correct order. Your tests should include matrices with different
 * numbers of rows and columns, and sequences starting from different binary
 * numbers.
 *
 * Note that, for this part, wrapping from all 1s back to all 0s should not be
 * considered in order.
 *
 * (Copy next_binary() from D1123a_next_binary_OPTIONAL.cpp.)
 */

#include <iostream>
#include <vector>

// Write next_binary() and rows_in_order() here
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
       
bool rows_in_order(const std::vector<std::vector<int>>& binary_matrix, int& row){
    for(int i=1; i<static_cast<int>(binary_matrix.size());i++){
        std::vector<int> tmp{binary_matrix[i-1]};
        next_binary(tmp);
        bool flag{false};
        for(std::size_t j{0}; j<binary_matrix[0].size(); j++){
            if(binary_matrix[i-1][j]==0){
                flag = true;
            }
            if(binary_matrix[i][j]!=tmp[j]){
                row = i;
                return false;
            }
        }
        if(!flag){
            row = i;
        return false;
        }
        

    }
    row = -1;
    return true;
}


int main() {
    std::vector<std::vector<int>> matrix = {
        {0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0},
        {0, 1, 1, 0, 1},
        {0, 1, 1, 1, 0},
        {0, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 1, 0}
    };

    int row = -1;

    if (rows_in_order(matrix, row)) {
        std::cout << "Rows are in order" << std::endl;
    } else {
        std::cout << "Rows are not in order" << std::endl;
        std::cout << "First incorrect row: " << row << std::endl;
    }

    return 0;
}
