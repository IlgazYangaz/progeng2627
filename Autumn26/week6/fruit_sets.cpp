#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>

int search_vector(std::string s, const std::vector<std::string>& vin){

    int count = 0;

    for(int i = 0; i < vin.size(); i++){

        if(vin[i] == s){

            count++;

        }

    }

    return count;

}

void union_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){

    for(int i = 0; i < vin1.size(); i++){

        if(search_vector(vin1[i], vin2) > 0){

            vout.push_back(vin1[i]);

        }

    }

}

void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){

    for(int i = 0; i < vin1.size(); i++){

        vout.push_back(vin1[i]);

    }

    for(int i = 0; i < vin2.size(); i++){

        if(search_vector(vin2[i], vout) == 0){

            vout.push_back(vin2[i]);

        }

    }

}

int main(){

    std::string ifname1, ifname2;

    std::cout << "enter two text files to compare" << std::endl;
    std::cin >> ifname1 >> ifname2;

    std::vector<std::string> f1, f2, union_v, intersection_v; 
    std::ifstream inf1, inf2;
    std::ofstream union_f, intersection_f;

    inf1.open(ifname1);

    if(!inf1.is_open()){
        std::cout << "error opening first file";
        return EXIT_FAILURE;
    }

    std::string tmp;

    while(inf1 >> tmp){

        f1.push_back(tmp);

    }

    inf1.close();
    inf2.open(ifname2);

    if(!inf2.is_open()){
        std::cout << "error opening second file";
        return EXIT_FAILURE;
    }

    while(inf2 >> tmp){

        f2.push_back(tmp);

    }

    inf2.close();

    union_vector(f1, f2, union_v);
    intersection_vector(f1, f2, intersection_v);

    union_f.open("union.txt");

    for(int i = 0; i < union_v.size(); i++){

        union_f << union_v[i] << std::endl;

    }

    union_f.close();
    intersection_f.open("intersection.txt");

    for(int i = 0; i < intersection_v.size(); i++){

        intersection_f << intersection_v[i] << std::endl;

    }

}