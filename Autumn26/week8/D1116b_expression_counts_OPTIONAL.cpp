/*
 * 16th November drop-in additional tasks — Extension: Counting Ways to
 * Evaluate Expressions (progeng/16_nov)
 *
 * An arithmetic expression containing several numbers and operators can be
 * evaluated in different orders by placing brackets around its parts.
 * For example, consider the expression:
 *     2 + 3 * 4 - 5
 * There are five different ways to fully parenthesise this expression:
 *     ((2 + 3) * 4) - 5
 *     (2 + (3 * 4)) - 5
 *     (2 + 3) * (4 - 5)
 *     2 + ((3 * 4) - 5)
 *     2 + (3 * (4 - 5))
 * These arrangements preserve the original order of the numbers and
 * operators, but may produce different results.
 *
 * For an expression containing n binary operators, the number of possible
 * ways to fully parenthesise it is the Catalan number Cn.
 *
 * Write a C++ program that reads arithmetic expressions from a text file
 * named expressions.txt, with one expression per line and no spaces within an
 * expression. For example, the file might contain (already in this folder):
 *     12+3*24-5
 *     1+20*3-4+15
 *     2+30
 *     12+3*4
 *
 * For each expression, your program should:
 *   - Count the number of operators in the expression.
 *   - Use your catalan_numbers() function to determine the number of possible
 *     ways to fully parenthesise it.
 *   - Write the expression and the corresponding number of ways to a new text
 *     file named expression_counts.txt.
 * For the example above, the output file should contain:
 *     12+3*24-5       5
 *     1+20*3-4+15    14
 *     2+30            1
 *     12+3*4          2
 *
 * You can assume that expressions contain only positive integers and the
 * binary operators +, -, *, and /, with no spaces within an expression.
 * Your program does not need to evaluate the expressions or generate the
 * different ways of placing brackets.
 *
 * (Copy catalan_numbers() from D1116a_catalan_numbers_OPTIONAL.cpp.)
 */

#include <iostream>
#include <vector>
#include <fstream>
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

std::vector<std::string> read_file(std::string text){
    std::ifstream infile{};
    infile.open(text);

    if(!infile.is_open()){
        std::cout<<"error opening!" << '\n';
        return {};
    }
    
    std::vector<std::string> vout;
    std::string tmp{};
    while(infile>>tmp){
        vout.push_back(tmp);
    }
    return vout;
}

int count_op(std::string line){
    int count{0};
    for(size_t i{0};i<line.size(); i++){
        if(line[i]=='+' || line[i]=='*' || line[i]=='-' || line[i]=='/'){
            count++;
        }
    }
    return count;
}

std::vector<unsigned long> v_no_brackets(std::string text){
    std::vector<std::string> input{read_file(text)};
    std::vector<unsigned long> output{};
    for(std::size_t i{0};i<input.size(); i++){
        output.push_back(catalan_numbers(count_op(input[i])).back());
    }
    return output;
}

void out(std::vector<std::string> input, std::vector<unsigned long> v_no_brackets, std::string text){
    std::ofstream outfile{};
    outfile.open(text);
    if(!outfile.is_open()){
        std::cout<<"Error opening file"<<'\n';
    }
    for(std::size_t i{0}; i<input.size(); i++){
        outfile<<input[i]<<'\t'<<v_no_brackets[i]<<'\n';
    }
}


int main() {
    // TODO
    out(read_file("expressions.txt"), v_no_brackets("expressions.txt"), "expression_count.txt");
}
