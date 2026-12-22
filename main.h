#ifndef MAIN_H
#define MAIN_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define FAILURE 1
#define SUCCESS 0

typedef struct
{
    char *source_file;
    char *dest_file;
    FILE *fp_source;
    FILE *fp_dest;
    char line;
    unsigned int line_number;
    int at_line_start;
    const char *active_class;
} SH;

int validate_arg(int argc, char *argv[], SH *sh);
int validate_extention(char *argv[], SH *sh);
void display_usage(SH sh);
int file_open(SH *sh);
int copy_template(const char *filename, SH *sh);
int convert_to_html(SH *sh);
void write_escaped_char(int ch, SH *fp);
int is_keyword(const char buff[]);
int extract_word(FILE *fp, int first_char, char buff[], size_t capacity);
void write_token(const char *token, const char *class_name, SH *sh);
int extract_number(FILE *fp, int first_char, char buff[], size_t capacity);
int extract_character(FILE *fp, int first_char, char buff[], size_t capacity);
int extract_string(FILE *fp, int first_char, char buff[], size_t capacity);
void write_single_line_comment(SH *sh);
int write_multi_line_comment(SH *sh);
void write_preprocessor(SH *sh);
int extract_operator(FILE *fp, int first_char, char buff[], size_t capacity);
int is_operator(int ch);
int is_special_symbol(int ch);
int is_function(FILE *fp);
void write_line_number(SH *sh);

#endif
