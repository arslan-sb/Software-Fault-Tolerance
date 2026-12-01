// TODO: Implement all methods of class File
#include "File.h"
#include <unistd.h>
#include <sys/stat.h>
using namespace std;
File::File(const char *name, const char *mode) {
    try
    {
        f = fopen(name, mode);

        if(f == NULL) {
            throw Exception(Exception::FILE_OPEN_FAILED, "File open failed");
        }

        mode = mode;
        
    }
    catch(Exception e)
    {
        e.printErrorDetails();
        throw e;
    }
}

int File::read(Buffer &buffer, int size) {
    try
    {
        if(size <= 0) {
            throw Exception(Exception::INVALID_BUFFER_SIZE, "Invalid buffer size");
        }

        if(f == NULL) {
            throw Exception(Exception::FILE_NOT_BEEN_OPENED_YET, "File has not been opened yet");
        }

        errno = 0;
        int read = fread(buffer.buffer, 1, size, f);
        if(read != size) {
            int flag = ferror(f);

            if(errno != 0) {
                throw Exception(Exception::FILE_READ_FAILED, "File write failed");
            }

            if(flag != 0) {
                throw Exception(Exception::FERROR_FAILED, "Ferror failed");
            }
        }
        
        return read;
    }
    catch(Exception e)
    {
        e.printErrorDetails();
        throw e;
    }
}

void File::write(Buffer &buffer, int size) {
    try
    {
        if(size <= 0) {
            throw Exception(Exception::INVALID_BUFFER_SIZE, "Invalid buffer size");
        }

        if(f == NULL) {
            throw Exception(Exception::FILE_NOT_BEEN_OPENED_YET, "File has not been opened yet");
        }

        errno = 0;
        int write = fwrite(buffer.buffer, 1, size, f);
        int flag = ferror(f);

        if(errno != 0) {
            throw Exception(Exception::FILE_WRITE_FAILED, "File write failed");
        }

        if(flag != 0) {
            throw Exception(Exception::FERROR_FAILED, "Ferror failed");
        }

        if(write != size) {
            throw Exception(Exception::FILE_WRITE_FAILED, "File write failed");
        }
    }
    catch(Exception e)
    {
        e.printErrorDetails();
        throw e;
    }
}

void File::seek(int pos) {
    try
    {
        if(f == NULL) {
            throw Exception(Exception::FILE_NOT_BEEN_OPENED_YET, "File has not been opened yet");
        }

        int seek = fseek(f, pos, SEEK_SET);

        if(seek != 0) {
            throw Exception(Exception::FILE_SEEK_FAILED, "File seek failed");
        }
    }
    catch(Exception e)
    {
        e.printErrorDetails();
        throw e;
    }
}

void File::seekEnd() {
    try
    {
        if(f == NULL) {
            throw Exception(Exception::FILE_NOT_BEEN_OPENED_YET, "File has not been opened yet");
        }

        int seek = fseek(f, 0, SEEK_END);

        if(seek != 0) {
            throw Exception(Exception::FILE_SEEK_FAILED, "File seek failed");
        }
    }
    catch(Exception e)
    {
        e.printErrorDetails();
        throw e;
    }
}

void File::close() {
    try
    {
        if(f == NULL) {
            throw Exception(Exception::FILE_NOT_BEEN_OPENED_YET, "File has not been opened yet");
        }

        // after fclose the FILE* is invalid even if fclose failed,
        // so forget it first -> the destructor can't fclose it a second time
        FILE *tmp = f;
        f = NULL;

        if(fclose(tmp) != 0) {
            throw Exception(Exception::FILE_CLOSE_FAILED, "File close failed");
        }
    }
    catch(Exception &e)
    {
        e.printErrorDetails();
        throw;
    }
}

bool File::endOfFile() {
    try
    {
        if(f == NULL) {
            throw Exception(Exception::FILE_NOT_BEEN_OPENED_YET, "File has not been opened yet");
        }
        
        errno = 0;
        if(errno != 0) {
            throw Exception(Exception::FILE_ENDOFFILE_ERROR, "calling end of file caused error");
        }

        return feof(f);
    }
    catch(Exception e)
    {
        e.printErrorDetails();
        throw e;
    }
}

File::~File() {
    // RAII: close the file if nobody did it yet. never throw from here
    if(f != NULL) {
        fclose(f);
        f = NULL;
    }
}

long File::size() {
    if(f == NULL) {
        throw Exception(Exception::FILE_NOT_BEEN_OPENED_YET, "File has not been opened yet");
    }

    struct stat info;
    if(fstat(fileno(f), &info) != 0) {
        throw Exception(Exception::FILE_READ_FAILED, "Could not get file size");
    }
    return info.st_size;
}