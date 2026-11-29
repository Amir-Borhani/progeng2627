#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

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


void replace_row(
    std::vector<char> wordVector ,
    int word_start_index ,
    int row_i ,
    std::vector<std::vector<char>>& output_matrix
    ) 
{

    int word_len = wordVector.size() ;

    //replaces every element of the row at the specified slice
    //an elemt of a row has for M[row_i][j]
    for (int j = 0 ; j < word_len ; j++){
        output_matrix[row_i][j+word_start_index] = wordVector[j] ;
    }

    return ;

}

int main(){
    auto m1 = matrix_generator(6,8);
    std::vector<char> word{'a','p','p','l','e'} ;
    replace_row(word, 1, 1,m1) ;

    for ( int i = 0 ; i < m1.size() ; i++){
        for ( int j = 0 ; j<m1[0].size() ; j++){
            std::cout<<m1[i][j]<<" ";
        }
        std::cout<<std::endl;
    }
}