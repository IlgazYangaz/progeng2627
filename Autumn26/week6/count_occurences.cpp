#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>

void count_occurences(const std::vector<std::string>& txt, const std::vector<std::string>& words, std::vector<int>& count){

    int wordcount = 0;

    for(int a = 0; a < words.size(); a++){

        for(int b = 0; b < txt.size(); b++){

            if(words[a] == txt[b]){

                wordcount++;

            }
        }

        count.push_back(wordcount);
        wordcount = 0;

    }
}

int main(){

    std::string txtfname, wfname, ofname;
    std::cout << "enter the name of the text and word files" << std::endl;
    std::cin >> txtfname >> wfname;

    std::vector<std::string> txt, words;
    std::vector<int> count;
    std::string tmp;
    std::ifstream txtfile, wordsfile;
    std::ofstream outfile;

    txtfile.open(txtfname);

    if(!txtfile.is_open()){
        std::cout << "error opening text file";
        return EXIT_FAILURE;
    }

    while(txtfile >> tmp){

        txt.push_back(tmp);

    }

    txtfile.close();
    wordsfile.open(wfname);

    while(wordsfile >> tmp){

        words.push_back(tmp);

    }

    wordsfile.close();

    count_occurences(txt, words, count);

    std::cout << "enter the name of the output file" << std::endl;
    std::cin >> ofname;

    outfile.open(ofname);

    for(int i = 0; i < count.size(); i++){

        outfile << words[i] << ": " << count[i] << std::endl;

    }

    outfile.close();
    
}