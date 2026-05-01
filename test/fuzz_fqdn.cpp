#include "../src/name.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* Data, size_t Size)
{
    try
    {
        libdnsxx::name name{ Data, Data, Size };
        name.c_str();
        name.end();
    }
    catch (std::exception& e)
    {
        // fail is excepted :)
    };
    return 0; // Values other than 0 and -1 are reserved for future use.
}
