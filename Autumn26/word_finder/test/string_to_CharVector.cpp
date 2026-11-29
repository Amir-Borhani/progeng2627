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

int main(){
    auto word = string_to_CharVector("abcdefgh");
    for ( int i = 0 ; i<word.size() ; i++ ){
        std::cout<<word[i]<<" ";
    }
}