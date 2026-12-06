#if !defined(__LEXER_UTILS_H__)
#define __LEXER_UTILS_H__

#define IS_ALPHA(x)     ((x) >= 'a' && (x) <= 'z')   || ((x) >= 'A' && (x) <= 'Z')
#define IS_NUM(x)       ((x) >= '0' && (x) <= '9')
#define IS_OCTAL(x)       ((x) >= '0' && (x) <= '7')
#define IS_HEX(x)       (((x) >= '0' && (x) <= '9') || (x) >= 'a' && (x) <= 'f')   || ((x) >= 'A' && (x) <= 'F' )
#define IS_ALPHANUM(x)  IS_ALPHA(x) || IS_NUM(x)

#define LEXER_NUM_CASE      \
    case '0':               \
    case '1':               \
    case '2':               \
    case '3':               \
    case '4':               \
    case '5':               \
    case '6':               \
    case '7':               \
    case '8':               \
    case '9'

#define LEXER_ALPHAL_CASE      \
    case 'a':               \
    case 'b':               \
    case 'c':               \
    case 'd':               \
    case 'e':               \
    case 'f':               \
    case 'g':               \
    case 'h':               \
    case 'i':               \
    case 'j':               \
    case 'k':               \
    case 'l':               \
    case 'm':               \
    case 'n':               \
    case 'o':               \
    case 'p':               \
    case 'q':               \
    case 'r':               \
    case 's':               \
    case 't':               \
    case 'u':               \
    case 'v':               \
    case 'w':               \
    case 'x':               \
    case 'y':               \
    case 'z':
 
#define LEXER_ALPHAU_CASE      \
    case 'A':               \
    case 'B':               \
    case 'C':               \
    case 'D':               \
    case 'E':               \
    case 'F':               \
    case 'G':               \
    case 'H':               \
    case 'I':               \
    case 'J':               \
    case 'K':               \
    case 'L':               \
    case 'M':               \
    case 'N':               \
    case 'O':               \
    case 'P':               \
    case 'Q':               \
    case 'R':               \
    case 'S':               \
    case 'T':               \
    case 'U':               \
    case 'V':               \
    case 'W':               \
    case 'X':               \
    case 'Y':               \
    case 'Z':
 
#define LEXER_OPERATOR      \
    case '+':               \
    case '-':               \
    case '*':               \
    case '/':               \
    case '^':               \
    case '>':               \
    case '<':               \
    case '|':               \
    case '&':

#endif // __LEXER_UTILS_H__
