#ifndef ALIGN_ASSET_MACRO_H
#define ALIGN_ASSET_MACRO_H

#if defined(_WIN32) && !defined(__MINGW32__)
    #define ALIGN_ASSET(x) __declspec(align(x))
#else
    #define ALIGN_ASSET(x) __attribute__((aligned (x)))
#endif

#endif