#ifdef _WIN32
    #define PLATFORM "Windows"
#elif __APPLE__
    #define PLATFORM "macOS"
#elif __linux__
    #define PLATFORM "Linux"
#else
    #define PLATFORM "Unknown"
#endif
