#pragma once

#include <map>

#include "zone.hpp"

namespace libdnsxx
{
    class storage
    {
    private:
        std::map<const char*, zone> _zone_storage;
    };
} // namespace libdnsxx
