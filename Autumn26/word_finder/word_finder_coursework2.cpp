#include <iostream>
#include <string>
#include <vector>

std::string get_row(int row_i, const std::vector<std::string>& grid){
    return grid[row_i];
}

std::string get_col(int col_i, const std::vector<std::string>& grid){
    std::string s_col{};
    for(std::size_t i{0}; i<grid.size(); i++){
        s_col.push_back(grid[i][col_i]);
    }
    return s_col;
}

int find_word(const std::string& haystack, const std::string& needle){
    int m{static_cast<int>(haystack.size())};
    int n{static_cast<int>(needle.size())};

    for(int L{0}; L+n <= m; L++){
        int R{L};
        int matching{0};
        while(R<m && haystack[R]==needle[matching]){
            if(matching+1 == n){
                return L;
            }
            R++;
            matching++;
        }
    }
    return -1;
}

// make the grid
std::vector<std::string> make_empty_grid(const std::vector<std::string>& grid){
    std::string tmp_string(grid[0].size(), '#');
    std::vector<std::string> tmp_grid(grid.size(), tmp_string);
    return tmp_grid;
}


//find the index of each word for each line row by row and replace in the grid
std::vector<std::string> row_complete_grid(std::vector<std::string> empty_grid,const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<bool>& found){
    
    for(int i{0}; i<static_cast<int>(empty_grid.size()); i++){
        for(std::size_t j{0}; j<words.size();j++){
            int word_index{find_word(get_row(i,grid),words[j])};
            if(word_index != -1){
                found[j]= true;
                for(std::size_t k{0};k<words[j].size(); k++){
                    empty_grid[i][word_index] = words[j][k];
                    word_index++;
                }
            }
        }
    }
    return empty_grid;
}

//then do each column, column by column, remebering to switch i and j
std::vector<std::string> column_and_row_complete_grid(std::vector<std::string> row_complete_grid, const std::vector<std::string>& grid, const std::vector<std::string>& words, std::vector<bool>& found){
    for(int i{0}; i<static_cast<int>(row_complete_grid[0].size()); i++){
        for(std::size_t j{0}; j<words.size();j++){
            int word_index{find_word(get_col(i,grid),words[j])};
            if(word_index != -1){
                found[j]=true;
                for(std::size_t k{0};k<words[j].size(); k++){
                    row_complete_grid[word_index][i] = words[j][k];
                    word_index++;
                }
            }
        }
    }
    return row_complete_grid;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found){
        std::vector<bool> found(words.size(), false);
        solution = column_and_row_complete_grid(row_complete_grid(make_empty_grid(grid), grid, words, found), grid, words, found);
        for(std::size_t i{0}; i<words.size(); i++){
            if(!found[i]){
                not_found.push_back(words[i]);
            }
        }
        
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}

