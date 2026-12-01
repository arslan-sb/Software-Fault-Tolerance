#ifndef __FILE_H__
#define __FILE_H__

#include "Buffer.h"
#include <cstdlib>
#include "Exception.h"
#include <iostream>

class File {
    // TODO: add public and private members
  public:
    // Note: opening the same file twice for writing ("w")
    // at the same time is forbidden
    File(const char *name, const char *mode);
    int read(Buffer &buffer, int size);
    void write(Buffer &buffer, int size);
    void seek(int pos);
    bool endOfFile();
    void seekEnd();
    ~File();
    void close();
    long size();

    private:
    FILE* f;
    const char *mode;
};

#endif
