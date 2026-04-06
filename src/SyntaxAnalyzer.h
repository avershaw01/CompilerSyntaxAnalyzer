// #ifndef COMPILERSYNTAXANALYZER_SYNTAXANALYZER_H
// #define COMPILERSYNTAXANALYZER_SYNTAXANALYZER_H
// #include <iostream>
// #include <fstream>
// #include <map>
// #include <vector>
// using namespace std;
//
// class SyntaxAnalyzer {
// private:
//     vector<string> lexemes;
//     vector<string> tokens;
//     vector<string>::iterator lexitr;
//     vector<string>::iterator tokitr;
//     // map of variables and their datatype
//     // i.e. sum t_integer
//     map<string, string> symboltable;
//
//     // true, false, not -> removed
//     // var -> added
//     bool vdec();
//     bool vars();
//     bool stmtlist();
//     bool stmt();
//     bool ifstmt();
//     bool elsepart();
//     bool whilestmt();
//     bool assignstmt();
//     bool inputstmt();
//     bool outputstmt();
//
//     bool expr();
//     bool simpleexpr();
//
//     bool term();
//
//     bool logicop();
//     bool arithop();
//     bool relop();
//
// public:
//
//     SyntaxAnalyzer(istream &infile);
//
//     bool parse();
// };
//
//
// #endif //COMPILERSYNTAXANALYZER_SYNTAXANALYZER_H