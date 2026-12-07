#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

enum class Operation : std::uint8_t {
  NINE,
  THREE,
  ZERO_TO_FOUR,
  DIV_THREE,
  MUL_SIX,
  BACK,
  MUL_NINE,
  OCT,
  ONE_TO_NINE,
};

auto performOperation(std::uint32_t&  number,
                      const Operation operation) -> void {
  switch (operation) {
    case Operation::NINE: {
      number *= 10;
      number += 9;

      break;
    }

    case Operation::THREE: {
      number *= 10;
      number += 3;

      break;
    }

    case Operation::ZERO_TO_FOUR: {
      std::string string = std::to_string(number);
      std::replace(string.begin(), string.end(), '0', '4');
      number = std::stoul(string);

      break;
    }

    case Operation::DIV_THREE: {
      number /= 3;

      break;
    }

    case Operation::MUL_SIX: {
      number *= 6;

      break;
    }

    case Operation::BACK: {
      number /= 10;

      break;
    }

    case Operation::MUL_NINE: {
      number *= 9;

      break;
    }

    case Operation::OCT: {
      std::stringstream ss;
      ss << std::oct << number;
      std::string string = ss.str();
      number = std::stoul(string);

      break;
    }

    case Operation::ONE_TO_NINE: {
      std::string string = std::to_string(number);
      std::replace(string.begin(), string.end(), '1', '9');
      number = std::stoul(string);

      break;
    }
  }
}

auto main() -> int {
  std::array<Operation, 9> operands = { Operation::NINE,
                                        Operation::THREE,
                                        Operation::ZERO_TO_FOUR,
                                        Operation::DIV_THREE,
                                        Operation::MUL_SIX,
                                        Operation::BACK,
                                        Operation::MUL_NINE,
                                        Operation::OCT,
                                        Operation::ONE_TO_NINE };

  std::set<std::uint32_t> results = {0};

  for (const auto& op1 : operands) {
    std::uint32_t num1 = 0;
    performOperation(num1, op1);
    results.insert(num1);

    for (const auto& op2 : operands) {
      std::uint32_t num2 = num1;
      performOperation(num2, op2);
      results.insert(num2);

      for (const auto& op3 : operands) {
        std::uint32_t num3 = num2;
        performOperation(num3, op3);
        results.insert(num3);
      }
    }
  }

  std::uint32_t total = 0;

  for (const auto& result : results) {
    total += result;
  }

  std::cout << "Sum of every result = " << total << '\n';
}
