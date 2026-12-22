#include "main.h"

int main(int argc, char *argv[])
{
    SH *sh = malloc(sizeof(SH));
    if (sh == NULL)
    {
        fprintf(stderr, "Error initialising memory\n");
        return FAILURE;
    }
    *sh = (SH){0};
    sh->line_number = 1;
    int status = FAILURE;
    if (validate_arg(argc, argv, sh) == SUCCESS &&
        validate_extention(argv, sh) == SUCCESS)
    {
        display_usage(*sh);
        if (file_open(sh) == SUCCESS &&
            copy_template("./template/header.html", sh) == SUCCESS &&
            convert_to_html(sh) == SUCCESS &&
            copy_template("./template/footer.html", sh) == SUCCESS)
            status = SUCCESS;
    }

    if (sh->fp_source && fclose(sh->fp_source) == EOF)
    {
        fprintf(stderr, "Error closing source file\n");
        status = FAILURE;
    }
    if (sh->fp_dest && fclose(sh->fp_dest) == EOF)
    {
        fprintf(stderr, "Error closing destination file\n");
        status = FAILURE;
    }
    free(sh);
    return status;
}
