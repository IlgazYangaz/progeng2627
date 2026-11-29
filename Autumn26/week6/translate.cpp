#include <iostream>
#include <fstream>
#include <vector>
#include <string>

void translate(const std::vector<std::string>& vAd, const std::vector<std::string>& vMeaning, std::vector<std::string>& vTran){

    int a = 0;

    for(int i = 0; i < vAd.size(); i++){

        if(a < vMeaning.size() && vAd[i] == vMeaning[a]){

            vTran.push_back(vMeaning[a + 1]);
            a = a + 2;

        }
        else{

            vTran.push_back(vAd[i]);
            
        }
    }
}

int main(){

    std::string adfname, meaningfname, tfname;
    std::vector<std::string> vAd, vMeaning, vTran;
    
    std::ifstream advert, meaning;
    std::ofstream translation;

    std::cout << "enter the name of the advert and then the words meanings file" << std::endl;
    std::cin >> adfname >> meaningfname;

    advert.open(adfname);

    if(!advert.is_open()){
        std::cout << "error opening advert file";
        return EXIT_FAILURE;
    }

    std::string tmp;

    while(advert >> tmp){

        vAd.push_back(tmp);

    }

    advert.close();
    meaning.open(meaningfname);

    if(!meaning.is_open()){
        std::cout << "error opening advert file";
        return EXIT_FAILURE;
    }

    while(meaning >> tmp){

        vMeaning.push_back(tmp);

    }

    meaning.close();

    translate(vAd, vMeaning, vTran);

    std::cout << "entre the name of the output file" << std::endl;
    std::cin >> tfname;

    translation.open(tfname);

    for(int i = 0; i < vTran.size(); i++){

        translation << vTran[i] << " ";

    }

}