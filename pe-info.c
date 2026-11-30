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

    unsigned char buffer[16];
    size_t bytes_read;

    size_t offset = 0;
    while ((bytes_read = fread(buffer, 1, 16, file)) != 0)
    {
        printf("%08zx: ", offset);

        for (size_t i = 0; i < 16; i++)
        {
            if (i < bytes_read)
            {
                printf("%02x", buffer[i]);
            }
            else
            {
                printf("  ");
            }

            if (i % 2 == 1 && i != 15)
            {
                printf(" ");
            }
        }
        offset += bytes_read;

        printf("  ");

        for (size_t i = 0; i < bytes_read; i++)
        {
            if (buffer[i] >= 0x20 && buffer[i] <= 0x7e)
            {
                printf("%c", buffer[i]);
            }
            else
            {
                printf(".");
            }
        }

        printf("\n");
    }

    int status = EXIT_SUCCESS;

    if (ferror(file))
    {
        fprintf(stderr, "I/O error when reading\n");
        status = EXIT_FAILURE;
    }

    fclose(file);
    return status;
}
