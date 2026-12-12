#include "StandardHeaders.hpp"
#include "AnyPS5.hpp"

void CheckFileStreams(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    std::ofstream output(path, std::ios::app);
    std::fstream stream(path, std::ios::in);
    std::filebuf buffer;
    buffer.open(path, std::ios::in);
}
