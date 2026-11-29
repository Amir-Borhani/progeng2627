#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>


// returns a specified col of a matrix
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

int main() {
    std::vector<std::vector<char>> v1 {
        {'x', 'a', 'p', 'p', 'l', 'e', 'g'},
        {'d', 'z', 'e', 'a', 'z', 'k', 'g'},
        {'z', 'w', 'a', 'z', 'z', 'b', 'x'},
        {'d', 'x', 'n', 'q', 'z', 'o', 'y'},
        {'q', 'y', 'u', 'e', 'y', 't', 'p'},
        {'p', 'y', 't', 'h', 't', 'y', 'g'},
    } ;

    std::vector<char> col_2 = read_col(1,v1);
    for (int i = 0 ; i<col_2.size() ; i++){
        std::cout<<col_2[i]<<std::endl ;
    }
}