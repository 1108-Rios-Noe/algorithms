#include <algorithm>
#include <fstream>
#include <iostream>
#include <ostream>

// added day 0 as value 0 and days 1-4 correspond to their index in arr
int repair[] = {0, 1000, 100, 1000, 1000};
int construction[] = {0, 500, 5000, 500, 100};

const int MAX_DAY = 4;
const std::string OUTFILE = "revenue_pc_out.txt";

// table to store the optimal values
int dp[MAX_DAY + 1];
// auxiliary table, store the choices made (0 = repair, 1 = construction, and 2 = none)
int choice[MAX_DAY + 1];

int optimalValue(int);

int main(){
    // Initialize dynamic programming array
    for(int i = 0; i <= MAX_DAY; i++){
        dp[i] = -99999; //-99999 represents its not computed yet (dummy value instead of making a bool arr)
    }
    
    std::cout << "Maximum revenue on day " << MAX_DAY << ": " << optimalValue(MAX_DAY) << std::endl;
    
    // File to write
    std::ofstream outFile(OUTFILE);
    if(!outFile.is_open()){
        std::cout << "Error opening output file: " << OUTFILE << std::endl;
        return 1;
    }
    
    outFile << "Day,Choice(0=repair, 1=construction, 2=none),Revenue" << std::endl;
    for(int i = 1; i <= MAX_DAY; i++){
        int revenue = (choice[i] == 0) ? repair[i] : choice[i] == 1 ? construction[i] : 0;
        outFile << i << "," << choice[i] << "," << revenue << std::endl;
    }
    
    outFile.close();
    std::cout << "Results saved to " << OUTFILE << std::endl;

    return 0;
}

int optimalValue(int day){
    // check if already computed (memoization) and return that val
    if(dp[day] != -99999){
        return dp[day];
    }
    
    // Base case for day 0
    if(day == 0){
        dp[0] = 0;
        return 0;
    }
    
    // Base case for day 1
    if(day == 1){
        dp[1] = std::max(repair[1], construction[1]);
        // choice[1] = (construction[1] > repair[1]) ? 1 : 0;
        if(construction[1] > repair[1]){
            choice[1] = 1;
            choice[0] = 2;
        }else {
            choice[1] = 0;
            choice[0] = 2;
        }
        return dp[1];
    }
    
    //max of repair or construction option
    int repairOption = optimalValue(day-1) + repair[day];
    int constructionOption = optimalValue(day-2) + construction[day];
    
    if(repairOption >= constructionOption){
        dp[day] = repairOption;
        choice[day] = 0; // repair
    } else {
        dp[day] = constructionOption;
        choice[day] = 1; // construction
        choice[day-1] = 2; // force pervious to be none
    }
    
    return dp[day];
}