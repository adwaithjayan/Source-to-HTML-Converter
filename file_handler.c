#include "main.h"

int validate_arg(int argc, char *argv[], SH *sh)
{
    if (argc < 2 || argc > 4)
    {
        fprintf(stderr, "Invalid number of arguments\n");
        fprintf(stderr, "./source_to_html <filename.c> <optional.html>\n");
        fprintf(stderr, "Use -n for line numbers\n");

        return FAILURE;
    }

    sh->source_file = argv[1];
    sh->dest_file = "output.html";
    sh->line = 0;

    if (argc == 3)
    {
        if (strcmp(argv[2], "-n") == 0)
        {
            sh->line = 1;
        }
        else
        {
            sh->dest_file = argv[2];
        }
    }
    else if (argc == 4)
    {
        if (strcmp(argv[3], "-n") != 0)
        {
            fprintf(stderr, "Invalid argument\n");
            return FAILURE;
        }

        sh->dest_file = argv[2];
        sh->line = 1;
    }

    return SUCCESS;
}

int validate_extention(char *argv[], SH *sh)
{
    (void)argv;

    if (strlen(sh->source_file) < 2 ||
        strcmp(sh->source_file + strlen(sh->source_file) - 2, ".c") != 0)
    {
        fprintf(stderr, "ERROR: Expected a .c file.\n");
        return FAILURE;
    }

    if (strlen(sh->dest_file) < 5 ||
        strcmp(sh->dest_file + strlen(sh->dest_file) - 5, ".html") != 0)
    {
        fprintf(stderr, "ERROR: Expected a .html file.\n");
        return FAILURE;
    }

    return SUCCESS;
}

void display_usage(SH sh)
{
    printf("Argument validation successful\n");
    printf("Source file  : %s\n", sh.source_file);
    printf("Output file  : %s\n", sh.dest_file);
    printf("Line numbers : %s\n", sh.line ? "Enabled" : "Disabled");
}

int file_open(SH *sh)
{
    sh->fp_source = fopen(sh->source_file, "r");

    if (sh->fp_source == NULL)
    {
        fprintf(stderr, "Fail to open .c file\n");
        return FAILURE;
    }

    sh->fp_dest = fopen(sh->dest_file, "w");

    if (sh->fp_dest == NULL)
    {
        fprintf(stderr, "Fail to open .html file\n");
        fclose(sh->fp_source);
        sh->fp_source = NULL;
        return FAILURE;
    }

    return SUCCESS;
}

int copy_template(const char *filename, SH *sh)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        fprintf(stderr, "Unable to open the template file\n");
        return FAILURE;
    }

    char buffer[1024];
    size_t byte_read;

    while ((byte_read = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        if (fwrite(buffer, 1, byte_read, sh->fp_dest) != byte_read)
        {
            fprintf(stderr, "Error writing template data\n");
            fclose(fp);
            return FAILURE;
        }
    }

    if (ferror(fp))
    {
        fprintf(stderr, "Error reading template file\n");
        fclose(fp);
        return FAILURE;
    }

    if (fclose(fp) == EOF)
    {
        fprintf(stderr, "Error closing template file\n");
        return FAILURE;
    }

    return SUCCESS;
}
