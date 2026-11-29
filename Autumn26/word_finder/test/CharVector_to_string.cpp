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

int main(){
    std::vector<char> v1 {'a' , 'b' , 'c'};
    std::cout << CharVector_to_string(v1);
}