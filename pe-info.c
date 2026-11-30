#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: ./pe-info example.exe\n");
        return EXIT_FAILURE;
    }

    FILE *file;
    file = fopen(argv[1], "rb");

    if (file == NULL)
    {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    int byte;
    while ((byte = fgetc(file)) != EOF)
    {
        printf("%02x ", byte);
    }
    printf("\n");

    int status = EXIT_SUCCESS;

    if (ferror(file))
    {
        fprintf(stderr, "I/O error when reading\n");
        status = EXIT_FAILURE;
    }

    fclose(file);
    return status;
}
