#include "main.h"

int is_keyword(const char buff[])
{
    static const char *keyword[] = {"auto", "break", "case", "char", "const", "continue", "default", "do", "double", "else", "enum", "extern", "float", "for", "goto", "if", "int", "long", "register", "return", "short", "signed", "sizeof", "static", "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"};
    for (int i = 0; i < 32; i++)
    {
        if (strcmp(keyword[i], buff) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int is_function(FILE *fp)
{
    int ch;
    long curr = ftell(fp);

    if (curr == -1L)
    {
        fprintf(stderr, "Failed to get file position\n");
        return -1;
    }

    while ((ch = fgetc(fp)) != EOF && isspace(ch))
        ;

    int read_error = ferror(fp);

    if (fseek(fp, curr, SEEK_SET) != 0)
    {
        fprintf(stderr, "Failed to restore file position\n");
        return -1;
    }

    if (read_error)
    {
        fprintf(stderr, "Error reading source file\n");
        return -1;
    }

    if (ch == '(')
    {
        return 1;
    }

    return 0;
}

int is_operator(int ch)
{
    const char *operators = "+-*/%=<>!&|^~?:.";
    if (ch == EOF || ch == '\0')
        return 0;
    return strchr(operators, ch) != NULL;
}

int is_special_symbol(int ch)
{
    const char *symbol = "(){};,[]";
    if (ch == EOF || ch == '\0')
        return 0;
    return strchr(symbol, ch) != NULL;
}
