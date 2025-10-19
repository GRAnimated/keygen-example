#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

std::string key = "AEIO abel 8rtj zhre";

int getCharIndex(char character, const char *allowedStr) {
  int v2 = 0;
  for (int i = *allowedStr; i != character; i = allowedStr[++v2]) {
    if (!i)
      break;
  }
  if (allowedStr[v2] == character)
    return v2;
  else
    return -1;
}

int filterCharacters(char *token) {
  int v2 = 0;
  int v3 = 0;
  char curCharacter = *token;
  if (*token) {
    do {
      char tempChar = curCharacter;
      // removes vowels except for A and E
      if (getCharIndex(curCharacter, "BCDFGHJKLMNPAERSUVWXYZT123456789") >= 0) {
        token[v3++] = tempChar;
      }
      curCharacter = token[++v2];
    } while (curCharacter);
    token[v3] = 0;
    return v3;
  } else {
    *token = 0;
    return 0;
  }
}

bool sub_10016120(const std::string &str, int64_t &accum) {
  if (str.length() > 64)
    return false;

  char cstr[256];
  strncpy(cstr, str.c_str(), sizeof(cstr) - 1);
  cstr[sizeof(cstr) - 1] = '\0';

  filterCharacters(cstr);
  // std::printf("Filtered token: %s\n", cstr);

  accum = 0;
  const std::string alphabet = "5C74DFG6HJKL9MNPA2E1RSUVWX8YZT3";

  for (int i = 0; cstr[i]; i++) {
    int idx = getCharIndex(cstr[i], alphabet.c_str());
    std::printf("Character: %c, Index: %d\n", cstr[i], idx);
    if (idx < 0)
      continue;

    if (accum > (UINT64_MAX - idx) / 32)
      return false;

    accum = accum * 32 + idx;
  }

  return true;
}

int64_t swizzleAccumulator(int64_t accum) {
  uint32_t x = accum & 0xFFFFFFFF;
  uint32_t y = (accum >> 32) & 0xFFFFFFFF;
  uint32_t t = (y ^ x) & 0x55555555;
  int64_t result = ((int64_t)(x ^ t) << 32) | (y ^ t);
  return result;
}

bool calcToken(int64_t &accum, int a2, int64_t &a3, int64_t &a4) {
  int64_t result = 0;
  if (a2 != 0) {
    int64_t v7 = a2;
    int64_t v6 = 1;
    while ((v7 & 0x8000000000000000LL) == 0) {
      v7 <<= 1;
      v6 <<= 1;
    }

    a4 = accum;
    while (v6 != 0) {
      if (v7 < a4) {
        a4 -= v7;
        result += v6;
      }
      v6 /= 2;
      v7 /= 2;
    }
  }
  a3 = result;
  return a4 != 0;
}

bool processToken(const std::string &token, int *a2, int *a3, int *expDate,
                  int *a5, int *a6) {
  int64_t accum;
  if (!sub_10016120(token, accum))
    return false;

  accum ^= 0x434150494C414E4FULL; // CAPILANO

  int64_t swizzled = swizzleAccumulator(accum);

  int64_t changed;
  if (calcToken(swizzled, 1023, accum, changed)) {
    return false;
  }

  // bit 8 must be 0 and bit 24 must be 74 (J)

  *a2 = ((accum >> 16) & 0xFF);
  *a3 = (short)accum;
  *expDate = ((accum >> 32) & 0xFF);
  *a6 = ((accum >> 48) & 0xFF);
  *a5 = ((accum >> 40) & 0xFF);
  return ((accum >> 8) & 0xFF) == 0 && ((accum >> 24) & 0xFF) == 74;
}

int main() {
  // trim whitespace
  // extract tokens
  // convert to uppercase
  // process token

  std::istringstream iss(key);
  std::string token;

  while (iss >> token) {
    std::cout << "Token: " << token << std::endl;

    std::transform(token.begin(), token.end(), token.begin(), ::toupper);

    int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;
    bool test = processToken(token, &a2, &a3, &expDate, &a5, &a6);

    std::printf("%i, %s, %i, %i, %i, %i, %i\n", test, token.c_str(), a2, a3,
                expDate, a5, a6);
  }

  // bruteforce for valid tokens
  /*
  for (char c1 = 'A'; c1 <= 'Z'; ++c1) {
    for (char c2 = 'A'; c2 <= 'Z'; ++c2) {
      for (char c3 = 'A'; c3 <= 'Z'; ++c3) {
        for (char c4 = 'A'; c4 <= 'Z'; ++c4) {
          for (char c5 = 'A'; c5 <= 'Z'; ++c5) {
            for (char c6 = 'A'; c6 <= 'Z'; ++c6) {
              std::string bruteToken = {c1, c2, c3, c4, c5, c6};
              // std::cout << "Bruteforcing token: " << bruteToken <<
              // std::endl;

              int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;
              bool test =
                  processToken(bruteToken, &a2, &a3, &expDate, &a5, &a6);

              if (test == true) {
                std::printf("%i, %s, %i, %i, %i, %i, %i\n", test,
                            bruteToken.c_str(), a2, a3, expDate, a5, a6);
              }
            }
          }
        }
      }
    }
  }
  */

  return 0;
}
