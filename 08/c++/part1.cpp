#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

auto main() -> int {
  std::string seed = "rvjqnghc";
  std::uint64_t start = 1239;
  std::uint64_t length = 16;
  // std::string seed = "abcde";
  // std::uint64_t start = 60;
  // std::uint64_t length = 8;

  char* password = new char[2048];
  std::memcpy(password, seed.c_str(), seed.size());

  std::uint64_t currentLength = seed.size();
  std::uint64_t index = 1;
  while (currentLength < start + length) {
    for (std::uint64_t i = 0; i < index; ++i) {
      *(password + currentLength++) = *(password + (index - 1) + ((index - 1) - i));
    }

    ++index;
  }

  std::cout << "Password=" << index << ':';

  for (std::uint64_t i = 0; i < length; ++i) {
    std::cout << *(password  - 1 + start + i);
  }
  std::cout << '\n';

  delete [] password;
}
