#include "../src/fqdn.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* Data, size_t Size)
{
    try
    {
        libdnsxx::fqdn fqdn{ Data, Data, Size };
        fqdn.c_str();
        fqdn.end();
    }
    catch (std::exception& e)
    {
        // fail is excepted :)
    };
    return 0; // Values other than 0 and -1 are reserved for future use.
}
