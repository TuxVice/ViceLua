// Whole small files (settings, a mod's store): read in one go, told apart from one that is there but can't be read
// now, so nothing is saved over data nobody has seen; and written so that a write that fails keeps the old file.
#pragma once
#include <fcntl.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <string>

namespace vm {

enum class FileRead { Missing, Read, Unreadable };

// Reads PATH into OUT. Missing: no such file or folder. Unreadable: it is there, but it can't be opened or read, or it
// is over MAX bytes; WHY then says which. A file that fails to open for another reason than its absence is tried TRIES
// times, 20 ms apart.
inline FileRead readWhole(const std::string& path, std::string* out, size_t max, int tries, std::string* why) {
    out->clear();
    int err = 0;
    for (int i = 0; i < tries; i++) {
        if (i) usleep(20000);
        const int f = open(path.c_str(), O_RDONLY | O_CLOEXEC);
        if (f < 0) {
            err = errno;
            if (err == ENOENT || err == ENOTDIR) return FileRead::Missing;
            continue;
        }
        char b[16384];
        ssize_t n;
        while ((n = read(f, b, sizeof(b))) > 0 && out->size() <= max) out->append(b, static_cast<size_t>(n));
        err = n < 0 ? errno : 0;
        close(f);
        if (n >= 0 && out->size() <= max) return FileRead::Read;
        out->clear();
        if (n >= 0) return *why = "it is over " + std::to_string(max >> 20) + " MB", FileRead::Unreadable;
    }
    *why = err == EACCES || err == EPERM ? "access to it was denied" : std::string(strerror(err));
    return FileRead::Unreadable;
}

// Writes TEXT to a new file next to PATH and puts it in PATH's place, so a full disk or a crash half way leaves the old
// file whole. False: PATH is as it was. TRIES is how many times the swap is tried, 20 ms apart.
inline bool writeWhole(const std::string& path, const std::string& text, int tries) {
    const std::string tmp = path + ".tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(text.data(), 1, text.size(), f) == text.size();
    ok = fflush(f) == 0 && fsync(fileno(f)) == 0 && ok;
    ok = fclose(f) == 0 && ok;
    for (int i = 0; ok && i < tries; i++) {
        if (i) usleep(20000);
        if (rename(tmp.c_str(), path.c_str()) == 0) return true;
        if (errno != EBUSY && errno != ETXTBSY) break;
    }
    unlink(tmp.c_str());
    return false;
}

// Whether the file PATH is there and can be written now. It writes nothing.
inline bool canWrite(const std::string& path) { return access(path.c_str(), W_OK) == 0; }

// ViceMenu.ini at start: until it was read once, or is known not to be there, what ViceMenu holds is only its
// defaults, and saving them would wipe the player's settings.
struct FirstRead {
    bool known = false;      // read, or no such file: a save may write it
    bool told = false;       // said once that it can't be read
    // One look. True when TEXT is the file's and is to be applied.
    bool look(const std::string& path, std::string* text, size_t max, std::string* why) {
        const FileRead got = readWhole(path, text, max, 1, why);
        if (got != FileRead::Unreadable) known = true;
        return got == FileRead::Read;
    }
    bool tell() { return !known && !told ? (told = true) : false; }  // true once, while it can't be read
};

}  // namespace vm
