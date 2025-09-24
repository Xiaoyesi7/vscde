#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstring>

using namespace std;
ofstream myOutput("output.txt");

string STR[] = {
    "IDENFR", "INTCON", "CHARCON", "STRCON", "CONSTTK",
    "INTTK", "CHARTK", "VOIDTK", "MAINTK", "IFTK", "ELSETK", "DOTK",
    "WHILETK", "FORTK", "SCANFTK", "PRINTFTK", "RETURNTK", "PLUS", "MINU", "MULT",
    "DIV", "LSS", "LEQ", "GRE", "GEQ", "EQL", "NEQ", "ASSIGN", "SEMICN", "COMMA",
    "LPARENT", "RPARENT", "LBRACK", "RBRACK", "LBRACE", "RBRACE", "END", "WRONG"
};

class Parser {
private:
    vector<string> tokens;
    size_t pos;

public:
    Parser(const vector<string>& inputTokens) : tokens(inputTokens), pos(0) {}

    string peek() {
        if (pos < tokens.size()) {
            return tokens[pos].substr(0, tokens[pos].find(" "));
        }
        return "END";
    }

    string peek1() {
        if (pos + 1 < tokens.size()) {
            return tokens[pos + 1].substr(0, tokens[pos + 1].find(" "));
        }
        return "END";
    }

    string peek2() {
        if (pos + 2 < tokens.size()) {
            return tokens[pos + 2].substr(0, tokens[pos + 2].find(" "));
        }
        return "END";
    }

    string consume(string expectedType) {
        if (pos >= tokens.size()) return " ";
        
        string currentToken = peek();
        if (currentToken == expectedType) {
            myOutput << tokens[pos] << endl;
            pos++;
            return currentToken;
        }
        return " ";
    }

    void String() {
        if (peek() == "STRCON") {
            consume("STRCON");
            myOutput << "<字符串>" << endl;
        }
    }

    void procedure() {
        if (peek() == "CONSTTK") constDeclear();
        if ((peek() == "INTTK" || peek() == "CHARTK") && (peek2() != "LPARENT")) {
            variableDeclear();
        }
        while ((peek() == "INTTK" || peek() == "CHARTK" || peek() == "VOIDTK") && peek1() != "MAINTK") {
            if (peek() == "INTTK" || peek() == "CHARTK") {
                functionDefinationWithReturn();
            } else {
                functionDefinationWithoutReturn();
            }
        }
        mainFunction();
        myOutput << "<程序>" << endl;
    }

    void constDeclear() {
        consume("CONSTTK");
        constDefination();
        consume("SEMICN");
        while (peek() == "CONSTTK") {
            consume("CONSTTK");
            constDefination();
            consume("SEMICN");
        }
        myOutput << "<常量说明>" << endl;
    }

    void constDefination() {
        if (peek() == "INTTK") {
            consume("INTTK");
            identifier();
            consume("ASSIGN");
            integer();
            while (peek() == "COMMA") {
                consume("COMMA");
                identifier();
                consume("ASSIGN");
                integer();
            }
        } else if (peek() == "CHARTK") {
            consume("CHARTK");
            identifier();
            consume("ASSIGN");
            consume("CHARCON");
            while (peek() == "COMMA") {
                consume("COMMA");
                identifier();
                consume("ASSIGN");
                consume("CHARCON");
            }
        }
        myOutput << "<常量定义>" << endl;
    }

    void unsignedInteger() {
        consume("INTCON");
        myOutput << "<无符号整数>" << endl;
    }

    void integer() {
        if (peek() == "PLUS" || peek() == "MINU") {
            consume(peek());
        }
        unsignedInteger();
        myOutput << "<整数>" << endl;
    }

    void identifier() {
        consume("IDENFR");
    }

    void declearHead() {
        if (peek() == "INTTK") {
            consume("INTTK");
            identifier();
        } else if (peek() == "CHARTK") {
            consume("CHARTK");
            identifier();
        }
        myOutput << "<声明头部>" << endl;
    }

    void variableDeclear() {
        variableDefination();
        consume("SEMICN");
        while ((peek() == "INTTK" || peek() == "CHARTK") && (peek2() != "LPARENT")) {
            variableDefination();
            consume("SEMICN");
        }
        myOutput << "<变量说明>" << endl;
    }

    void variableDefination() {
        typeIdentifier();
        identifier();
        if (peek() == "LBRACK") {
            consume("LBRACK");
            unsignedInteger();
            consume("RBRACK");
        }
        while (peek() == "COMMA") {
            consume("COMMA");
            identifier();
            if (peek() == "LBRACK") {
                consume("LBRACK");
                unsignedInteger();
                consume("RBRACK");
            }
        }
        myOutput << "<变量定义>" << endl;
    }

    void typeIdentifier() {
        if (peek() == "INTTK" || peek() == "CHARTK") {
            consume(peek());
        }
    }

    void functionDefinationWithReturn() {
        declearHead();
        consume("LPARENT");
        parameterTable();
        consume("RPARENT");
        consume("LBRACE");
        compoundSentence();
        consume("RBRACE");
        myOutput << "<有返回值函数定义>" << endl;
    }

    void functionDefinationWithoutReturn() {
        consume("VOIDTK");
        identifier();
        consume("LPARENT");
        parameterTable();
        consume("RPARENT");
        consume("LBRACE");
        compoundSentence();
        consume("RBRACE");
        myOutput << "<无返回值函数定义>" << endl;
    }

    void compoundSentence() {
        if (peek() == "CONSTTK") constDeclear();
        if (peek() == "INTTK" || peek() == "CHARTK") variableDeclear();
        sentenceList();
        myOutput << "<复合语句>" << endl;
    }

    void parameterTable() {
        typeIdentifier();
        identifier();
        while (peek() == "COMMA") {
            consume("COMMA");
            typeIdentifier();
            identifier();
        }
        myOutput << "<参数表>" << endl;
    }

    void mainFunction() {
        consume("VOIDTK");
        consume("MAINTK");
        consume("LPARENT");
        consume("RPARENT");
        consume("LBRACE");
        compoundSentence();
        consume("RBRACE");
        myOutput << "<主函数>" << endl;
    }

    void expression() {
        while (peek() == "PLUS" || peek() == "MINU") {
            consume(peek());
        }
        item();
        while (peek() == "PLUS" || peek() == "MINU") {
            consume(peek());
            item();
        }
        myOutput << "<表达式>" << endl;
    }

    void item() {
        factor();
        while ((peek() == "MULT" || peek() == "DIV") && (peek1() != "MULT" && peek1() != "DIV")) {
            consume(peek());
            factor();
        }
        myOutput << "<项>" << endl;
    }

    void factor() {
        if (peek() == "IDENFR" && peek1() != "LPARENT") {
            identifier();
            if (peek() == "LBRACK") {
                consume("LBRACK");
                expression();
                consume("RBRACK");
            }
        } else if (peek() == "LPARENT") {
            consume("LPARENT");
            expression();
            consume("RPARENT");
        } else if (peek() == "INTCON" || peek() == "PLUS" || peek() == "MINU") {
            integer();
        } else if (peek() == "CHARCON") {
            consume("CHARCON");
        }
        if (peek() == "IDENFR" && peek1() == "LPARENT") {
            functionCallWithReturn();
        }
        myOutput << "<因子>" << endl;
    }

    void sentence() {
        if (peek() == "IFTK") {
            conditionSentence();
        } else if (peek() == "WHILETK" || peek() == "DOTK" || peek() == "FORTK") {
            loopSentence();
        } else if (peek() == "LBRACE") {
            consume("LBRACE");
            sentenceList();
            consume("RBRACE");
        } else if (peek() == "IDENFR" && peek1() == "LPARENT") {
            functionCallWithoutReturn();
            consume("SEMICN");
        } else if (peek() == "PRINTFTK") {
            printSentence();
            consume("SEMICN");
        } else if (peek() == "SCANFTK") {
            readSentence();
            consume("SEMICN");
        } else if ((peek() == "IDENFR" && peek1() == "ASSIGN") ||
                  (peek() == "IDENFR" && peek1() == "LBRACK")) {
            assignSentence();
            consume("SEMICN");
        } else if (peek() == "RETURNTK") {
            returnSentence();
            consume("SEMICN");
        } else {
            consume("SEMICN");
        }
        myOutput << "<语句>" << endl;
    }

    void assignSentence() {
        identifier();
        if (peek() == "LBRACK") {
            consume("LBRACK");
            expression();
            consume("RBRACK");
        }
        consume("ASSIGN");
        expression();
        myOutput << "<赋值语句>" << endl;
    }

    void conditionSentence() {
        consume("IFTK");
        consume("LPARENT");
        condition();
        consume("RPARENT");
        sentence();
        if (peek() == "ELSETK") {
            consume("ELSETK");
            sentence();
        }
        myOutput << "<条件语句>" << endl;
    }

    void condition() {
        expression();
        if (peek() == "LSS" || peek() == "LEQ" || peek() == "GRE" || peek() == "GEQ" || 
            peek() == "EQL" || peek() == "NEQ") {
            consume(peek());
            expression();
        }
        myOutput << "<条件>" << endl;
    }

    void loopSentence() {
        if (peek() == "WHILETK") {
            consume("WHILETK");
            consume("LPARENT");
            condition();
            consume("RPARENT");
            sentence();
        } else if (peek() == "DOTK") {
            consume("DOTK");
            sentence();
            consume("WHILETK");
            consume("LPARENT");
            condition();
            consume("RPARENT");
        } else if (peek() == "FORTK") {
            consume("FORTK");
            consume("LPARENT");
            identifier();
            consume("ASSIGN");
            expression();
            consume("SEMICN");
            condition();
            consume("SEMICN");
            identifier();
            consume("ASSIGN");
            identifier();
            if (peek() == "PLUS" || peek() == "MINU") {
                consume(peek());
            }
            stepLength();
            consume("RPARENT");
            sentence();
        }
        myOutput << "<循环语句>" << endl;
    }

    void stepLength() {
        unsignedInteger();
        myOutput << "<步长>" << endl;
    }

    void functionCallWithReturn() {
        identifier();
        consume("LPARENT");
        valueParameterTable();
        consume("RPARENT");
        myOutput << "<有返回值函数调用语句>" << endl;
    }

    void functionCallWithoutReturn() {
        identifier();
        consume("LPARENT");
        valueParameterTable();
        consume("RPARENT");
        myOutput << "<无返回值函数调用语句>" << endl;
    }

    void valueParameterTable() {
        if (peek() != "RPARENT") {
            expression();
            while (peek() == "COMMA") {
                consume("COMMA");
                expression();
            }
        }
        myOutput << "<值参数表>" << endl;
    }

    void sentenceList() {
        while (peek() != "RBRACE") {
            sentence();
        }
        myOutput << "<语句列>" << endl;
    }

    void readSentence() {
        consume("SCANFTK");
        consume("LPARENT");
        while (peek() != "RPARENT") {
            identifier();
            if (peek() == "COMMA") {
                consume("COMMA");
            }
        }
        consume("RPARENT");
        myOutput << "<读语句>" << endl;
    }

    void printSentence() {
        consume("PRINTFTK");
        consume("LPARENT");
        if (peek() == "STRCON") {
            String();
            if (peek() == "COMMA") {
                consume("COMMA");
                expression();
            }
        } else {
            expression();
        }
        consume("RPARENT");
        myOutput << "<写语句>" << endl;
    }

    void returnSentence() {
        consume("RETURNTK");
        if (peek() == "LPARENT") {
            consume("LPARENT");
            expression();
            consume("RPARENT");
        }
        myOutput << "<返回语句>" << endl;
    }
};

const char* rwtab[13] = { 
    "const","int","char","void","main","if","else",
    "do","while","for","scanf","printf","return" 
};

enum Type {
    IDENFR, INTCON, CHARCON, STRCON, CONSTTK,
    INTTK, CHARTK, VOIDTK, MAINTK, IFTK, ELSETK, DOTK,
    WHILETK, FORTK, SCANFTK, PRINTFTK, RETURNTK, PLUS, MINU, MULT,
    DIV, LSS, LEQ, GRE, GEQ, EQL, NEQ, ASSIGN, SEMICN, COMMA,
    LPARENT, RPARENT, LBRACK, RBRACK, LBRACE, RBRACE, END, WRONG
} syn;

char prog[8000], token[32];
char ch;
int p, m, n, sum;

void scaner() {
    for (n = 0; n < 32; n++) token[n] = '\0';
    m = 0;
    ch = prog[p++];

    while (ch == ' ' || ch == '\n' || ch == '\t') ch = prog[p++];

    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch == '_')) {
        while ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || 
              (ch >= '0' && ch <= '9') || (ch == '_')) {
            token[m++] = ch;
            ch = prog[p++];
        }
        token[m++] = '\0';
        p--;

        syn = IDENFR;
        for (n = 0; n < 13; n++) {
            if (strcmp(token, rwtab[n]) == 0) {
                syn = static_cast<Type>(n + 4);
                break;
            }
        }
    } else if (ch == '\'') {
        ch = prog[p++];
        token[m++] = ch;
        ch = prog[p++];
        if (ch != '\'') {
            syn = WRONG;
            p--;
        } else {
            syn = CHARCON;
            token[m++] = '\0';
        }
    } else if (ch == '\"') {
        ch = prog[p++];
        while (ch == 32 || ch == 33 || (ch > 35 && ch < 126)) {
            token[m++] = ch;
            ch = prog[p++];
        }
        if (ch != '\"') {
            syn = WRONG;
            p--;
        } else {
            syn = STRCON;
            token[m++] = '\0';
        }
    } else if (ch >= '0' && ch <= '9') {
        sum = 0;
        while (ch >= '0' && ch <= '9') {
            sum = sum * 10 + ch - '0';
            ch = prog[p++];
        }
        p--;
        syn = INTCON;
    } else {
        switch (ch) {
            case '<': token[m++] = ch;
                ch = prog[p++];
                if (ch == '=') { syn = LEQ; token[m++] = ch; }
                else { syn = LSS; p--; }
                break;
            case '>': token[m++] = ch;
                ch = prog[p++];
                if (ch == '=') { syn = GEQ; token[m++] = ch; }
                else { syn = GRE; p--; }
                break;
            case '=': token[m++] = ch;
                ch = prog[p++];
                if (ch == '=') { syn = EQL; token[m++] = ch; }
                else { syn = ASSIGN; p--; }
                break;
            case '!': token[m++] = ch;
                ch = prog[p++];
                if (ch == '=') { syn = NEQ; token[m++] = ch; }
                else { syn = WRONG; p--; }
                break;
            case '+': syn = PLUS; token[0] = ch; break;
            case '-': syn = MINU; token[0] = ch; break;
            case '*': syn = MULT; token[0] = ch; break;
            case '/': syn = DIV; token[0] = ch; break;
            case ',': syn = COMMA; token[0] = ch; break;
            case ';': syn = SEMICN; token[0] = ch; break;
            case '(': syn = LPARENT; token[0] = ch; break;
            case ')': syn = RPARENT; token[0] = ch; break;
            case '[': syn = LBRACK; token[0] = ch; break;
            case ']': syn = RBRACK; token[0] = ch; break;
            case '{': syn = LBRACE; token[0] = ch; break;
            case '}': syn = RBRACE; token[0] = ch; break;
            case 0: syn = END; token[0] = ch; break;
            default: syn = WRONG;
        }
    }
}

int main() {
    p = 0;
    FILE* file = fopen("testfile.txt", "r");
    if (!file) {
        cout << "FILE OPEN ERROR" << endl;
        return 1;
    }
    fread(prog, sizeof(char), 7999, file);
    fclose(file);

    p = 0;
    FILE* output = fopen("test.txt", "w");
    if (!output) {
        cout << "OUTPUT FILE ERROR" << endl;
        return 1;
    }

    do {
        scaner();
        switch (syn) {
            case INTCON:
                fprintf(output, "INTCON %d\n", sum);
                break;
            case CHARCON:
                fprintf(output, "CHARCON %s\n", token);
                break;
            case STRCON:
                fprintf(output, "STRCON %s\n", token);
                break;
            case WRONG:
            case END:
                break;
            default:
                fprintf(output, "%s %s\n", STR[syn].c_str(), token);
        }
    } while (syn != END);
    fclose(output);

    ifstream input("test.txt");
    vector<string> tokens;
    string line;
    while (getline(input, line)) {
        tokens.push_back(line);
    }

    Parser parser(tokens);
    parser.procedure();
    myOutput.close();

    return 0;
}