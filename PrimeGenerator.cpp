#include <iostream>
#include <fstream>
#include <string>
#include <chrono>

bool isPrime(int num){
    if(num <= 3) return num > 1;
    if(num % 2 == 0 || num % 3 == 0) return false;
    for(int i = 5; i * i <= num; i += 6){
        if(num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

int getLastPrime(const std::string& filename){
    std::ifstream infile(filename);
    int last = 1, temp;
    while(infile >> temp) last = temp;
    return last;
}


int main() {
    const std::string filename = "primes.txt";
    int start = 2;

    std::ifstream infile(filename);
    if(infile.good()){
        //File exists, get last prime
        start = getLastPrime(filename) + 1;
        std::cout << "Found " << filename << ". Continuing from " << start << ".\n";
    }else{
        //File does not exist
        char choice;
        std::cout << filename << " not found. Create new file? (y/n): ";
        std::cin >> choice;
        if(choice != 'y' && choice != 'Y'){
            std::cout << "Exiting.\n";
            return 0;
        }
    }

    int number;
    std::cout << "How many primes to generate: ";
    std::cin >> number;
    std::cout << "Generating... may take some time";

    std::ofstream outfile(filename, std::ios::app);

    auto start_time = std::chrono::high_resolution_clock::now(); //Start timer

    int found = 0, candidate = start;
    while(found < number){
        if(isPrime(candidate)){
            outfile << candidate << std::endl;
            found++;
        }
        candidate++;
    }

    auto end_time = std::chrono::high_resolution_clock::now(); //End timer
    std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << "\nDone. Primes appended to " << filename << ".\n";
    std::cout << "Generated " << found << " primes in " << elapsed.count() << " seconds.\n";
    return 0;
}
