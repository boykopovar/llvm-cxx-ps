#include <cstdio>
#include <stdexcept>

extern "C" {
FILE* tmpfile() { throw std::runtime_error("tmpfile is not provided by guest libc"); }
char* tmpnam(char*) { throw std::runtime_error("tmpnam is not provided by guest libc"); }
}
