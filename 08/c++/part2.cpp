#include <cstdint>
#include <iostream>
#include <string>

auto main() -> int {
  std::string seed = "rvjqnghc";
  std::uint64_t start = 1239;
  std::uint64_t length = 16;
  // std::string seed = "abcde";
  // std::uint64_t start = 60;
  // std::uint64_t length = 8;
  start += 100000000000000;

  std::cout << "Password is ";

  for (std::uint64_t index = 0; index < length; ++index) {
    std::uint64_t num = start - 1 + index;

    while (num >= seed.size()) {
      std::uint64_t numSteps = 1;
      std::uint64_t requiredLength = seed.size();
      while (requiredLength < num) {
        numSteps++;
        requiredLength += numSteps;
      }

      num = (numSteps - 1) + (requiredLength - num);
    }

    std::cout << seed[num];
  }

  std::cout << '\n';
}
