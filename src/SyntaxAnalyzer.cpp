#include <iostream>
#include <fstream>
#include <vector>
#include <map>
// ***
// ANDRE's Syntax Analyzer Independent Part (grouped with Hunter)
// ***
using namespace std;

// true, false, not -> removed
// var -> added

// Add to symboltable in VARS, make sure variable is not already in symboltable

class SyntaxAnalyzer {
private:
    vector<string> lexemes;
    vector<string> tokens;
    vector<string>::iterator lexitr;
    vector<string>::iterator tokitr;
    map<string, string> symboltable;

    bool vdec() {
        // Person 1
        return true;
    }

    bool vars() {
        bool typeWorked = false;
        //Person 2
        // TYPE id {, id} ;
        // TYPE -> integer | string
        if (typeInt()) {
            if (( tokitr != tokens.end()) && (*tokitr == "t_id") ) {
                if ( !(symboltable.contains(*lexitr)) ) {
                    symboltable[*lexitr] = "number";
                    tokitr++; lexitr++;
                    while ((tokitr != tokens.end()) && (*tokitr == "s_comma")) {
                        tokitr++; lexitr++;
                        if ( !(symboltable.contains(*lexitr)) ) {
                            symboltable[*lexitr] = "number";
                            tokitr++; lexitr++;
                        }
                        else {
                            return false;
                        }
                    }
                }
                typeWorked = true;
            }
        }
        else if (typeString()) {
            typeWorked = true;
            if (( tokitr != tokens.end()) && (*tokitr == "t_id")) {
                if ( !(symboltable.contains(*lexitr)) ) {
                    symboltable[*lexitr] = "string";
                    tokitr++; lexitr++;
                    while ((tokitr != tokens.end()) && (*tokitr == "s_comma")) {
                        tokitr++; lexitr++;
                        if ( !(symboltable.contains(*lexitr)) ) {
                            symboltable[*lexitr] = "string";
                            tokitr++; lexitr++;
                        }
                        else {
                            return false;
                        }
                    }
                }
                typeWorked = true;
            }
        }
        if (typeWorked) {
            if (( tokitr != tokens.end()) && (*tokitr == "s_semicolon")) {
                tokitr++; lexitr++;
                return true;
            }
        }
        return false;
    }

    bool typeInt() {
        // PERSON 2
        // integer | string
        if ( (tokitr != tokens.end()) && (*tokitr == "t_integer") ) {
            tokitr++; lexitr++;
            return true;
        }
        return false;
    }
    bool typeString() {
        if ( (tokitr != tokens.end()) && (*tokitr == "t_string")) {
            tokitr++; lexitr++;
            return true;
        }
        return false;
    }

    bool stmtlist() {
        // Person 1
        return true;
    }

    bool stmt() {
        // PERSON 2
        // IFSTMT | WHILESTMT | ASSIGNSTMT | INPUTSTMT | OUTPUTSTMT
        if (ifstmt()) {
            return true;
        }
        else if (whilestmt()) {
            return true;
        }
        else if (assignstmt()) {
            return true;
        }
        else if (inputstmt()) {
            return true;
        }
        else if (outputstmt()) {
            return true;
        }
        else {
            return false;
        }
    }

    bool ifstmt() {
        // Person 1
        return true;
    }

    bool elsepart() {
        // Person 1
        return true;
    }

    bool whilestmt() {
        // PERSON 2
        // while (LOGEXPR) loop STMTLIST end loop
        if ( (tokitr != tokens.end()) && (*tokitr == "t_while") ) {
            tokitr++; lexitr++;
            if ( (tokitr != tokens.end()) && (*tokitr == "s_lparen") ) {
                tokitr++; lexitr++;
                if (logexpr()) {
                    if ( (tokitr != tokens.end()) && (*tokitr == "s_rparen") ) {
                        tokitr++; lexitr++;
                        if ( (tokitr != tokens.end()) && (*tokitr == "t_loop") ) {
                            tokitr++; lexitr++;
                            if (stmtlist()) {
                                if ( (tokitr != tokens.end()) && (*tokitr == "t_end") ) {
                                    tokitr++; lexitr++;
                                    if ( (tokitr != tokens.end()) && (*tokitr == "t_loop") ) {
                                        tokitr++; lexitr++;
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return false;
    }

    bool assignstmt() {
        // Person 1
        return true;
    }

    bool inputstmt() {
        // PERSON 2
        // input (id)
        // Requires type exists checking
        if ((tokitr != tokens.end()) && (*tokitr == "t_input")) {
            tokitr++; lexitr++;
            if ((tokitr != tokens.end()) && (*tokitr == "s_lparen")) {
                tokitr++; lexitr++;
                if ((tokitr != tokens.end()) && (*tokitr == "t_id")) {
                    if (symboltable.contains(*lexitr)) {
                        tokitr++; lexitr++;
                        if ((tokitr != tokens.end() && (*tokitr == "s_rparen"))) {
                            tokitr++; lexitr++;
                            return true;
                        }
                    }
                    else {
                        cout << "FAILED Type check" << endl;
                        // TYPE CHECK FAILED
                    }
                }
            }

        }
        return false;
    }

    bool outputstmt() {
        // Person 1
        return true;
    }

    bool logexpr() {
        // Person 1
        return true;
    }

    bool relexpr() {
        // Person 2
        // ARITHEXP RELOP ARITHEXPR
        if (arithexpr()) {
            if (relop()) {
                if (arithexpr()) {
                    return true;
                }
            }
        }
        return false;
    }

    bool arithexpr() {
        // PERSON 2
        // NUMTERM {ARITHOP NUMTERM}
        if (numterm()) {
            while (arithop()) {
                if (!(numterm())) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }

    bool numterm() {
        // Person 1
        // number | integer-id
        // Requires type match checking
        return true;
    }

    bool strterm() {
        // PERSON 2
        // text | string-id
        if ((tokitr != tokens.end() && (*tokitr == "t_text"))) {
            // TYPE CHECKING
            tokitr++; lexitr++;
            return true;
        }
        else if ((tokitr != tokens.end() && (*tokitr == "t_id"))) {
            if ((symboltable.contains(*lexitr)) && (symboltable[*lexitr] == "string")) {
                tokitr++; lexitr++;
                return true;
            }
        }
        return false;
    }

    bool logicop() {
        // Person 1
        return true;
    }

    bool relop() {
        // PERSON 2
        // == | < | <= | > | >= | !=
        if ((tokitr != tokens.end() && (*tokitr == "s_equal"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_lesser"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_lesserEqual"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_greater"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_greaterEqual"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_nequal"))) {
            tokitr++; lexitr++;
            return true;
        }
        return false;
    }

    bool arithop() {
        // PERSON 2
        // + | - | * | / | %
        if ((tokitr != tokens.end() && (*tokitr == "s_plus"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_minus"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_multiply"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_divide"))) {
            tokitr++; lexitr++;
            return true;
        }
        if ((tokitr != tokens.end() && (*tokitr == "s_mod"))) {
            tokitr++; lexitr++;
            return true;
        }
        return false;
    }

public:
    SyntaxAnalyzer(istream &infile) {
        // pre: 1st parameter consists of an open file containing a source code's
        //	valid scanner/lexical analyzer output.  This data must be in the form: token : lexeme
        // post: the vectors have been populated
        string token;
        string lexeme;
        string line;

        while (getline(infile, line)) {
            token = "";
            lexeme = "";
            int i = 0;

            while (i < line.length() && line[i] != ' ') {
                token += line[i];
                i++;
            }
            i++;
            lexeme = line.substr(i);

            tokens.push_back(token);
            lexemes.push_back(lexeme);
        }
    }

    bool parse() {
        tokitr = tokens.begin();
        lexitr = lexemes.begin();

        vdec();
        if ((tokitr != tokens.end()) && (*tokitr == "t_main")) {
            tokitr++;
            lexitr++;
            if (stmtlist()) {
                if ((tokitr != tokens.end()) && (*tokitr == "t_end")) {
                    return true;
                }
            }
        }
        return false;
    }
};
