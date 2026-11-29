#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

std::vector<char> string_to_CharVector(std::string input){

    std::vector<char> output ;
    
    //traverses the string , adding chars to output one by one
    for ( int i = 0 ; i < input.size() ; i++){
        output.push_back(input[i]) ;
    }

    return output ;
}

std::string CharVector_to_string(std::vector<char> input){
    
    std::string output ;
    for (int i = 0 ; i < input.size() ; i++){
        output.push_back(input[i]);
    }

    return output;
}

//finds a sequence of characters in a char vector
int find_word( std::string word , std::vector<char> vector){
    
    //converts word into its individual characters 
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

int main() {
    std::string word1 = "apple" ; 
    std::string word2 = "bot" ; 
    std::vector<char> v1{'x','a','p','p','l','e','x','y','z','w','b','o','t'};

    std::cout<<find_word(word1 , v1)<<std::endl;
    std::cout<<find_word(word2,v1)<<std::endl;

}