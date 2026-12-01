/*
 * 23rd November drop-in additional tasks — Extension: Numbers with Gaps
 * (progeng/23_nov)
 *
 * So far, we have assumed that the binary numbers in the matrix should appear
 * consecutively, without any missing numbers. Now consider matrices where some
 * numbers may be missing from the sequence, creating gaps of different sizes.
 *
 * For example, the following matrix contains the numbers 2, 3, 6, 7, 11, and 12:
 *     0 0 0 1 0
 *     0 0 0 1 1
 *     0 0 1 1 0
 *     0 0 1 1 1
 *     0 1 0 1 1
 *     0 1 1 0 0
 * There are two gaps in this sequence. Between 3 and 6, the numbers 4 and 5
 * are missing, giving a gap of size 2. Between 7 and 11, the numbers 8, 9,
 * and 10 are missing, giving a gap of size 3. Therefore, the largest gap has
 * size 3.
 *
 * Write a function called largest_gap() that takes a binary matrix and returns
 * the size of the largest gap between consecutive rows. You can assume that
 * the numbers in the matrix are in ascending order, without repetitions, but
 * some numbers may be missing.
 *
 * If there are no missing numbers between any two consecutive rows, the
 * function should return 0.
 *
 * Think again about how you could use the next_binary() function from part (a)
 * in a meaningful way to solve this problem.
 *
 * The main() below should output:
 *     Largest gap: 3
 *
 * Test your function with different matrices, including matrices with no
 * gaps, matrices with several gaps of different sizes, and matrices containing
 * only one row.
 *
 * (Copy next_binary() from D1123a_next_binary_OPTIONAL.cpp.)
 */

#include <iostream>
#include <vector>

// Write next_binary() and largest_gap() here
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

    
bool equal_vector_check(const std::vector<int>& line, const std::vector<int>& test)
{
    for(std::size_t i{0}; i<line.size(); i++){
        if(line[i]!=test[i]){
            return false;
        }
    }
    return true;
}

int gap_size(std::vector<std::vector<int>> matrix, int i, std::vector<int>& tmp){
    int count{0};
    next_binary(tmp);
    while(!equal_vector_check(matrix[i], tmp)){
        count++;
        next_binary(tmp);
    }
    return count;
}

int largest_gap(std::vector<std::vector<int>> matrix){
    std::vector<int> tmp{matrix[0]};
    int l_gap_count{0};
    int l_gap_contender{};
    for(int i{1}; i<matrix.size(); i++){
        l_gap_contender=gap_size(matrix, i, tmp);
        if(l_gap_count < l_gap_contender){
            l_gap_count = l_gap_contender;
        }
    }

    return l_gap_count;
}



int main() {
    std::vector<std::vector<int>> matrix = {
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 1, 1, 0},
        {0, 0, 1, 1, 1},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0}
    };

    int gap = largest_gap(matrix);

    std::cout << "Largest gap: " << gap << std::endl;

    return 0;
}
