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

// this function transforms strings into vectors of characters
std::vector<std::vector<char>> grid_to_matrix(std::vector<std::string> input){
    
    //initialize our matrix
    std::vector<std::vector<char>> output ;

    for ( int i = 0 ; i < input.size() ; i++){

        //transforms each string into a char vector and stores it
        output.push_back(string_to_CharVector(input[i])) ;

    }

    return output;

}

int main() {

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    auto matrix= grid_to_matrix(grid);
    for (int i = 0 ; i<matrix.size() ; i++){
        for (int j = 0 ; j < matrix[0].size() ; j++){
            std::cout<<matrix[i][j]<<" ";
        }
        std::cout<<std::endl;
    }
}