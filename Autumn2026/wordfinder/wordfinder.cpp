#include <iostream>
#include <string>
#include <fstream>
#include <vector>


bool matches_row(const std::vector<std::string>& grid, const std::string& word, std::size_t row, std::size_t column) {   
    if (word.size() > grid[row].size()-column){
        return false;
    }

    for (int i = 0; i < word.size(); i++){
        char letter = grid[row][column + i];
        if (letter != word[i]){
            return false;
        }
    }

    return true;
}


bool matches_column(const std::vector<std::string>& grid, const std::string& word, std::size_t row, std::size_t column) {  
    if (word.size() > grid.size()-row){
        return false;
    }

    for (int i = 0; i < word.size(); i++){
        char letter = grid[row+i][column];
        if (letter != word[i]){
            return false;
        }
    } 

    return true;
}


void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    solution.clear();
    not_found.clear();

    for (int row = 0; row < grid.size(); row++) {
        solution.push_back(std::string(grid[row].size(), '#'));
    }

    for (int i = 0; i < words.size(); i++) {
        bool found = false;

        for (int row = 0; row < grid.size(); row++) {
            for (int column = 0; column < grid[row].size(); column++) {
                if (matches_row(grid, words[i], row, column) == false) {
                    if (matches_column(grid, words[i], row, column) == true) {
                        for (int j = 0; j < words[i].size(); j++) {
                            solution[row + j][column] = words[i][j];
                        }
                        found = true;
                    }
                } else {
                    for (int j = 0; j < words[i].size(); j++) {
                        solution[row][column + j] = words[i][j];
                    }
                    found = true;
                }
            }
        }

        if (found == false) {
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