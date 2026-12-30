#include <adkostatt/Endianness.hpp>
#include <cstdint>
namespace adkostatt {
namespace ScantyFabric {
struct Request {
  Endianness::LE<uint32_t> size;
  Endianness::LE<uint32_t> offset;
};
struct Response {
  Endianness::LE<uint32_t> size;
};
} // namespace ScantyFabric
} // namespace adkostatt
