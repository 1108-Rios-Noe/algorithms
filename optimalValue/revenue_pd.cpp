#include <cstddef>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#define MAX_DAY 4

const std::string OUTFILE = "revenue_pd_out.txt";
const std::string INFILE = "revenue_pc_out.txt";

void readData();

int main(){
    
    readData();

    return 0;
}

void readData(){
    std::vector<int> choices;
    std::vector<int> revenue;

    // File to read from
    std::ifstream inFile(INFILE);
    if(!inFile.is_open()){
        std::cout << "Error opening input file: " << INFILE << std::endl;
        return;
    }

    while(inFile.good()){
        //valid line format is int,int,int
        //day, choice, revenue
        std::string line;
        std::getline(inFile, line);
        if(line.empty()) continue;
        std::istringstream ss(line);
        std::string item;
        std::vector<std::string> items;
        while(std::getline(ss, item, ',')){
            items.push_back(item);
        }
        if(items.size() != 3) continue; //skip invalid lines
        choices.push_back(std::stoi(items[1]));
        revenue.push_back(std::stoi(items[2]));
        
    }

    inFile.close();
    
    // File to write
    std::ofstream outFile(OUTFILE);
    if(!outFile.is_open()){
        std::cout << "Error opening output file: " << OUTFILE << std::endl;
        return;
    }

    for(size_t i = 0; i < choices.size(); i++){
        outFile << "Day " << i+1 << ": Choice: " << (choices[i] == 0 ? "Repair" : choices[i] == 1 ? "Construction" : "None") << ", Revenue: " << revenue[i] << std::endl;
    }

    int test = 100;

    outFile << std::endl << "Maximum revenue on day " << MAX_DAY << ": " << ([&revenue](){int total = 0; for(size_t i = 0; i < revenue.size(); i++){total += revenue[i];} return total;})() << std::endl;
    
    outFile.close();
    std::cout << "Results saved to " << OUTFILE << std::endl;
}