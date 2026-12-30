#include "adkostatt/ScantyFabric.hpp"
#include <adkostatt/Tcp.hpp>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <print>
#include <string_view>
#include <sys/socket.h>

char request[256];
auto requestMeta =
    reinterpret_cast<adkostatt::ScantyFabric::Request *>(request);
char *requestData = request + sizeof(adkostatt::ScantyFabric::Request);
char response[1024 * 1024];
auto responseMeta =
    reinterpret_cast<adkostatt::ScantyFabric::Response *>(response);
char *responseData = response + sizeof(adkostatt::ScantyFabric::Response);

void process(char *url) {
  std::println("\n{}", url);
  bool page = *url == 'p';
  char *domain = url + 2;
  char *domainEnd = static_cast<char *>(std::memchr(domain, '/', 255));
  *domainEnd = '\0';
  ++domainEnd;
  char *portEnd = static_cast<char *>(std::memchr(domainEnd, '/', 5));
  *portEnd = '\0';
  adkostatt::Tcp::Client<false> client(domain, std::atoi(domainEnd));
  char *uri = portEnd + 1;
  uint32_t uriSize = strlen(uri);
  requestMeta->size = uriSize;
  if (page) {
    requestMeta->offset = 0;
  } else {
    std::ifstream file(uri, std::ios::ate | std::ios::binary);
    if (!file.is_open()) {
      std::println("\nunable to open file");
      return;
    }
    requestMeta->offset = static_cast<uint32_t>(file.tellg());
  }
  std::memcpy(requestData, uri, uriSize);
  int result = client.Write(request, uriSize + 4);
  if (result <= 0) {
    std::println("\nunable to write", url);
    return;
  }
  client.Shutdown(SHUT_WR);
  result = client.Read(response, sizeof(adkostatt::ScantyFabric::Response),
                       MSG_WAITALL);
  uint32_t read = 0;
  uint32_t needRead = responseMeta->size;
  uint32_t canRead = std::max(
      needRead,
      static_cast<uint32_t>(sizeof(response) -
                            sizeof(adkostatt::ScantyFabric::Response)));
  if (page) {
    while (read < needRead) {
      result = client.Read(response, canRead, MSG_WAITALL);
      if (result <= 0) {
        std::println("\nunable to read");
        return;
      }
      read += result;
      std::print("{}", std::string_view(response, result));
    }
  } else {
    std::ofstream file(uri, std::ios::binary | std::ios::app);
    if (!file.is_open()) {
      std::println("\nunable to open file");
      return;
    }
    while (read < needRead) {
      result = client.Read(response, canRead, MSG_WAITALL);
      if (result <= 0) {
        std::println("\nunable to read");
        return;
      }
      read += result;
      file.write(response, result);
    }
  }
  client.Close();
}
int main(int argc, char *argv[]) {
  if (argc == 1) {
    std::println(
        "Usage: {} url1 url2\nUrl format: T/target/port/uri. T - type, p - "
        "for page, f - for file.",
        *argv);
    return -1;
  } else {
    for (int i = 1; i < argc; ++i) {
      process(argv[i]);
    }
  }
}
