#define BUFFER_SIZE 4000
#include <iostream>
#include <fstream>
#include <new>      // for std::bad_alloc
#include <algorithm>  // for std::reverse


int main(const int argc, const char **argv) {

      if (argc != 3)
    {
        // If there are not enough arguments, print usage message and exit
        std::cerr << "Usage: " << argv[0] << " <source_file> <destination_file>" << std::endl;
        return 1;
    }

    //Opening both source and destination files in binary mode
    std::ifstream sourceFile(argv[1], std::ios::binary);
    std::ofstream destinationFile(argv[2], std::ios::binary);

    if (!sourceFile.is_open() || !destinationFile.is_open())
    {
        std::cerr << "Error opening files." << std::endl;
        return 1;
    }

    sourceFile.seekg(0, std::ios::end);          // moving the file pointer to the end of the source file
    long remainingBytes = sourceFile.tellg(); // getting the size of the source file   

    char *buffer;
    
    try {
        buffer = new char[BUFFER_SIZE]; // allocating memory for buffer
    } catch (const std::bad_alloc& e) {
        std::cerr << "Memory allocation failed: " << e.what() << std::endl;
        sourceFile.close();
        destinationFile.close();
        return 1;
    }

    while (remainingBytes > 0)
    {
        long bytesToRead = (remainingBytes < BUFFER_SIZE) ? remainingBytes : BUFFER_SIZE;
        sourceFile.seekg(remainingBytes - bytesToRead, std::ios::beg); // moving the file pointer to the position from where we want to read
        sourceFile.read(buffer, bytesToRead);
        if (!sourceFile)
        {
            std::cerr << "Error reading from source file." << std::endl;
            break;
        }

        // Once Read, here we will reverse content in memory and then write to destination file
        std::reverse(buffer, buffer + bytesToRead);

       //writing the reversed content to the destination file
        destinationFile.write(buffer, bytesToRead);
        remainingBytes -= bytesToRead; // Update remainingBytes after writing
    }

    // Clean up the allocated buffer
    delete[] buffer;

    //Close the files
    sourceFile.close();
    destinationFile.close();


    return 0;
}