#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <string> 

int main(){

    std::string inputfilename;
    // as usual not a special name
    std::cout << "enter name of input file" << std::endl;

    std::cin >> inputfilename;

    std::ifstream infile; 
    infile.open(inputfilename);

    if(!infile.is_open()){
        std::cout << "error opening file" << std::endl;
        return EXIT_FAILURE;
    }

    std::string tmp;
    std::vector<std::string> v;

    while(infile >> tmp){

        v.push_back(tmp);

    }

    infile.close();

    std::string outputfilename;
    std::cout << "enter name of the output file" << std::endl;
    std::cin >> outputfilename;

    std::ofstream outfile;
    outfile.open(outputfilename);

    for(int i = 1; i <= v.size(); i++){

        outfile << v[v.size() - i] << std::endl;

    }

    outfile.close();

}