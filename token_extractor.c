#include "main.h"

int extract_word(FILE *fp, int first_char, char buff[], size_t capacity)
{
    size_t index = 0;
    int ch;
    int overflow = 0;

    // Validate buffer capacity
    if (capacity < 2)
    {
        printf("Insufficient buffer size\n");
        return 0;
    }

    // Store the first character
    buff[index++] = first_char;

    // Extract remaining characters
    while ((ch = fgetc(fp)) != EOF &&
           (isalnum(ch) || ch == '_'))
    {
        if (index < capacity - 1)
        {
            buff[index++] = ch;
        }
        else
        {
            overflow = 1;
        }
    }

    // Push back the non-identifier character
    if (ch != EOF)
    {
        if (ungetc(ch, fp) == EOF)
        {
            buff[index] = '\0';
            fprintf(stderr, "Failed to push back character\n");
            return 0;
        }
    }

    // Null-terminate the buffer
    buff[index] = '\0';

    // Check for file reading errors
    if (ferror(fp))
    {
        printf("Error reading source file\n");
        return 0;
    }

    // Report oversized token
    if (overflow)
    {
        printf("Error: Token exceeds maximum buffer size\n");
        return 0;
    }

    return 1;
}

int extract_number(FILE *fp, int first_char, char buff[], size_t capacity)
{
    size_t index = 0;
    int ch, overflow = 0, dot_seen = (first_char == '.'), hex_seen = 0;

    // Validate buffer capacity
    if (capacity < 2)
    {
        fprintf(stderr, "Insufficient buffer size\n");
        return 0;
    }

    // Validate the first character
    if (!isdigit(first_char) && first_char != '.')
    {
        fprintf(stderr, "Invalid numeric character\n");
        return 0;
    }

    // Store the first character
    buff[index++] = first_char;
    if (first_char == '0')
    {
        ch = fgetc(fp);
        if (ch == 'x' || ch == 'X')
        {
            hex_seen = 1;
            if (index < capacity - 1)
            {
                buff[index++] = ch;
            }
            else
            {
                overflow = 1;
            }
        }
        else if (ch != EOF)
        {
            if (ungetc(ch, fp) == EOF)
            {
                fprintf(stderr, "Failed to push back character\n");
                return 0;
            }
        }
    }
    // Extract consecutive digits
    while ((ch = fgetc(fp)) != EOF && (hex_seen ? isxdigit(ch) : (isdigit(ch) || (ch == '.' && !dot_seen))))
    {
        if (ch == '.')
            dot_seen = 1;
        if (index < capacity - 1)
        {
            buff[index++] = ch;
        }
        else
        {
            overflow = 1;
        }
    }

    // Null-terminate the buffer
    buff[index] = '\0';

    // Check for file reading errors
    if (ferror(fp))
    {
        fprintf(stderr, "Error reading source file\n");
        return 0;
    }

    // Push back the non-digit character
    if (ch != EOF)
    {
        if (ungetc(ch, fp) == EOF)
        {
            fprintf(stderr, "Failed to push back character\n");
            return 0;
        }
    }

    // Report oversized token
    if (overflow)
    {
        fprintf(stderr, "Error: Token exceeds maximum buffer size\n");
        return 0;
    }

    return 1;
}

int extract_string(FILE *fp, int first_char, char buff[], size_t capacity)
{
    size_t index = 0;
    int ch;
    int overflow = 0;
    int escaped = 0;
    int closed = 0;

    // Validate buffer capacity
    if (capacity < 3)
    {
        fprintf(stderr, "Insufficient buffer size\n");
        return 0;
    }

    // Validate the opening double quote
    if (first_char != '"')
    {
        fprintf(stderr, "Invalid string delimiter\n");
        return 0;
    }

    // Store the opening double quote
    buff[index++] = first_char;

    // Extract string characters
    while ((ch = fgetc(fp)) != EOF)
    {
        // Detect an invalid newline
        if (ch == '\n' && !escaped)
        {
            break;
        }

        if (ch == 0)
        {
            fprintf(stderr, "Unexpected NUL in literal\n");
            return 0;
        }

        // Store character safely
        if (index < capacity - 1)
        {
            buff[index++] = ch;
        }
        else
        {
            overflow = 1;
        }

        // Handle escaped characters
        if (escaped)
        {
            escaped = 0;
            continue;
        }

        // Detect the beginning of an escape sequence
        if (ch == '\\')
        {
            escaped = 1;
            continue;
        }

        // Detect the actual closing double quote
        if (ch == '"')
        {
            closed = 1;
            break;
        }
    }

    // Null-terminate the buffer
    buff[index] = '\0';

    // Check for file reading errors
    if (ferror(fp))
    {
        fprintf(stderr, "Error reading source file\n");
        return 0;
    }

    // Check for an unterminated string
    if (!closed)
    {
        fprintf(stderr, "Error: Unterminated string literal\n");
        return 0;
    }

    // Report oversized token
    if (overflow)
    {
        fprintf(stderr, "Error: Token exceeds maximum buffer size\n");
        return 0;
    }

    return 1;
}

int extract_character(FILE *fp, int first_char, char buff[], size_t capacity)
{
    size_t index = 0;
    int ch;
    int overflow = 0;
    int escaped = 0;
    int closed = 0;

    // Validate buffer capacity
    if (capacity < 4)
    {
        fprintf(stderr, "Insufficient buffer size\n");
        return 0;
    }

    // Validate the opening single quote
    if (first_char != '\'')
    {
        fprintf(stderr, "Invalid character delimiter\n");
        return 0;
    }

    // Store the opening single quote
    buff[index++] = first_char;

    // Extract character literal
    while ((ch = fgetc(fp)) != EOF)
    {
        // Detect an invalid newline
        if (ch == '\n' && !escaped)
        {
            break;
        }

        if (ch == 0)
        {
            fprintf(stderr, "Unexpected NUL in literal\n");
            return 0;
        }

        // Store character safely
        if (index < capacity - 1)
        {
            buff[index++] = ch;
        }
        else
        {
            overflow = 1;
        }

        // Handle escaped characters
        if (escaped)
        {
            escaped = 0;
            continue;
        }

        // Detect the beginning of an escape sequence
        if (ch == '\\')
        {
            escaped = 1;
            continue;
        }

        // Detect the closing single quote
        if (ch == '\'')
        {
            closed = 1;
            break;
        }
    }

    // Null-terminate the buffer
    buff[index] = '\0';

    // Check for file reading errors
    if (ferror(fp))
    {
        fprintf(stderr, "Error reading source file\n");
        return 0;
    }

    // Check for an unterminated character literal
    if (!closed)
    {
        fprintf(stderr, "Error: Unterminated character literal\n");
        return 0;
    }

    // Report oversized token
    if (overflow)
    {
        fprintf(stderr, "Error: Token exceeds maximum buffer size\n");
        return 0;
    }

    return 1;
}

int extract_operator(FILE *fp, int first_char, char buff[], size_t capacity)
{
    size_t index = 0;
    int ch;

    // Validate buffer capacity
    if (capacity < 4)
    {
        fprintf(stderr, "Insufficient buffer size\n");
        return 0;
    }

    // Validate the first operator character
    if (!is_operator(first_char))
    {
        fprintf(stderr, "Invalid operator character\n");
        return 0;
    }

    // Store the first character
    buff[index++] = first_char;

    // Read the next character (lookahead)
    ch = fgetc(fp);

    switch (first_char)
    {
    case '+':
    case '&':
    case '|':
        if (ch == first_char || ch == '=')
        {
            buff[index++] = ch;
            ch = EOF;
        }
        break;

    case '-':
        if (ch == '-' || ch == '=' || ch == '>')
        {
            buff[index++] = ch;
            ch = EOF;
        }
        break;

    case '*':
    case '/':
    case '%':
    case '=':
    case '!':
    case '^':
        if (ch == '=')
        {
            buff[index++] = ch;
            ch = EOF;
        }
        break;

    case '<':
    case '>':
        if (ch == '=')
        {
            buff[index++] = ch;
            ch = EOF;
        }
        else if (ch == first_char)
        {
            buff[index++] = ch;

            // Additional lookahead for <<= and >>=
            ch = fgetc(fp);

            if (ch == '=')
            {
                buff[index++] = ch;
                ch = EOF;
            }
        }
        break;

    default:
        // Single-character operators: ~, ?, :, .
        break;
    }

    // Null-terminate the operator
    buff[index] = '\0';

    // Check for file reading errors
    if (ferror(fp))
    {
        fprintf(stderr, "Error reading source file\n");
        return 0;
    }

    // Push back any unused lookahead character
    if (ch != EOF)
    {
        if (ungetc(ch, fp) == EOF)
        {
            fprintf(stderr, "Failed to push back character\n");
            return 0;
        }
    }

    return 1;
}
