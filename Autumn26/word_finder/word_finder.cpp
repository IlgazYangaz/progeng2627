#include <iostream>
#include <vector>
#include <fstream>
#include <string>

// returns a row of a grid
std::string get_row(int r, std::vector<std::string> grid){
    return grid[r];
}

// returns a column of a grid
std::string get_col(int c, std::vector<std::string> grid){
    std::string out;

    for(int i = 0; i < grid.size(); i++){
        out.push_back(grid[i][c]);
    }

    return out;
}

// returns a specific part of a line
std::string part_of_string(int start, int end, std::string line){
    std::string out;

    if(end >= line.size()){
        std::cout << "line too small" << std::endl;
        return out;
    }

    for(int i = start; i <= end; i++){
        out.push_back(line[i]);
    }

    return out;
}

// checks is a word is in a line, also uses start and end to return the first and last index of the word in the line
bool check_occurence_pos(std::string word, std::string line, int& start, int& end){

    if(word.size() > line.size()){
        return false;
    }

    for(int i = 0; i < line.size() - word.size() + 1; i++){
        start = i;
        end = i + word.size() - 1;
        std::string temp = part_of_string(start, end, line);

        if(temp == word){
            return true;
        }
    }

    return false;
}

std::string char_to_string(char c){

    std::string out;
    out.push_back(c);
    
    return out;
}

// creates a row, only with words in rows, is_word denotes whether the row has a word in it
std::string create_row(
    int colnum, std::string word, int word_start, int word_end, bool is_word
)
{    
    std::string out;

    if(!is_word){
       for(int c = 0; c < colnum; c++){
            out.push_back('#');
        }

        return out;
    }

    for(int c = 0; c < word_start; c++){
        out.push_back('#');
    }
    for(int c = word_start; c <= word_end; c++){
        out.push_back(word[c - word_start]);
    }
    for(int c = word_end + 1; c < colnum; c++){
        out.push_back('#');
    }

    return out;
}

// replaces each # with a letter of a word in a given column
void add_word_col(
    int c, 
    std::vector<std::string>& solution,
    std::string word,
    int word_start,
    int word_end
)
{
    for(int r = word_start; r <= word_end; r++){
        solution[r][c] = word[r - word_start];
    }
}

// creates a grid with words in rows first, then replaces leftover #'s with words in columns
void create_solution_grid(
    int rownum,
    int colnum, 
    std::vector<std::string>& solution,
    const std::vector<std::vector<int>>& word_row,
    const std::vector<std::vector<int>>& word_col,
    const std::vector<std::string>& words
)
{
    int word_row_count = 0;
    int word_col_count = 0;
    // because words in word_row and word_col are ordered by index in "words", these keep track of how many of the words have been placed into the solution grid

    for(int r = 0; r < rownum; r++){
        
        if(word_row.size() == 0){
            solution.push_back(create_row(colnum, " ", 0, 0, false));
        }
        else{
            bool is_word = word_row[word_row_count][1] == r;

            solution.push_back(create_row(colnum, words[word_row[word_row_count][0]], word_row[word_row_count][2], word_row[word_row_count][3], is_word));  
        
            if(is_word){
            word_row_count++;

                if(word_row_count >= word_row.size()){
                    word_row_count = 0;
                    // sets this number to zero to not enter a number into word_row outside of its range,
                    // while staying in the loop to create the remaining empty rows
                    // this will not falsely add a word to the solution grid because r will have exceeded word[0][1] by this point and wont be equal to it again
                }
            }
        }
    }

    for(int c = 0; c < colnum && word_col.size() != 0; c++){
        //does not run if word_col is empty
        if(word_col[word_col_count][1] == c){
            add_word_col(c, solution, words[word_col[word_col_count][0]], word_col[word_col_count][2], word_col[word_col_count][3]);
            word_col_count++;

            if(word_col_count >= word_col.size()){
                word_col_count = 0;
                // same reasoning as word_row_count = 0
            }
        }
    }
}


void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{
    int rownum = grid.size(), colnum = grid[0].size();

    for(int i = 0; i < words.size(); i++){
    // adds every word to "not_found", the words that are found in the grid are later removed
        not_found.push_back(words[i]);
    }

    std::vector<std::vector<int>> word_row, word_col;
    //matrices containing vector, each vector denotes the index of a word in "words", row/column, first index in row/column and last index respectively
    int erased_words = 0;
    // number of words erased from "not_found" to avoid erasing the wrong words below

    for(int w = 0; w < words.size(); w++){
        // finds each word in the grid and stores information about them in matrices
    
        for(int r = 0; r < rownum; r++){
        // checks for words in a row and creates a matrix containing a vector for each word: wordtmp = {w (index in "words"), row, start, end}
        // w is always in increasing order
            int start = 0, end = 0;

            if(check_occurence_pos(words[w], grid[r], start, end)){
                not_found.erase(not_found.begin() + w - erased_words);
                erased_words++;

                std::vector<int> wordtmp = {w, r, start, end};
                word_row.push_back(wordtmp);
            }
            
        }

        

        for(int c = 0; c < colnum; c++){
        //checks for words in collumns and creates matrix similar to word_row, wordtmp = {index in "words", col, start, end}
            std::string col;
            int start, end;
            
            if(check_occurence_pos(words[w], get_col(c, grid), start, end)){
                not_found.erase(not_found.begin() + w - erased_words);
                erased_words++;

                std::vector<int> wordtmp = {w, c, start, end};
                word_col.push_back(wordtmp);
            }
        }        
    }

    create_solution_grid(rownum, colnum, solution, word_row, word_col, words);
}


//NOTES: "end" in most commands for strings might be one off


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