#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_IDENT_LEN 1024

typedef enum {
    IDENFR,     // 标识符
    INTCON,     // 整型常量
    CHARCON,    // 字符常量
    STRCON,     // 字符串常量
    CONSTTK,    // const
    INTTK,      // int
    CHARTK,     // char
    VOIDTK,     // void
    MAINTK,     // main
    IFTK,       // if
    ELSETK,     // else
    DOTK,       // do
    WHILETK,    // while
    FORTK,      // for
    SCANFTK,    // scanf
    PRINTFTK,   // printf
    RETURNTK,   // return
    PLUS,       // +
    MINU,       // -
    MULT,       // *
    DIV,        // /
    LSS,        // <
    LEQ,        // <=
    GRE,        // >
    GEQ,        // >=
    EQL,        // ==
    NEQ,        // !=
    ASSIGN,     // =
    SEMICN,     // ;
    COMMA,      // ,
    LPARENT,    // (
    RPARENT,    // )
    LBRACK,     // [
    RBRACK,     // ]
    LBRACE,     // {
    RBRACE,     // }
    TOKEN_END
} TokenType;

static const struct {
    const char* str;
    TokenType type;
} keywords[] = {
    {"const", CONSTTK},
    {"int", INTTK},
    {"char", CHARTK},
    {"void", VOIDTK},
    {"main", MAINTK},
    {"if", IFTK},
    {"else", ELSETK},
    {"do", DOTK},
    {"while", WHILETK},
    {"for", FORTK},
    {"scanf", SCANFTK},
    {"printf", PRINTFTK},
    {"return", RETURNTK}
};

static const char* token_names[] = {
    "IDENFR",   // 标识符
    "INTCON",   // 整型常量
    "CHARCON",  // 字符常量
    "STRCON",   // 字符串常量
    "CONSTTK",  // const
    "INTTK",    // int
    "CHARTK",   // char
    "VOIDTK",   // void
    "MAINTK",   // main
    "IFTK",     // if
    "ELSETK",   // else
    "DOTK",     // do
    "WHILETK",  // while
    "FORTK",    // for
    "SCANFTK",  // scanf
    "PRINTFTK", // printf
    "RETURNTK", // return
    "PLUS",     // +
    "MINU",     // -
    "MULT",     // *
    "DIV",      // /
    "LSS",      // <
    "LEQ",      // <=
    "GRE",      // >
    "GEQ",      // >=
    "EQL",      // ==
    "NEQ",      // !=
    "ASSIGN",   // =
    "SEMICN",   // ;
    "COMMA",    // ,
    "LPARENT",  // (
    "RPARENT",  // )
    "LBRACK",   // [
    "RBRACK",   // ]
    "LBRACE",   // {
    "RBRACE"    // }
};

typedef struct {
    FILE* fp;
    int curr;
    unsigned line;
} Lexer;

void cleanup(Lexer* l, FILE* out) {
    if (l && l->fp) fclose(l->fp);
    if (out) fclose(out);
}

void init_lexer(Lexer* l, const char* filename) {
    if (!l || !filename) return;
    
    memset(l, 0, sizeof(Lexer));
    l->fp = fopen(filename, "r");
    if (!l->fp) {
        perror("Failed to open input file");
        exit(EXIT_FAILURE);
    }
    l->curr = fgetc(l->fp);
    l->line = 1;
}

// 跳过空白字符
void skip_whitespace(Lexer* l) {
    while (l->curr != EOF && isspace(l->curr)) {
        if (l->curr == '\n') l->line++;
        l->curr = fgetc(l->fp);
    }
}

// 检查是否是关键字
TokenType check_keyword(const char* str) {
    for (size_t i = 0; i < sizeof(keywords)/sizeof(keywords[0]); i++) {
        if (strcmp(str, keywords[i].str) == 0) {
            return keywords[i].type;
        }
    }
    return IDENFR;
}

TokenType next_token(Lexer* l, char* lexeme) {
    if (!l || !lexeme) return TOKEN_END;
    
    int idx = 0;
    memset(lexeme, 0, MAX_IDENT_LEN+1);

    skip_whitespace(l);
    if (l->curr == EOF) return TOKEN_END;

    // 处理标识符和关键字
    if (isalpha(l->curr) || l->curr == '_') {
        while (isalnum(l->curr) || l->curr == '_') {
            if (idx < MAX_IDENT_LEN) {
                lexeme[idx++] = l->curr;
            }
            l->curr = fgetc(l->fp);
        }
        return check_keyword(lexeme);
    }

    // 处理数字
    if (isdigit(l->curr)) {
        while (isdigit(l->curr)) {
            if (idx < MAX_IDENT_LEN) {
                lexeme[idx++] = l->curr;
            }
            l->curr = fgetc(l->fp);
        }
        return INTCON;
    }

    // 处理字符常量
    if (l->curr == '\'') {
        l->curr = fgetc(l->fp);
        if (l->curr != EOF) {
            lexeme[idx++] = l->curr;
            l->curr = fgetc(l->fp);
            if (l->curr == '\'') {
                l->curr = fgetc(l->fp);
                return CHARCON;
            }
        }
        return TOKEN_END;
    }

    // 处理字符串常量
    if (l->curr == '"') {
        l->curr = fgetc(l->fp);
        while (l->curr != EOF && l->curr != '"') {
            if (idx < MAX_IDENT_LEN) {
                // 处理转义字符
                if (l->curr == '\\') {
                    l->curr = fgetc(l->fp);
                    if (l->curr == 'n') {
                        lexeme[idx++] = '\\';
                        lexeme[idx++] = 'n';
                    } else {
                        lexeme[idx++] = l->curr;
                    }
                } else {
                    lexeme[idx++] = l->curr;
                }
            }
            l->curr = fgetc(l->fp);
        }
        if (l->curr == '"') {
            l->curr = fgetc(l->fp);
            return STRCON;
        }
        return TOKEN_END;
    }

    // 处理运算符和分隔符
    char c = l->curr;
    lexeme[idx++] = c;
    l->curr = fgetc(l->fp);
    
    switch (c) {
        case '+': return PLUS;
        case '-': return MINU;
        case '*': return MULT;
        case '/': return DIV;
        case '=':
            if (l->curr == '=') {
                lexeme[idx++] = l->curr;
                l->curr = fgetc(l->fp);
                return EQL;
            }
            return ASSIGN;
        case '<':
            if (l->curr == '=') {
                lexeme[idx++] = l->curr;
                l->curr = fgetc(l->fp);
                return LEQ;
            }
            return LSS;
        case '>':
            if (l->curr == '=') {
                lexeme[idx++] = l->curr;
                l->curr = fgetc(l->fp);
                return GEQ;
            }
            return GRE;
        case '!':
            if (l->curr == '=') {
                lexeme[idx++] = l->curr;
                l->curr = fgetc(l->fp);
                return NEQ;
            }
            break;
        case ';': return SEMICN;
        case ',': return COMMA;
        case '(': return LPARENT;
        case ')': return RPARENT;
        case '[': return LBRACK;
        case ']': return RBRACK;
        case '{': return LBRACE;
        case '}': return RBRACE;
    }
    
    return TOKEN_END;
}

int main() {
    Lexer lexer;
    init_lexer(&lexer, "testfile.txt");

    FILE* out = fopen("output.txt", "w");
    if (!out) {
        perror("Failed to open output file");
        cleanup(&lexer, NULL);
        return EXIT_FAILURE;
    }

    char lexeme[MAX_IDENT_LEN + 1];
    TokenType type;

    while ((type = next_token(&lexer, lexeme)) != TOKEN_END) {
        fprintf(out, "%s %s\n", token_names[type], lexeme);
    }

    cleanup(&lexer, out);
    return EXIT_SUCCESS;
}    