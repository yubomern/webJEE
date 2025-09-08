#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <cstdlib>
#include <cctype>
#include <stdio.h>
#include <vector>

using namespace std;




class Exposant {


public:
    double value;
    Exposant(double v) : value(v) {}

    friend double  operator^ (const double& base, const Exposant& ex) {
        return  pow(base, ex.value);
    }
};




//int findPattern(const char s[], int si, size_t n, const char* pattern, int case_sens, int start_from_right);

//int caseInsensitiveCompare(int case_sens, const char a, const  char b);



int findPattern(const char s[], int si, size_t n, const char* pattern, int case_sens, int start_from_right)
{


    size_t len_s = strlen(s);
    size_t len_pattern = strlen(pattern);
    size_t  i = si , j = 0;

    if (s == NULL || pattern == NULL || len_s == 0 || len_pattern == 0) return -1;

    if (si < 0 || si >= len_s)return -1;

    if (start_from_right) {


    }

    return 1;
}
// Function to count words
int countWord(string& str) {
    // Remove leading spaces
    str.erase(str.begin(), find_if(str.begin(), str.end(), [](unsigned char c) { return !isspace(c); }));

    // Remove trailing spaces
    str.erase(find_if(str.rbegin(), str.rend(), [](unsigned char c) { return !isspace(c); }).base(), str.end());

    istringstream is(str);
    string token;
    int count = 0;

    // Split the string into words and count
    while (getline(is, token, ' ')) {
        if (!token.empty()) {  // Avoid empty tokens
            cout << token << endl;  // Print each word
            count++;
        }
    }

    return count;
}

int main() {

    std::vector<int> numbers = { 1, 2, 3, 4, 5 };

    // Lambda that squares each number
    std::for_each(numbers.begin(), numbers.end(), [](int& num) { num = num * num; });

    // Print the squared numbers
    for (int num : numbers) {
        std::cout << num << " ";
    }


    cout << "Hello World!\n";
    string m = string("  hello  there  ");
    int p = countWord(m);
    cout << "Number of words: " << p << endl;  // Output the number of words
}
