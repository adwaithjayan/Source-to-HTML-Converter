#include "main.h"

int convert_to_html(SH *sh)
{
    int ch;
    char buff[1024];

    sh->line_number = 1;
    sh->at_line_start = 1;
    sh->active_class = NULL;

    while ((ch = fgetc(sh->fp_source)) != EOF)
    {
        if (isalpha(ch) || ch == '_')
        {
            if (!extract_word(sh->fp_source, ch, buff, sizeof(buff)))
            {
                return FAILURE;
            }

            if (is_keyword(buff))
            {
                write_token(buff, "keyword", sh);
            }
            else
            {
                int result = is_function(sh->fp_source);
                if (result < 0)
                    return FAILURE;
                write_token(buff, result ? "function" : "identifier", sh);
            }
        }
        else if (isdigit(ch))
        {
            if (!extract_number(sh->fp_source, ch, buff, sizeof(buff)))
            {
                return FAILURE;
            }

            write_token(buff, "number", sh);
        }
        else if (ch == '.')
        {
            int next = fgetc(sh->fp_source);

            if (next != EOF)
            {
                if (ungetc(next, sh->fp_source) == EOF)
                {
                    fprintf(stderr, "Failed to push back character\n");
                    return FAILURE;
                }
            }

            if (isdigit(next))
            {
                if (!extract_number(sh->fp_source, ch, buff, sizeof(buff)))
                {
                    return FAILURE;
                }

                write_token(buff, "number", sh);
            }
            else
            {
                buff[0] = ch;
                buff[1] = '\0';

                write_token(buff, "operator", sh);
            }
        }
        else if (ch == '"')
        {
            if (!extract_string(sh->fp_source, ch, buff, sizeof(buff)))
            {
                return FAILURE;
            }

            write_token(buff, "string", sh);
        }
        else if (ch == '\'')
        {
            if (!extract_character(sh->fp_source, ch, buff, sizeof(buff)))
            {
                return FAILURE;
            }

            write_token(buff, "character", sh);
        }
        else if (ch == '/')
        {
            int next = fgetc(sh->fp_source);

            if (next == '/')
            {
                write_single_line_comment(sh);
            }
            else if (next == '*')
            {
                if (write_multi_line_comment(sh) == FAILURE)
                    return FAILURE;
            }
            else
            {
                if (next != EOF)
                {
                    if (ungetc(next, sh->fp_source) == EOF)
                    {
                        fprintf(stderr, "Failed to push back character\n");
                        return FAILURE;
                    }
                }

                if (!extract_operator(sh->fp_source, ch, buff, sizeof(buff)))
                {
                    return FAILURE;
                }

                write_token(buff, "operator", sh);
            }
        }
        else if (ch == '#')
        {
            write_preprocessor(sh);
        }
        else if (is_operator(ch))
        {
            if (!extract_operator(sh->fp_source, ch, buff, sizeof(buff)))
            {
                return FAILURE;
            }

            write_token(buff, "operator", sh);
        }
        else if (is_special_symbol(ch))
        {
            buff[0] = ch;
            buff[1] = '\0';

            write_token(buff, "symbol", sh);
        }
        else
        {
            if (ch == 0)
            {
                fprintf(stderr, "Unexpected NUL in source\n");
                return FAILURE;
            }
            write_escaped_char(ch, sh);
        }
    }

    if (ferror(sh->fp_source))
    {
        fprintf(stderr, "Error reading source file\n");
        return FAILURE;
    }

    if (ferror(sh->fp_dest))
    {
        fprintf(stderr, "Error writing destination file\n");
        return FAILURE;
    }
    return SUCCESS;
}
