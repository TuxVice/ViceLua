// Takes the user's home folder out of paths in a text that may be posted: messages about another ViceHook and the
// like. On Linux the home folder is written as ~.
#pragma once
#include <strings.h>

#include <cstdlib>
#include <string>

inline std::string redact(std::string text) {
    const char* home = getenv("HOME");
    if (!home) return text;
    std::string needle = home;
    while (needle.size() > 1 && needle.back() == '/') needle.pop_back();
    if (needle.size() < 4) return text;
    for (size_t i = 0; i + needle.size() <= text.size();) {
        if (strncasecmp(text.c_str() + i, needle.c_str(), needle.size()) == 0) {
            text.replace(i, needle.size(), "~");
            i += 1;
        } else {
            i++;
        }
    }
    return text;
}
