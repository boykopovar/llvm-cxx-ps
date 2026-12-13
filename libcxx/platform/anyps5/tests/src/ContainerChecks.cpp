#include "ContainerChecks.hpp"

#include <algorithm>
#include <cxxabi.h>
#include <iomanip>
#include <format>
#include <functional>
#include <sstream>
#include <any>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <array>
#include <cstdint>
#include <exception>
#include <memory>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

static_assert(sizeof(std::mutex) > 0);
static_assert(sizeof(std::condition_variable) > 0);
static_assert(sizeof(std::thread) > 0);
static_assert(std::is_trivially_copyable_v<std::thread::id>);
static_assert(sizeof(std::atomic<std::thread::id>) > 0);
static_assert(_LIBCPP_HAS_THREADS == 1);

namespace {

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<typename TException, typename TAction>
void expectException(TAction action) {
    bool caught = false;
    try {
        action();
    } catch (const TException& error) {
        require(error.what() != nullptr && error.what()[0] != 0, "Empty exception message");
        caught = true;
    }
    require(caught, "Expected exception was not thrown");
}

struct Lookup {
    using Value = std::shared_ptr<const unsigned>;
    std::function<Value(unsigned)> read;
    explicit Lookup(std::function<Value(unsigned)> callback) : read(std::move(callback)) {}
};

void checkFunctionCapture(unsigned seed) {
    std::weak_ptr<const unsigned> observer;
    {
        auto value = std::make_shared<const unsigned>(seed);
        observer = value;
        auto lookup = std::make_unique<Lookup>([&seed, value, entries = std::vector<Lookup::Value>(3)](unsigned index) mutable {
            if (index == seed % entries.size()) entries.at(index) = value;
            return entries.at(index);
        });
        value.reset();
        auto copy = lookup->read;
        lookup.reset();
        require(copy(seed % 3) == observer.lock() && !observer.expired(), "Copied function lost its capture");
    }
    require(observer.expired(), "Function did not release its capture");
}

struct CollisionHash {
    std::size_t operator()(unsigned int value) const noexcept { return value % 7; }
};

struct NestedGroup { std::vector<std::string> Values; };
struct NestedAttachment { std::optional<NestedGroup> Group; };
struct NestedDocument { std::optional<NestedAttachment> Attachment; };

struct ThrowingCopy {
    inline static unsigned Destroyed = 0;
    ThrowingCopy() = default;
    ThrowingCopy(const ThrowingCopy&) { throw std::runtime_error("copy failed"); }
    ~ThrowingCopy() { ++Destroyed; }
};

struct alignas(64) AlignedValue { std::array<std::uint64_t, 8> Data{}; };

struct UnwindObserver {
    bool& Destroyed;
    int& Count;
    ~UnwindObserver() {
        Count = std::uncaught_exceptions();
        Destroyed = true;
    }
};

}

void RunContainerChecks(unsigned int seed) {
    checkFunctionCapture(seed);
    const auto hash = [](unsigned value) { return static_cast<std::size_t>(value); };
    const auto equal = [](unsigned a, unsigned b) { return a == b; };
    std::unordered_set<unsigned, decltype(hash), decltype(equal)> keys;
    require(keys.insert(seed).second && keys.contains(seed), "Const hash or equality predicate failed");
    require(std::uncaught_exceptions() == 0, "Unexpected initial exception count");
    for (unsigned iteration = 0; iteration < 128; ++iteration) {
        NestedDocument original;
        if (iteration % 3 != 0) original.Attachment.emplace();
        if (iteration % 3 == 2) original.Attachment->Group.emplace(NestedGroup{{std::string(64, 'a')}});
        std::variant<std::monostate, NestedDocument, std::vector<int>> source(original);
        auto copied = source;
        auto moved = std::move(copied);
        auto& document = std::get<NestedDocument>(moved);
        require(document.Attachment.has_value() == original.Attachment.has_value(), "Nested optional engagement changed during variant copy");
        if (document.Attachment) {
            require(document.Attachment->Group.has_value() == original.Attachment->Group.has_value(), "Inner optional engagement changed during variant copy");
            if (document.Attachment->Group) {
                document.Attachment->Group->Values[0][0] = 'b';
                require(original.Attachment->Group->Values[0][0] == 'a', "Nested variant copy retained shared ownership");
            }
        }
    }
    {
        std::optional<std::optional<ThrowingCopy>> source(std::in_place, std::in_place);
        const auto destroyed = ThrowingCopy::Destroyed;
        expectException<std::runtime_error>([&] { const auto copy = source; static_cast<void>(copy); });
        require(source && *source && ThrowingCopy::Destroyed == destroyed, "Failed optional copy destroyed unconstructed storage");
    }
    expectException<std::bad_array_new_length>([] { __cxxabiv1::__cxa_throw_bad_array_new_length(); });
    require(std::format("{}:{:x}", std::numeric_limits<unsigned long long>::max(), std::numeric_limits<unsigned long long>::max()) == "18446744073709551615:ffffffffffffffff", "Unsigned integer formatting failed");
    require(std::format("{}", std::numeric_limits<long long>::min()) == "-9223372036854775808", "Signed integer formatting failed");
    expectException<std::format_error>([&] { static_cast<void>(std::vformat("{:s}", std::make_format_args(seed))); });
    expectException<std::format_error>([&] { static_cast<void>(std::vformat("{:.2d}", std::make_format_args(seed))); });
    for (const std::size_t size : {0, 1, 22, 23, 24, 63, 64, 65, 127, 128, 4096}) {
        std::string value(size, 'a');
        value.insert(value.begin(), '-');
        require(value == std::string("-") + std::string(size, 'a'), "String insertion after growth failed");
        const std::string suffix(size + 1, 'b');
        const auto joined = std::string(value) + suffix.c_str();
        require(joined.size() == value.size() + suffix.size() && joined.starts_with(value) && joined.ends_with(suffix), "String concatenation after growth failed");
        std::stringstream stream;
        stream << std::quoted(value + " \"quoted\" \\ value");
        std::string restored;
        stream >> std::quoted(restored);
        require(stream.good() && restored == value + " \"quoted\" \\ value", "Quoted string roundtrip failed");
        std::wstringstream wide;
        wide << std::wstring(size, L'a');
        std::wstring wideValue;
        wide >> wideValue;
        require(wideValue == std::wstring(size, L'a'), "Wide string growth failed");
    }
    require(std::string{}.max_size() <= static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()), "String maximum exceeds pointer difference range");
    require(std::wstring{}.max_size() <= static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) / sizeof(wchar_t), "Wide string maximum exceeds object size range");
    require(std::u16string{}.max_size() <= static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) / sizeof(char16_t), "UTF-16 string maximum exceeds object size range");
    require(std::u32string{}.max_size() <= static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) / sizeof(char32_t), "UTF-32 string maximum exceeds object size range");
    expectException<std::length_error>([] { std::string value; value.resize(value.max_size() + 1); });
    {
        std::any value = static_cast<int>(seed % 1000);
        require(value.type() == typeid(int) && std::any_cast<int>(value) == static_cast<int>(seed % 1000), "Integer RTTI failed");
        value = 1.25;
        require(value.type() == typeid(double) && std::any_cast<double>(value) == 1.25, "Floating RTTI failed");
        expectException<std::bad_any_cast>([&] { static_cast<void>(std::any_cast<int>(value)); });
    }
    {
        std::vector<unsigned int> values;
        for (unsigned int index = 0; index < 4096; ++index) values.push_back(seed ^ index);
        auto copied = values;
        auto moved = std::move(copied);
        require(moved == values, "Vector copy or move failed");
        values.erase(values.begin(), values.begin() + 2048);
        require(values.size() == 2048 && std::equal(values.begin(), values.end(), moved.begin() + 2048), "Vector erase failed");
        values.resize(4096, seed);
        require(values.back() == seed, "Vector resize failed");
        std::ranges::sort(values);
        require(std::ranges::is_sorted(values), "Vector sorting failed");
        expectException<std::out_of_range>([&] { static_cast<void>(values.at(values.size())); });
        expectException<std::length_error>([&] { values.reserve(values.max_size() + 1); });
    }
    {
        using Value = std::variant<std::uint64_t, std::string>;
        std::unordered_map<unsigned int, Value, CollisionHash> entries;
        for (unsigned int index = 0; index < 1024; ++index) entries.emplace(index, static_cast<std::uint64_t>(seed ^ index));
        entries.reserve(4096);
        for (unsigned int index = 0; index < 1024; ++index) {
            const auto found = entries.find(index);
            require(found != entries.end(), "Map lookup failed after rehash");
            require(std::get<std::uint64_t>(found->second) == (seed ^ index), "Map value changed after rehash");
            found->second = std::string(80, static_cast<char>('a' + index % 26));
            require(std::get<std::string>(found->second).size() == 80, "Variant string allocation failed");
        }
        auto copied = entries;
        auto moved = std::move(copied);
        require(moved == entries, "Map copy or move failed");
        for (unsigned int index = 0; index < 1024; index += 2) require(entries.erase(index) == 1, "Map erase failed");
        require(entries.size() == 512 && moved.size() == 1024, "Map ownership failed");
        for (unsigned int index = 1; index < 1024; index += 2) require(entries.contains(index), "Map collision chain damaged");
        auto node = entries.extract(1);
        require(!node.empty(), "Map extract failed");
        node.key() = 2048;
        require(entries.insert(std::move(node)).inserted && entries.contains(2048), "Map node insertion failed");
        expectException<std::out_of_range>([&] { static_cast<void>(entries.at(4096)); });
        expectException<std::bad_variant_access>([&] { static_cast<void>(std::get<std::uint64_t>(entries.at(3))); });
        const auto length = std::visit([](const auto& value) -> std::size_t {
            using TValue = std::remove_cvref_t<decltype(value)>;
            if constexpr (std::is_same_v<TValue, std::string>) return value.size();
            else return static_cast<std::size_t>(value);
        }, entries.at(3));
        require(length == 80, "Variant visitation failed");
    }
    {
        const std::optional<int> empty;
        expectException<std::bad_optional_access>([&] { static_cast<void>(empty.value()); });
        auto aligned = std::make_unique<AlignedValue>();
        require(reinterpret_cast<std::uintptr_t>(aligned.get()) % alignof(AlignedValue) == 0, "Aligned allocation failed");
        aligned->Data.fill(seed);
        require(aligned->Data.back() == seed, "Aligned storage failed");
    }
    {
        bool destroyed = false;
        int count = 0;
        std::exception_ptr saved;
        try {
            UnwindObserver observer{destroyed, count};
            throw std::runtime_error(std::string(128, 'x'));
        } catch (const std::runtime_error& error) {
            require(std::string(error.what()) == std::string(128, 'x'), "Exception message corrupted");
            saved = std::current_exception();
        }
        require(destroyed && count == 1 && std::uncaught_exceptions() == 0, "Exception unwinding failed");
        require(saved != nullptr, "Exception capture failed");
        auto copy = saved;
        saved = nullptr;
        expectException<std::runtime_error>([&] { std::rethrow_exception(copy); });
        auto created = std::make_exception_ptr(std::invalid_argument("created exception"));
        expectException<std::invalid_argument>([&] { std::rethrow_exception(created); });
    }
    require(std::uncaught_exceptions() == 0, "Exception state leaked");
}
