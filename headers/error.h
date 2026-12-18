#pragma once

#include <glad/glad.h>

#ifdef _MSC_VER
#define MY_ASSERT(x) \
    if (!(x))        \
        __debugbreak();
#else
#include <cassert>
#define MY_ASSERT(x) assert(x)
#endif

#define GLcall(s) \
    calllog();    \
    s;            \
    MY_ASSERT(geterror(#s, __FILE__, __LINE__))

void calllog();
bool geterror(const char* function, const char* file, int line);
