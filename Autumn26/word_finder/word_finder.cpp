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
std::vector<char> string_to_CharVector(std::string input){

    std::vector<char> output ;
    
    //traverses the string , adding chars to output one by one
    for ( int i = 0 ; i < input.size() ; i++){
        output.push_back(input[i]) ;
    }

    return output ;
}

// this function transforms stringvectors into a matrix of characters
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
std::string CharVector_to_string(std::vector<char> input){
    
    std::string output ;
    for (int i = 0 ; i < input.size() ; i++){
        output.push_back(input[i]);
    }

    return output;
}

// this function transforms matrix of characters into StringVectors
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


//this function returns a row of matrix given its index as read only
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

//this function returns a col of matrix given its index as read only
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


//this function returns a row to write in it given its index 
//TBD

//this function returns a col to write in it given its index 
//TBD

//this function initializes a matrix full of '#' in specified dimensions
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

//this function finds a sequence (in form of a vector) in a given vector
//TBD

//this function replaces a sequence (in form of a vector) in a given vector given the sequence starting position
//TBD


void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{

    //convert format
    std::vector<std::vector<char>> char_matrix = StringVector_to_matrix(grid) ;
    std::vector<std::vector<char>> output_matrix ;

    //getting matrix dimensions
    int num_rows = get_num_rows(char_matrix) ;
    int num_cols = get_num_cols(char_matrix) ;
    int row_len = num_cols ;
    int col_len = num_rows ;

    //initialize outputs
    not_found.clear() ;
    output_matrix = matrix_generator(row_len , col_len);


    //for each word assign a flag that turns true if the word is found
    // the flag and word should have corresponding index
    std::vector<bool> word_found_flag ;


    //itterate for each word in wordlist
    for( int word_i = 0 ; word_i <words.size() ; word_i++ ){

        //get the word we are looking for
        std::string word = words[word_i] ;

        //only look for the word if its not already found
        //otherwise it will just skip through the loop
        if (!word_found_flag[word_i]) {

            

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

                    int output_row = get_row_to_write(Row_i , output_matrix)
                    Replace(word , start_position , output_row) ;

                }

                //otherwise nothing

             }

            //the following bit of code checks every col and writes it to output if it found the word


            //each each col for our matrix
            for (int Row_i = 0 ; Row_i < num_rows ; Row_i ++ ){

                //getting a col
                std::vector<char> col_vector = read_col(Row_i , char_matrix) ;

                //finding word in our row
                int word_start_index = find_word(word , col_vector) ;


                // if found the word
                if (word_start_index != -1)
                {
                    //indicate that we found the word
                    word_found_flag[word_i] = true ;

                    int output_col = get_col_to_write(Row_i , output_matrix)
                    Replace(word , start_position , output_col) ;

                }

                //otherwise nothing

                }

            // if after checking every row and col the word is still not found
            // we output it as not found
            not_found.push_back(word);
        }

        

    }

    solution = matrix_to_StringVector(output_matrix)


}