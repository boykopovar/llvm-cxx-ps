# llvm-cxx-ps

C++20 standard library for PS5, Windows and Linux with [AnyPS5](https://github.com/boykopovar/AnyPS5/tree/4cffbeaac33ad978a3fef26829c473a40d9e4ad5/core/libs/prx). Based on [LLVM libc++](https://github.com/llvm/llvm-project/tree/llvmorg-20.1.0/libcxx).

[Build instructions](libcxx/platform/anyps5/README.md) · [Releases](https://github.com/boykopovar/llvm-cxx-ps/releases)

## Supported C++20 facilities

`std::array`, `std::vector`, `std::string`, `std::string_view`, `std::unordered_map`, `std::optional`, `std::variant`, `std::any`, `std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`, `std::thread`, `std::jthread`, `std::mutex`, `std::condition_variable`, `std::ostringstream`, `std::osyncstream`, `std::chrono::file_clock`.

## Runtime

Applications link `libanycxx.a` statically. On PS5, C runtime calls use `libSceLibcInternal`. Threads, clocks and kernel calls use `libkernel`. On Windows and Linux, AnyPS5 provides `libc.prx` and `libkernel.prx`.

## Limits

Filesystem support is partial. Execution policies run sequentially. Only the C locale is available. With GCC on Windows, AnyPS5 v0.1.6 can lose the active exception during `noexcept` termination.

## License

This project is licensed under the [Apache License 2.0 with LLVM Exceptions](LICENSE.TXT).
