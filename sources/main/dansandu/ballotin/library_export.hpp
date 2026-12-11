#pragma once
#if defined(_WIN32)
#if defined(DANSANDU_BALLOTIN_BUILDING)
#define DANSANDU_BALLOTIN_EXPORT __declspec(dllexport)
#else
#define DANSANDU_BALLOTIN_EXPORT __declspec(dllimport)
#endif
#else
#define DANSANDU_BALLOTIN_EXPORT __attribute__((visibility("default")))
#endif
