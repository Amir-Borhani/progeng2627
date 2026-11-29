#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

std::string CharVector_to_string(std::vector<char> input){
    
    std::string output ;
    for (int i = 0 ; i < input.size() ; i++){
        output.push_back(input[i]);
    }

    return output;
}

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

int main() {
    std::vector<std::vector<char>> v1 {
        {'x', 'a', 'p', 'p', 'l', 'e', 'g'},
        {'d', 'z', 'e', 'a', 'z', 'k', 'g'},
        {'z', 'w', 'a', 'z', 'z', 'b', 'x'},
        {'d', 'x', 'n', 'q', 'z', 'o', 'y'},
        {'q', 'y', 'u', 'e', 'y', 't', 'p'},
        {'p', 'y', 't', 'h', 't', 'y', 'g'},
    } ;

    std::vector<std::string> out = matrix_to_StringVector(v1);
    for (int i = 0 ; i < out.size() ; i++){
        std::cout<<out[i]<<std::endl;
    }
}