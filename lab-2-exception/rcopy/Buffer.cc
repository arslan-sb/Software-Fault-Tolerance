#include "Buffer.h"
#include "Exception.h"
#include <cstdlib>

// TODO: add implementation of class Buffer
Buffer::Buffer(int size) {
    try
    {
        if(size <= 0) {
            throw Exception(Exception::INVALID_BUFFER_SIZE, "Invalid Buffer size");
        }

        buffer = static_cast<char *>(std::malloc(size));
        if(buffer == NULL) {
            throw Exception(Exception::MEMORY_ALLOCATION_FAILED, "Memory Allocation Failed");
        }
    }
    catch(Exception e)
    {
        e.printErrorDetails();
        throw e;
    }
}


void Buffer::reverse(int size) {
    char temp;
    int left = 0, right = size - 1, i;

    while(left < right)
    {
        temp = buffer[right];
        buffer[right] = buffer[left];
        buffer[left] = temp;
        ++left;
        --right;
    }


}

Buffer::~Buffer() {
    free(buffer);
    buffer = NULL;
}