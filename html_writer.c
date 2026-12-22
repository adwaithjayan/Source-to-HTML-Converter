#include "main.h"

void write_line_number(SH *sh)
{
    if (sh->line)
        fprintf(sh->fp_dest, "<span class=\"line-number\">%u</span>", sh->line_number);
}

static void begin_token(SH *sh, const char *class_name)
{
    sh->active_class = class_name;
}

static void end_token(SH *sh)
{
    if (sh->active_class && !sh->at_line_start)
        fputs("</span>", sh->fp_dest);
    sh->active_class = NULL;
}

void write_escaped_char(int ch, SH *sh)
{
    if (sh->at_line_start)
    {
        write_line_number(sh);
        sh->at_line_start = 0;
        if (sh->active_class)
            fprintf(sh->fp_dest, "<span class=\"%s\">", sh->active_class);
    }
    switch (ch)
    {
    case '<':
        fputs("&lt;", sh->fp_dest);
        break;
    case '>':
        fputs("&gt;", sh->fp_dest);
        break;
    case '&':
        fputs("&amp;", sh->fp_dest);
        break;
    case '"':
        fputs("&quot;", sh->fp_dest);
        break;
    case '\'':
        fputs("&#39;", sh->fp_dest);
        break;
    case '\n':
        if (sh->active_class)
            fputs("</span>", sh->fp_dest);
        fputc('\n', sh->fp_dest);
        sh->line_number++;
        sh->at_line_start = 1;
        break;
    default:
        fputc(ch, sh->fp_dest);
        break;
    }
}

void write_token(const char *token, const char *class_name, SH *sh)
{
    begin_token(sh, class_name);
    if (!sh->at_line_start)
        fprintf(sh->fp_dest, "<span class=\"%s\">", class_name);
    while (*token)
        write_escaped_char((unsigned char)*token++, sh);
    end_token(sh);
}

static void begin_stream(SH *sh, const char *class_name, const char *prefix)
{
    begin_token(sh, class_name);
    if (!sh->at_line_start)
        fprintf(sh->fp_dest, "<span class=\"%s\">", class_name);
    while (*prefix)
        write_escaped_char(*prefix++, sh);
}

static void write_logical_line(SH *sh, const char *class_name, const char *prefix)
{
    int ch, prev = 0;
    begin_stream(sh, class_name, prefix);
    while ((ch = fgetc(sh->fp_source)) != EOF)
    {
        if (ch == '\n' && prev != '\\')
            break;
        write_escaped_char(ch, sh);
        prev = ch;
    }
    end_token(sh);
    if (ch == '\n')
        write_escaped_char(ch, sh);
}

void write_single_line_comment(SH *sh)
{
    write_logical_line(sh, "comment", "//");
}

void write_preprocessor(SH *sh)
{
    write_logical_line(sh, "preprocessor", "#");
}

int write_multi_line_comment(SH *sh)
{
    int ch, prev = 0;
    begin_stream(sh, "comment", "/*");
    while ((ch = fgetc(sh->fp_source)) != EOF)
    {
        write_escaped_char(ch, sh);
        if (prev == '*' && ch == '/')
        {
            end_token(sh);
            return SUCCESS;
        }
        prev = ch;
    }
    end_token(sh);
    fprintf(stderr, "Unterminated comment or source read error\n");
    return FAILURE;
}
