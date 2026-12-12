#include "Runtime/Kernel.hpp"
#include <atomic>
#include <cerrno>
#include <csignal>
#include <cstdlib>

namespace {
using Handler = void (*)(int);
using GuestHandler = void (ANYLIBCXX_KERNEL_ABI *)(int);
static_assert(std::atomic<Handler>::is_always_lock_free);

extern "C" GuestHandler ANYLIBCXX_KERNEL_ABI signal_nid_postfix(int number, GuestHandler handler);
extern "C" int ANYLIBCXX_KERNEL_ABI raise_nid_postfix(int number);
extern "C" int ANYLIBCXX_KERNEL_ABI system_nid_postfix(const char* command);

constexpr int guestNumber(int number) {
    return number == SIGABRT ? SIGABRT_COMPAT : number;
}

template<int Number>
std::atomic<Handler> callback{nullptr};

template<int Number>
void ANYLIBCXX_KERNEL_ABI dispatch(int) {
    callback<Number>.load(std::memory_order_acquire)(Number);
}

template<int Number>
Handler install(Handler handler) {
    const bool custom = handler != SIG_DFL && handler != SIG_IGN;
    const auto previous = custom ? callback<Number>.exchange(handler) : callback<Number>.load();
    const auto result = signal_nid_postfix(guestNumber(Number), custom ? dispatch<Number> : reinterpret_cast<GuestHandler>(handler));
    if (result == dispatch<Number>) return previous;
    if (custom && result == reinterpret_cast<GuestHandler>(SIG_ERR)) callback<Number>.store(previous);
    return reinterpret_cast<Handler>(result);
}
}

extern "C" Handler signal(int number, Handler handler) {
    if (handler != SIG_ERR) {
        switch (number) {
            case SIGABRT: return install<SIGABRT>(handler);
            case SIGFPE: return install<SIGFPE>(handler);
            case SIGILL: return install<SIGILL>(handler);
            case SIGINT: return install<SIGINT>(handler);
            case SIGSEGV: return install<SIGSEGV>(handler);
            case SIGTERM: return install<SIGTERM>(handler);
        }
    }
    errno = EINVAL;
    return SIG_ERR;
}

extern "C" int raise(int number) {
    return raise_nid_postfix(guestNumber(number));
}

extern "C" int system(const char* command) {
    return system_nid_postfix(command);
}
