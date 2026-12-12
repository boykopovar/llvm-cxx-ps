# llvm-cxx-ps

C++20 standard library for PS5, Windows and Linux with [AnyPS5](https://github.com/boykopovar/AnyPS5/tree/4cffbeaac33ad978a3fef26829c473a40d9e4ad5/core/libs/prx). Based on [LLVM libc++](https://github.com/llvm/llvm-project/tree/llvmorg-20.1.0/libcxx).

Applications can be compiled with Clang 18+ or GCC 14+ (MinGW-w64 on Windows).

[Build instructions](libcxx/platform/anyps5/README.md) · [Releases](https://github.com/boykopovar/llvm-cxx-ps/releases)

## C++20 library

Names are relative to `std::`. Stream types include their wide-character counterparts.

| Headers | Facilities |
| --- | --- |
| `<array>`, `<vector>`, `<deque>`, `<forward_list>`, `<list>`, `<span>` | `array`, `vector`, `deque`, `forward_list`, `list`, `span` |
| `<map>`, `<set>`, `<unordered_map>`, `<unordered_set>` | `map`, `multimap`, `set`, `multiset`, `unordered_map`, `unordered_multimap`, `unordered_set`, `unordered_multiset` |
| `<queue>`, `<stack>` | `queue`, `priority_queue`, `stack` |
| `<string>`, `<string_view>` | `string`, `wstring`, `u8string`, `u16string`, `u32string`, `string_view`, `wstring_view`, `u8string_view`, `u16string_view`, `u32string_view` |
| `<regex>` | `regex`, `wregex`, `sub_match`, `match_results`, `cmatch`, `smatch`, `wcmatch`, `wsmatch`, `regex_iterator`, `regex_token_iterator`, `regex_match`, `regex_search`, `regex_replace` |
| `<utility>`, `<tuple>`, `<optional>`, `<variant>`, `<any>`, `<initializer_list>` | `pair`, `tuple`, `optional`, `variant`, `monostate`, `any`, `initializer_list`, `move`, `forward`, `exchange`, `swap`, `apply`, `visit` |
| `<functional>` | `function`, `reference_wrapper`, `hash`, `invoke`, `bind`, `bind_front`, `mem_fn`, `not_fn`, `identity` |
| `<memory>`, `<new>`, `<scoped_allocator>` | `unique_ptr`, `shared_ptr`, `weak_ptr`, `enable_shared_from_this`, `make_unique`, `make_shared`, `allocate_shared`, `allocator`, `allocator_traits`, `pointer_traits`, `scoped_allocator_adaptor`, `align`, `construct_at`, `destroy_at` |
| `<memory_resource>` | `pmr::memory_resource`, `pmr::polymorphic_allocator`, `pmr::monotonic_buffer_resource`, `pmr::synchronized_pool_resource`, `pmr::unsynchronized_pool_resource` |
| `<algorithm>`, `<iterator>`, `<ranges>` | Sequential algorithms, iterator adaptors, sentinels, `ranges` algorithms and `views` |
| `<execution>` | `execution::seq`, `execution::unseq`, `execution::par`, `execution::par_unseq` |
| `<concepts>`, `<type_traits>`, `<compare>` | C++20 concepts, type traits, type transformations and three-way comparison |
| `<typeinfo>`, `<typeindex>`, `<source_location>` | `type_info`, `type_index`, `source_location` |
| `<coroutine>` | `coroutine_handle`, `coroutine_traits`, `suspend_always`, `suspend_never` |
| `<exception>`, `<stdexcept>`, `<system_error>` | `exception`, `exception_ptr`, `nested_exception`, `logic_error`, `runtime_error`, `system_error`, `error_code`, `error_condition`, `error_category`, `errc` |
| `<bit>`, `<bitset>`, `<limits>` | `bitset`, `endian`, `bit_cast`, `bit_ceil`, `bit_floor`, `bit_width`, `has_single_bit`, `popcount`, `rotl`, `rotr`, `countl_zero`, `countl_one`, `countr_zero`, `countr_one`, `numeric_limits` |
| `<numeric>`, `<numbers>`, `<ratio>`, `<complex>`, `<valarray>` | `accumulate`, `reduce`, `transform_reduce`, `inner_product`, `partial_sum`, `adjacent_difference`, `inclusive_scan`, `exclusive_scan`, `transform_inclusive_scan`, `transform_exclusive_scan`, `iota`, `gcd`, `lcm`, `midpoint`, `numbers`, `ratio`, `complex`, `valarray`, `slice`, `gslice` |
| `<random>` | `random_device`, `linear_congruential_engine`, `mersenne_twister_engine`, `subtract_with_carry_engine`, `discard_block_engine`, `independent_bits_engine`, `shuffle_order_engine`, `seed_seq`, `generate_canonical`, random distributions |
| `<chrono>` | `chrono::duration`, `chrono::time_point`, `chrono::system_clock`, `chrono::steady_clock`, `chrono::high_resolution_clock`, `chrono::file_clock`, `chrono::hh_mm_ss`, `chrono::day`, `chrono::month`, `chrono::year`, `chrono::weekday`, `chrono::year_month_day` |
| `<thread>`, `<stop_token>` | `thread`, `jthread`, `this_thread`, `stop_source`, `stop_token`, `stop_callback` |
| `<mutex>`, `<shared_mutex>` | `mutex`, `timed_mutex`, `recursive_mutex`, `recursive_timed_mutex`, `shared_mutex`, `shared_timed_mutex`, `lock_guard`, `unique_lock`, `shared_lock`, `scoped_lock`, `once_flag`, `call_once`, `lock`, `try_lock` |
| `<atomic>`, `<condition_variable>`, `<semaphore>`, `<latch>`, `<barrier>` | `atomic`, `atomic_ref`, `atomic_flag`, `condition_variable`, `condition_variable_any`, `counting_semaphore`, `binary_semaphore`, `latch`, `barrier` |
| `<future>` | `future`, `shared_future`, `promise`, `packaged_task`, `async`, `launch`, `future_error`, `future_status` |
| `<charconv>`, `<format>` | `to_chars`, `from_chars`, `format`, `format_to`, `format_to_n`, `formatted_size`, `vformat`, `vformat_to`, `formatter`, `format_error` |
| `<ios>`, `<iosfwd>`, `<iostream>`, `<istream>`, `<ostream>`, `<streambuf>`, `<iomanip>` | `ios_base`, `ios`, `streambuf`, `istream`, `ostream`, `iostream`, `cin`, `cout`, `cerr`, `clog`, `wcin`, `wcout`, `wcerr`, `wclog` |
| `<sstream>`, `<fstream>`, `<syncstream>` | `stringbuf`, `istringstream`, `ostringstream`, `stringstream`, `filebuf`, `ifstream`, `ofstream`, `fstream`, `syncbuf`, `osyncstream` |
| `<locale>` | `locale`, `ctype`, `codecvt`, `collate`, `num_get`, `num_put`, `numpunct`, `money_get`, `money_put`, `moneypunct`, `time_get`, `time_put` |
| `<filesystem>` | `filesystem::path`, `filesystem::directory_entry`, `filesystem::directory_iterator`, `filesystem::recursive_directory_iterator`, `filesystem::file_status`, `filesystem::file_time_type` |
| `<cassert>`, `<cerrno>`, `<csetjmp>`, `<csignal>`, `<cstdarg>`, `<cstdio>`, `<cstdlib>`, `<ctime>` | Assertions, error reporting, non-local jumps, signals, variadic arguments, file I/O, memory, process control and time |
| `<cctype>`, `<clocale>`, `<cstring>`, `<cuchar>`, `<cwchar>`, `<cwctype>` | Character classification, C strings, multibyte conversion, wide characters and the C locale |
| `<cfenv>`, `<cfloat>`, `<cinttypes>`, `<climits>`, `<cmath>`, `<cstddef>`, `<cstdint>` | Floating-point environment, arithmetic, numeric limits, sizes and fixed-width integers |
| `<version>` | Library feature-test macros |

## Runtime

Applications link `libanycxx.a` statically. On PS5, C runtime calls use `libSceLibcInternal`. Threads, clocks and kernel calls use `libkernel`. On Windows and Linux, AnyPS5 provides `libc.prx` and `libkernel.prx`.

## Limits

- Filesystem operations cover paths, directory traversal, metadata, permissions, timestamps, creation, renaming, resizing and removal. Copying, link creation, reading symlinks, space queries and temporary directory discovery are unavailable.
- Algorithms with execution policies run sequentially. LLVM 20 implements a subset of policy overloads.
- Only the C locale is available. The time zone database, zoned time and UTC clock are unavailable.
- Atomic smart pointer specializations, `from_chars` for `long double` and mathematical special functions are unavailable.
- `is_layout_compatible` and `is_pointer_interconvertible_base_of` require compiler builtins.
- `tmpfile` and `tmpnam` are unavailable. AnyPS5 does not execute shell commands through `system`.
- With GCC on Windows, AnyPS5 v0.1.6 can lose the active exception during `noexcept` termination.

## License

This project is licensed under the [Apache License 2.0 with LLVM Exceptions](LICENSE.TXT).
