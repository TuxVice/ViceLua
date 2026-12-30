/**
 *
 * the few things the hosts asked of windows, on linux: a millisecond clock, folder listings and file checks
 */
#pragma once
#include <strings.h>
#include <sys/stat.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <locale.h>
#include <wctype.h>
#include <filesystem>
#include <string>
#include <vector>

namespace vl {

/**
 *
 * milliseconds since an arbitrary start, never going back (GetTickCount64)
 *
 * @returns {uint64_t} milliseconds
 */
inline uint64_t ticks() {
    using namespace std::chrono;
    return static_cast<uint64_t>(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}

/**
 *
 * a high resolution clock in seconds (QueryPerformanceCounter)
 *
 * @returns {double} seconds
 */
inline double seconds() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

/**
 *
 * when this process started, in clock ticks since boot: the same for one run of the game
 *
 * @returns {uint64_t} the start time, 0 when it can't be read
 */
inline uint64_t processStart() {
    FILE* f = fopen("/proc/self/stat", "r");
    if (!f) return 0;
    char b[1024];
    const size_t n = fread(b, 1, sizeof(b) - 1, f);
    fclose(f);
    b[n] = 0;
    // the name in brackets may hold spaces: the fields count from its closing bracket, starttime is the 22nd
    const char* p = strrchr(b, ')');
    for (int field = 2; p && field < 22; field++) p = strchr(p + 1, ' ');
    return p ? strtoull(p + 1, nullptr, 10) : 0;
}

/** an entry of a folder listing */
struct Entry {
    std::string name;
    bool dir;
    uint64_t size;
    int64_t mtime;  // nanoseconds
};

/**
 *
 * the entries of a folder, sorted by name, dot entries left out
 *
 * @param dir the folder
 *
 * @returns {std::vector<Entry>} its entries, empty when it can't be read
 */
inline std::vector<Entry> list(const std::string& dir) {
    std::vector<Entry> out;
    std::error_code e;
    for (std::filesystem::directory_iterator it(dir, e), end; !e && it != end; it.increment(e)) {
        const std::string name = it->path().filename().string();
        if (name == "." || name == "..") continue;
        struct stat st {};
        if (stat(it->path().c_str(), &st) != 0) continue;
        out.push_back({name, S_ISDIR(st.st_mode), static_cast<uint64_t>(st.st_size),
                       static_cast<int64_t>(st.st_mtim.tv_sec) * 1000000000 + st.st_mtim.tv_nsec});
    }
    std::sort(out.begin(), out.end(), [](const Entry& a, const Entry& b) { return a.name < b.name; });
    return out;
}

/**
 *
 * whether anything is at a path
 *
 * @param path the path
 *
 * @returns {bool} true for a file or a folder
 */
inline bool exists(const std::string& path) {
    struct stat st {};
    return stat(path.c_str(), &st) == 0;
}

/**
 *
 * whether a path is a folder
 *
 * @param path the path
 *
 * @returns {bool} true for a folder
 */
inline bool isDir(const std::string& path) {
    struct stat st {};
    return stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

/**
 *
 * whether a name ends with an extension, any case
 *
 * @param name the file name
 * @param ext the extension with its dot
 *
 * @returns {bool} true when it does
 */
inline bool hasExt(const std::string& name, const char* ext) {
    const size_t n = std::char_traits<char>::length(ext);
    return name.size() >= n && strcasecmp(name.c_str() + name.size() - n, ext) == 0;
}

/**
 *
 * a utf-8 text as wchar_t text, for the exports that take a wchar_t path (4 bytes a character on linux)
 *
 * @param utf8 the text
 *
 * @returns {std::wstring} the same text, a bad byte as U+FFFD
 */
inline std::wstring wide(const std::string& utf8) {
    std::wstring out;
    for (size_t i = 0; i < utf8.size();) {
        const auto c = static_cast<unsigned char>(utf8[i]);
        const int n = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 0;
        uint32_t cp = n == 1 ? c : n == 2 ? c & 0x1F : n == 3 ? c & 0x0F : c & 0x07;
        bool ok = n > 0 && i + n <= utf8.size();
        for (int k = 1; ok && k < n; k++) {
            const auto d = static_cast<unsigned char>(utf8[i + k]);
            ok = (d >> 6) == 2;
            cp = cp << 6 | (d & 0x3F);
        }
        out += static_cast<wchar_t>(ok ? cp : 0xFFFD);
        i += ok ? n : 1;
    }
    return out;
}

/**
 *
 * two utf-8 texts are the same text, any case (CompareStringOrdinal's ignore case): letters fold as the C.UTF-8
 * locale folds them, whatever locale the game runs in
 *
 * @param a a text
 * @param b another
 *
 * @returns {bool} true when they match
 */
inline bool sameText(const char* a, const char* b) {
    static const locale_t utf8 = [] {
        locale_t l = newlocale(LC_CTYPE_MASK, "C.UTF-8", nullptr);
        return l ? l : newlocale(LC_CTYPE_MASK, "en_US.UTF-8", nullptr);
    }();
    const auto upper = [](wchar_t c) {
        return utf8 ? towupper_l(static_cast<wint_t>(c), utf8) : std::towupper(static_cast<wint_t>(c));
    };
    const std::wstring x = wide(a), y = wide(b);
    if (x.size() != y.size()) return false;
    for (size_t i = 0; i < x.size(); i++)
        if (x[i] != y[i] && upper(x[i]) != upper(y[i])) return false;
    return true;
}

}  // namespace vl
