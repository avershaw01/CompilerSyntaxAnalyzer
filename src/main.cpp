#include <iostream>
#include <fstream>
#include <vector>
#include <map>
using namespace std;

#include "SyntaxAnalyzer.cpp"

int main() {
    ifstream lexemes("../lexemes.txt");

    ofstream output("../output.txt");

    SyntaxAnalyzer syntaxAnalyzer(lexemes);
    // syntaxAnalyzer.parse();

    // DEBUG section
    syntaxAnalyzer. debugTest();

    return 0;
}