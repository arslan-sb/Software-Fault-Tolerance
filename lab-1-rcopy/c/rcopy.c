#define BUFFER_SIZE 4000
#include <stdio.h>
#include <stdlib.h>

int main(const int argc, const char **argv)
{

    if (argc != 3)
    {
        // If there are not enough arguments, print usage message and exit
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }

    int read;

    //Opening both source and destination files in binary mode
    FILE *sourceFile = fopen(argv[1], "rb");
    FILE *destinationFile = fopen(argv[2], "wb");

    if (sourceFile == NULL || destinationFile == NULL)
    {
        fprintf(stderr, "Error opening files.\n");
        return 1;
    }


    fseek(sourceFile, 0, SEEK_END);          // moving the file pointer to the end of the source file
    long remainingBytes = ftell(sourceFile); // getting the size of the source file

    char *buffer = malloc(BUFFER_SIZE); //intializing buffer
    //error handling for memory allocation failure
    if (buffer == NULL)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        fclose(sourceFile);
        fclose(destinationFile);
        return 1;
    }

    while (remainingBytes > 0)
    {
        long bytesToRead = (remainingBytes < BUFFER_SIZE) ? remainingBytes : BUFFER_SIZE;
        fseek(sourceFile, remainingBytes - bytesToRead, SEEK_SET); // moving the file pointer to the position from  where we want to read
        read = fread(buffer, 1, bytesToRead, sourceFile);
        if (read <= 0)
        {
            fprintf(stderr, "Error reading from source file.\n");
            break;
        }

        // Once Read, here we will reverse content in memory and then write to destination file

        // Reverse the chunk in place and swap the outer pair, then move both ends inward
        //Source https://www.geeksforgeeks.org/c/reverse-string-in-c/
        for (long left = 0, right = read - 1; left < right; left++, right--)
        {
            char tmp = buffer[left];
            buffer[left] = buffer[right];
            buffer[right] = tmp;
        }
        //writing the reversed content to the destination file
        fwrite(buffer, 1, read, destinationFile);
        remainingBytes -= read;
    }

    fclose(sourceFile);
    fclose(destinationFile);

    free(buffer);
    return 0;
}
