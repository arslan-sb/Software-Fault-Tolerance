#define BUFFER_SIZE 4000
#include <stdio.h>
#include <stdlib.h>

int main(const int argc, const char **argv)
{
    // need exactly two files to compare
    if (argc != 3)
    {
        printf("Usage: %s <file1> <file2>\n", argv[0]);
        return 1;
    }

    // open both files in binary mode
    FILE *file1 = fopen(argv[1], "rb");
    FILE *file2 = fopen(argv[2], "rb");

    if (file1 == NULL || file2 == NULL)
    {
        printf("Error opening files.\n");
        return 1;
    }

    // get both sizes
    fseek(file1, 0, SEEK_END);
    long size1 = ftell(file1);
    fseek(file2, 0, SEEK_END);
    long size2 = ftell(file2);

    // different sizes can't be reversed copies
    if (size1 != size2)
    {
        printf("Files differ in size: %ld vs %ld bytes.\n", size1, size2);
        fclose(file1);
        fclose(file2);
        return 1;
    }

    char *buffer1 = malloc(BUFFER_SIZE);
    char *buffer2 = malloc(BUFFER_SIZE);

    if (buffer1 == NULL || buffer2 == NULL)
    {
        printf("Memory allocation failed.\n");
        free(buffer1);
        free(buffer2);
        fclose(file1);
        fclose(file2);
        return 1;
    }

    int result = 0;              // 0 = reversed equal, 1 = different
    long remainingBytes = size2; // file2 is read from the back
    fseek(file1, 0, SEEK_SET);   // file1 is read from the front

    while (remainingBytes > 0 && result == 0)
    {
        // full chunk and whatever is left
        long bytesToRead = (remainingBytes < BUFFER_SIZE) ? remainingBytes : BUFFER_SIZE;

        // next chunk of file1 (just keeps going forward)
        long read1 = fread(buffer1, 1, bytesToRead, file1);

        // matching chunk at the back of file2
        fseek(file2, remainingBytes - bytesToRead, SEEK_SET);
        long read2 = fread(buffer2, 1, bytesToRead, file2);

        if (read1 != bytesToRead || read2 != bytesToRead)
        {
            printf("Error reading files.\n");
            result = 1;
            break;
        }

        // first byte of file1 chunk should match last byte of file2 chunk and so on
        for (long i = 0; i < bytesToRead; i++)
        {
            if (buffer1[i] != buffer2[bytesToRead - 1 - i])
            {
                printf("Files are not reversed equal, first difference at byte %ld.\n",
                       size1 - remainingBytes + i);
                result = 1;
                break;
            }
        }

        remainingBytes -= bytesToRead;
    }

    // cleanup
    free(buffer1);
    free(buffer2);
    fclose(file1);
    fclose(file2);

    return result;
}