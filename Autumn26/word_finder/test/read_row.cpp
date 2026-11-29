#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>


// returns a specified row of a matrix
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

int main() {
    std::vector<std::vector<char>> v1 {
        {'x', 'a', 'p', 'p', 'l', 'e', 'g'},
        {'d', 'z', 'e', 'a', 'z', 'k', 'g'},
        {'z', 'w', 'a', 'z', 'z', 'b', 'x'},
        {'d', 'x', 'n', 'q', 'z', 'o', 'y'},
        {'q', 'y', 'u', 'e', 'y', 't', 'p'},
        {'p', 'y', 't', 'h', 't', 'y', 'g'},
    } ;

    std::vector<char> row_2 = read_row(1,v1);
    for (int i = 0 ; i<row_2.size() ; i++){
        std::cout<<row_2[i] ;
    }
}