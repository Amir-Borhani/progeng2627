#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

/* we are going to store our input as a vector of characters
 so an input like {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };
 will be stored as 
        x a p p l e g
        d z e a z k g
        z w a z z b x
        d x n q z o y
        q y u e y t p
        p y t h t y g 
*/

/* to store our vector we will use a 2 dimentional indexing
our matrix will be a vector of rows 
with rows each being a vector of char 
so the char at 2nd row and third coulumn will be represented by M[1][2]
*/


//this function transforms a string to a vector of chars
// its takes in input : 
//a string of characters representing our word
// for instance "apple"
// it returns :
//a vector of characters representing our word
//for instance {'a', 'p', 'p', 'l', 'e'}

std::vector<char> string_to_CharVector(std::string input){

    std::vector<char> output ;
    
    //traverses the string , adding chars to output one by one
    for ( int i = 0 ; i < input.size() ; i++){
        output.push_back(input[i]) ;
    }

    return output ;
}

// this function transforms stringvectors into a matrix of characters
// it takes as input :
// a vector of strings representing a character grid
/* for instance {"abc",
                 "def",
                 "ghi"}

*/
// it returns :
// a matrix of characters representing the same grid
/* for instance {{'a', 'b', 'c'},
                 {'d', 'e', 'f'},
                 {'g', 'h', 'i'}}

*/
std::vector<std::vector<char>> StringVector_to_matrix(std::vector<std::string> input){
    
    //initialize our matrix
    std::vector<std::vector<char>> output ;

    for ( int i = 0 ; i < input.size() ; i++){

        //transforms each string into a char vector and stores it
        output.push_back(string_to_CharVector(input[i])) ;

    }

    return output;

}

// this function transforms vectors of characters into strings
//the reverse of string_to_CharVector() function
std::string CharVector_to_string(std::vector<char> input){
    
    std::string output ;
    for (int i = 0 ; i < input.size() ; i++){
        output.push_back(input[i]);
    }

    return output;
}

// this function transforms matrix of characters into StringVectors
//basically the reverse of StringVector_to_matrix() function
std::vector<std::string> matrix_to_StringVector (std::vector<std::vector<char>> input){
    
    std::vector<std::string> output ;

    //for each row in our matrix
    for (int i = 0 ; i < input.size() ; i++){

        // we transform the row into a string
        // and add it to our output vector
        output.push_back(CharVector_to_string(input[i]));
    }

    return output ;
}

//this function returns a row (as copy) of matrix given its index (row_i)
std::vector<char> read_row(int row_i , std::vector<std::vector<char>> matrix){
    

    std::vector<char> rowVector ;

    //row lenght of our matrix is constant 
    // so we can just select the first row and get the size
    int rowlen = matrix[0].size() ;

    //elements in a matrix are in a row if they are of form M[row_i][j]
    //where j is between 0 and our matrix row lenght - 1
    for (int j = 0 ; j < rowlen ; j++){
        rowVector.push_back(matrix[row_i][j]) ;
    }

    return rowVector;
}

//this function returns a col of matrix given its index (col_i)
//similar to read_row()
std::vector<char> read_col(int col_i , std::vector<std::vector<char>> matrix){
    

    std::vector<char> colVector ;

    //col lenght is just the number of rows
    //our matrix stores each row as a vector
    //so the number of those vectors (matrix.size()) will be our number of rows 
    // and therefore our col lenght
    int collen = matrix.size() ;

    //elements in a matrix are in a col if they are of form M[j][col_i]
    //where j is between 0 and our matrix col lenght - 1
    for (int j = 0 ; j < collen ; j++){
        colVector.push_back(matrix[j][col_i]) ;
    }

    return colVector;
}

//this function initializes a matrix full of '#' in specified dimensions
//with rowlen and col_len being the lenght of rows and cols
std::vector<std::vector<char>> matrix_generator(int rowlen , int collen){
    

    std::vector<std::vector<char>> output ;
    std::vector<char> one_row ;

    //notice that the number of rows is collen
    //and number of col is rowlen

     // we generate a # vector with the lenght of the row
    for (int i = 0 ; i<rowlen ; i++){
        one_row.push_back('#') ;
    }

    // we multiply that one row we generated 
    //by the number of rows that we need
    for (int j = 0 ; j<collen ; j++){
        output.push_back(one_row) ;
    }

    return output;

}

//this function finds a word (in form of a string) in a given vector of characters
int find_word( std::string word , std::vector<char> vector){
    
    //converts word into its individual characters for comparison purposes
    std::vector<char> word_vector = string_to_CharVector(word) ;
    
    int word_len = word_vector.size() ;
    int vector_len = vector.size() ;


    // we will implement a sliding window algorithm
    
    // we want a comparison window
    //of the same lenght as our word 
    //and we slide our window by shifting its start and end position
    //the first position is 0
    //the last position is (vector lenght - word lenght) and it is inclusive
    for (int comparison_position = 0 ; comparison_position <= (vector_len - word_len) ; comparison_position++ ){

        // we define a window the size of our word
        std::vector<char> window ;

        // and we fill it, char by char, with the content of our desired section of our vector
        for (int i = 0 ; i < word_len ; i++){
            window.push_back(vector[i+comparison_position]) ;

        }

        // we classify the word as found if every character of our word
        //matches every character of our specified slice

        bool word_found = true ;

        // we iterate through the window and our word
        for (int i = 0 ; i < word_len ; i++ ){

            //if any character mismatches
            //this flag becomes flase and stays that way until the end of comparison
            if (window[i] != word[i]){
                word_found = false ;
            }
        }

        //checks after comparison if we found the word
        //returns the starting position if we found the word and ends the function
        //does nothing and progresses to the next window if not found
        if (word_found){
            return comparison_position ;
        }

    }

    //if we reach here it means we went through every possible substring and still didnt find the word
    //so we return -1 
    //indicating that we didnt find the word
    return -1 ;

}

//this function replaces a word in the output matrix
// at a given row (by index row_i)
// at a specified starting position in that row
void replace_row(
    std::string word ,
    int word_start_index ,
    int row_i ,
    std::vector<std::vector<char>>& output_matrix
    ) 
{

    std::vector<char> wordVector = string_to_CharVector(word);
    int word_len = wordVector.size() ;

    //replaces every element of the row at the specified slice
    //an elemt of a row has for M[row_i][j]
    for (int j = 0 ; j < word_len ; j++){
        output_matrix[row_i][j+word_start_index] = wordVector[j] ;
    }

    return ;

}

//this function replaces a word in the output matrix
// at a given col (by index col_i)
// at a specified starting position in that col
//similar to replace_row()
void replace_col(
    std::string word ,
    int word_start_index ,
    int col_i ,
    std::vector<std::vector<char>>& output_matrix
    ) 
{

    std::vector<char> wordVector = string_to_CharVector(word);
    int word_len = wordVector.size() ;

    //replaces every element of the col at the specified slice
    //an elemt of a col has for M[j][col_i]
    for (int j = 0 ; j < word_len ; j++){
        output_matrix[j + word_start_index][col_i] = wordVector[j] ;
    }

    return ;

}




void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{

    //convert format
    std::vector<std::vector<char>> char_matrix = StringVector_to_matrix(grid) ;
    
    //initialize the output
    std::vector<std::vector<char>> output_matrix ; 

    //getting matrix dimensions

    //the matrix stores each row as a vector
    //so the number of vectors is the number of rows
    int num_rows = char_matrix.size() ;

    // as matrix has a constant lenght
    // we can just check the lenght of the first row :
    int row_len = char_matrix[0].size() ;
    
    //without the need for further calculation
    int num_cols = row_len ;
    int col_len = num_rows ;


    //initialize outputs
    not_found.clear() ;
    output_matrix = matrix_generator(row_len , col_len);


    //for each word assign a flag that turns true if the word is found
    // the flag and word should have corresponding index
    //initiate them all to be flase
    std::vector<bool> word_found_flag ;
    for ( int i = 0 ; i<words.size() ; i++){
        word_found_flag.push_back(false) ;
    }

    //itterate for each word in wordlist
    for( int word_i = 0 ; word_i <words.size() ; word_i++ ){

        //get the word we are looking for
        std::string word = words[word_i] ;

        //the following bit of code checks every row and writes it to output if it found the word
        //each each row for our matrix
        for (int row_i = 0 ; row_i < num_rows ; row_i ++ ){

            //getting a row
            std::vector<char> row_vector = read_row(row_i , char_matrix) ;

            //finding word in our row
            int word_start_index = find_word(word , row_vector) ;


            // if found the word
            if (word_start_index != -1)
            {
                //indicate that we found the word
                word_found_flag[word_i] = true ;

                replace_row(word , word_start_index , row_i , output_matrix) ;

            }

            //otherwise nothing

            }

        //the following bit of code checks every col and writes it to output if it found the word


        //each each col for our matrix
        for (int col_i = 0 ; col_i < num_cols ; col_i ++ ){

            //getting a col
            std::vector<char> col_vector = read_col(col_i , char_matrix) ;

            //finding word in our row
            int word_start_index = find_word(word , col_vector) ;


            // if found the word
            if (word_start_index != -1)
            {
                //indicate that we found the word
                word_found_flag[word_i] = true ;
                replace_col(word , word_start_index , col_i , output_matrix) ;

            }

            //otherwise nothing

        }

        // if after checking every row and col the word is still not found
        // we output it as not found
        if (!word_found_flag[word_i]) {
            not_found.push_back(word);
        }

        

    }

    solution = matrix_to_StringVector(output_matrix) ;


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