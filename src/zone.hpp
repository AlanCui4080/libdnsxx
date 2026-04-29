#pragma once

#include "fqdn.hpp"
#include "record.hpp"
#include <map>

namespace libdnsxx
{
    class zone
    {
    private:
        // the first record must be the SOA.
        std::multimap<const char*, record> _rr_list;
    };
} // namespace libdnsxx
