#ifndef ANYLIBCXX_RUNTIME_FILESYSTEM_HPP
#define ANYLIBCXX_RUNTIME_FILESYSTEM_HPP

#include <prx/libc/include/Api.hpp>
#include <prx/libkernel/include/Api.hpp>
#include <filesystem>

_LIBCPP_BEGIN_NAMESPACE_FILESYSTEM
namespace detail {
using ModeT = uint16_t;
using StatT = ::FileStat;
using TimeSpec = ::KernelTimespec;
using TimeVal = ::KernelTimeval;
inline constexpr size_t GuestPathMax = 1024;

inline int stat(const path::value_type* name, StatT* result) {
    return stat_nid_postfix(path(name).string().c_str(), result);
}

inline int lstat(const path::value_type* name, StatT* result) {
    return lstat_nid_postfix(path(name).string().c_str(), result);
}

inline int mkdir(const path::value_type* name, ModeT mode) {
    return mkdir_nid_postfix(path(name).string().c_str(), mode);
}

inline int chdir(const path::value_type* name) {
    return chdir_nid_postfix(path(name).string().c_str());
}

inline int remove(const path::value_type* name) {
    return remove_nid_postfix(path(name).string().c_str());
}

inline int rename(const path::value_type* from, const path::value_type* to) {
    return rename_nid_postfix(path(from).string().c_str(), path(to).string().c_str());
}

inline int truncate(const path::value_type* name, int64_t size) {
    return truncate_nid_postfix(path(name).string().c_str(), size);
}

inline int chmod(const path& name, ModeT mode) {
    return chmod_nid_postfix(name.string().c_str(), mode);
}

inline int utimes(const path& name, const TimeVal* times) {
    return utimes_nid_postfix(name.string().c_str(), times);
}

inline char* canonicalPath(const path& name, char* buffer) {
    return realpath_nid_postfix(name.string().c_str(), buffer);
}

inline char* currentPath(char* buffer) {
    return getcwd_nid_postfix(buffer, GuestPathMax);
}

inline void* openDirectory(const path& name) {
    return opendir_nid_postfix(name.string().c_str());
}

inline int closeDirectory(void* directory) {
    return closedir_nid_postfix(directory);
}

inline GuestDirectoryEntry* readDirectory(void* directory) {
    return readdir_nid_postfix(directory);
}
}
_LIBCPP_END_NAMESPACE_FILESYSTEM

#endif
