#include <iostream>
#include <vector>
#include <string>
#include <fstream>

// useful for manipulation of strings
#include <sstream>

// to set precision when printing
#include <iomanip>

std::vector<double> line_to_vector(std::string s){

    std::stringstream ss;
    std::string tmp;
    std::vector<double> out;

    // we can use a stringstream as if it were a stream object 
    // such as std::cout or something of type
    // std::ifstream or std::ofstream

    ss << s;
    while(ss >> tmp){
        // std::stod converts from string to double
        out.push_back(std::stod(tmp));
    }
    return out;
}

std::vector<std::vector<double>> read_matrix_from_file(std::string input_file){

    std::ifstream infile;
    infile.open(input_file);
    if(!infile.is_open()){
        std::cout << "error opening file " << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string line;
    std::vector<std::vector<double>> out;

    // std::getline reads a whole line as a string
    // by default the separator is the newline
    // rather than any whitespace
    while(std::getline(infile, line)){
        out.push_back(line_to_vector(line));
    }

    return out;
}

// sum of two matrices
std::vector<std::vector<double>> 
matrix_sum
(
    const std::vector<std::vector<double>>& m1,
    const std::vector<std::vector<double>>& m2
)
{ 

    std::vector<std::vector<double>> out;

    for(int i = 0; i < m1.size(); i++){

        std::vector<double> row;
        for(int j = 0; j < m1[0].size(); j++){

            // bidimensional indexing
            row.push_back(m1[i][j] + m2[i][j]);
        }
        out.push_back(row);

    }

    return out;

}

double vector_dotp(const std::vector<double>& v1, const std::vector<double>& v2){

    double out;

    if(v1.size() != v2.size()){

        std::cout << "vector sizes are not equal";
    }

    for(int i = 0; i < v1.size(); i++){

        out = out + v1[i] * v2[i];

    }

    return out;

}

std::vector<double> ext_column(const std::vector<std::vector<double>>& m, int c){

    std::vector<double> out;

    for(int r = 0; r < m.size(); r++){

        out.push_back(m[r][c]);

    }

    return out;

}

std::vector<std::vector<double>> matrix_mult(const std::vector<std::vector<double>>& m1, const std::vector<std::vector<double>>& m2){

    std::vector<std::vector<double>> out;
    // rows in "out" = m1.size() = r
    // columns in "out" = m2[0].size() = c

    for(int r = 0; r < m1.size(); r++){

        std::vector<double> tmpv;

        for(int c = 0; c < m2[0].size(); c++){

            
            tmpv.push_back(vector_dotp(m1[r], ext_column(m2, c)));

        }

        out.push_back(tmpv);

    }

    return out;

}

std::string matrix_to_string(std::vector<std::vector<double>> m){

    std::stringstream out;
    // to set precision when printing
    out << std::fixed << std::setprecision(2);

    for(int i = 0; i < m.size(); i++){
        for(int j = 0; j < m[0].size(); j++){
            out << (m[i][j]) << "\t";
        }
        out << "\n";
    }

    // getting the std::string representation 
    // of this std::stringstream object
    return out.str();
}

int main(int argc, char* argv[]){

    if(argc != 3){
        std::cout << "two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
    std::vector<std::vector<double>> m2 = read_matrix_from_file(argv[2]);

    std::vector<std::vector<double>> m3 = matrix_sum(m1, m2);
    std::vector<std::vector<double>> m4 = matrix_mult(m1, m2);

    std::cout << matrix_to_string(m1) << std::endl;
    std::cout << "+" << std::endl << std::endl;
    std::cout << matrix_to_string(m2) << std::endl;
    std::cout << "=" << std::endl << std::endl;
    std::cout << matrix_to_string(m3) << std::endl;

    std::cout << matrix_to_string(m1) << std::endl;
    std::cout << "*" << std::endl << std::endl;
    std::cout << matrix_to_string(m2) << std::endl;
    std::cout << "=" << std::endl << std::endl;
    std::cout << matrix_to_string(m4) << std::endl;

}