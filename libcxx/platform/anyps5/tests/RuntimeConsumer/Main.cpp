#include "ContainerChecks.hpp"
#include "ThreadChecks.hpp"
#include "prx/libkernel/include/Api.hpp"
#include <exception>
#include <filesystem>
#include <string>

void RunMutexChecks();
void RunCApiChecks();

int main() {
    try {
        const std::string name = "test-\xE2\x82\xAC-\xF0\x9F\x8E\xAE.txt";
        const std::filesystem::path path(name);
        if (path.string() != name || path.wstring() != L"test-\u20ac-\U0001f3ae.txt") return 3;
        RunContainerChecks(0x12345678);
        RunMutexChecks();
        RunThreadChecks();
        RunCApiChecks();
        sceKernelDebugOutText(0, "Runtime integration checks passed");
        return 0;
    } catch (const std::exception& error) {
        sceKernelDebugOutText(0, error.what());
        return 1;
    } catch (...) {
        sceKernelDebugOutText(0, "Unexpected exception in runtime checks");
        return 2;
    }
}
