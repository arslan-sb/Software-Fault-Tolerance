#include "File.h"
#include "Buffer.h"
#include "Exception.h"
#include <sys/stat.h>
#include <climits>
#include <iostream>
#define BUFFER_SIZE 4096

using namespace std;

// checks if both paths are really the same file on disk
// (strcmp misses things like "a" vs "./a" or a link to the same file)
static bool sameFile(const char *a, const char *b) {
    struct stat sa, sb;
    if (stat(a, &sa) != 0 || stat(b, &sb) != 0)
        return false; // if one doesn't exist they can't be the same file
    return sa.st_dev == sb.st_dev && sa.st_ino == sb.st_ino;
}

int main(const int argc, const char **argv) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <source> <destination>\n";
        return 1;
    }

    try {
        // opening the destination with "w" would empty the source before we read it
        if (sameFile(argv[1], argv[2]))
            throw Exception(Exception::SAME_FILE_NAME, "Source and destination are the same file");

        // input first, so a missing source doesn't leave an empty output file behind
        File input(argv[1], "r");
        long remaining = input.size();
        if (remaining > INT_MAX) // seek() only takes an int
            throw Exception(Exception::INVALID_ARGUMENT, "Source file is too big");

        Buffer buffer(BUFFER_SIZE);
        File output(argv[2], "w");

        // walk backwards through the source one chunk at a time
        while (remaining > 0) {
            int chunk = remaining < BUFFER_SIZE ? remaining : BUFFER_SIZE;
            input.seek(remaining - chunk);
            int readSize = input.read(buffer, chunk);
            if (readSize != chunk)
                throw Exception(Exception::FILE_READ_FAILED, "Source file changed while copying");

            buffer.reverse(readSize);
            output.write(buffer, readSize);
            remaining -= readSize;
        }

        // close explicitly so a failing flush (e.g. disk full) is reported
        output.close();
        input.close();
    } catch (Exception &e) {
        cerr << "Error: " << e.getMessage() << " (code: " << e.getErrno() << ")\n";
        return 1;
    } catch (...) {
        cerr << "Error: unknown problem\n";
        return 1;
    }

    return 0;
}