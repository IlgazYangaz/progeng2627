#include <iostream>
#include <fstream>

int main(int argc, char* argv[]){

    std::ifstream text;

    text.open(argv[0]);

    if(!text.is_open()){
        std::cout << "error opening file";
        return EXIT_FAILURE;
    }

    std::string tmp;

    while(text >> tmp){

        std::cout << tmp;

    }
}