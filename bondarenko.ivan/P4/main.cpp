#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace bondarenko {
  const int FATAL_ERROR = 1;

  char *readLine(std::istream &input)
  {
    size_t cap = 10;
    size_t size = 0;
    char *line = static_cast< char * >(std::malloc(cap));
    if (line == nullptr) {
      return nullptr;
    }

    input >> std::noskipws;
    char ch = '0';
    while (input >> ch && ch != '\n') {
      if (size == cap - 1) {
        if (cap > std::numeric_limits< size_t >::max() / 2) {
          std::free(line);
          return nullptr;
        }

        const size_t newCap = cap * 2;
        char *const expanded = static_cast< char * >(std::malloc(newCap));
        if (expanded == nullptr) {
          std::free(line);
          return nullptr;
        }

        for (size_t i = 0; i < size; i++) {
          expanded[i] = line[i];
        }

        std::free(line);
        line = expanded;
        cap = newCap;
      }
      line[size++] = ch;
    }
    if (size == 0 && input.fail()) {
      std::free(line);
      return nullptr;
    }
    line[size] = '\0';
    return line;
  }

  int hasRep(const char *line) noexcept
  {
    bool seen[std::numeric_limits< unsigned char >::max() + 1] = {};
    for (size_t i = 0; line[i] != '\0'; i++) {
      const unsigned char ch = static_cast< unsigned char >(line[i]);
      if (seen[ch]) {
        return 1;
      }
      seen[ch] = true;
    }
    return 0;
  }

  int countDif(const char *line) noexcept
  {
    bool seen[std::numeric_limits< unsigned char >::max() + 1] = {};
    int count = 0;

    for (size_t i = 0; line[i] != '\0'; i++) {
      const unsigned char ch = static_cast< unsigned char >(line[i]);
      if (std::isalpha(ch) && !seen[ch]) {
        seen[ch] = true;
        count++;
      }
    }
    return count;
  }
}

int main()
{
  char *const line = bondarenko::readLine(std::cin);
  if (line == nullptr) {
    std::cerr << "Cannot read line\n";
    return bondarenko::FATAL_ERROR;
  }

  std::cout << bondarenko::hasRep(line) << '\n';
  std::cout << bondarenko::countDif(line) << '\n';

  std::free(line);
  return 0;
}
