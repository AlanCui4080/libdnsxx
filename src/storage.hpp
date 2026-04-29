#pragma once

#include <map>

#include "fqdn.hpp"
#include "zone.hpp"

namespace libdnsxx {
class storage {
private:
  std::map<fqdn, zone> _zone_storage;
};
} // namespace libdnsxx