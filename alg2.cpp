#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

// std::string key = "SEW9J GCKV5 8NM5A";
std::string key = "SEW9J GCKV5 8NM5A";
// std::string key = "ABCDF GHJKL MNOPQ";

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

  const char *alphabet = "BCDFGHJKLMNPAERSUVWXYZT123456789";

  if (*token) {
    do {
      char tempChar = curCharacter;
      // removes vowels except for A and E
      int idx = getCharIndex(curCharacter, alphabet);
      if (idx >= 0) {
        token[v3++] = alphabet[idx];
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

struct int64_helper {
  uint32_t low;
  uint32_t high;
};

void long_init_higher(int64_helper *a1, int high) {
  a1->low = 0;
  a1->high = high;
}

void long_set_other(int64_helper *dest, uint32_t value) {
  dest->low = value;
  dest->high = 0;
}

bool sub_100163A0(int a1, int a2) {
  return (a2 & a1 | (a2 | a1) & ((a2 & 0x7FFFFFFF) + (a1 & 0x7FFFFFFFu))) >> 31;
}

void long_add(int64_helper *a1, int64_helper *a2) {
  uint32_t low; // ebx
  int result;   // eax

  low = a1->low;
  if (sub_100163A0(a1->low, a2->low)) {
    ++a2->high;
    low = a1->low;
  }
  a2->low += low;
  result = a2->high + a1->high;
  a2->high = result;
}

void long_sub(int64_helper *a1, int64_helper *a2) {
  uint32_t v2;     // ecx
  uint32_t v3;     // eax
  int64_helper v5; // [esp+0h] [ebp-8h] BYREF

  v2 = ~a1->high;
  v3 = ~a1->low;
  v5.high = v2;
  v5.low = v3 + 1;
  if (v3 == -1)
    v5.high = v2 + 1;
  long_add(&v5, a2);
}

bool long_doublenum(int64_helper *a1) {
  signed int low; // edx
  uint32_t high;  // eax

  low = a1->low;
  high = 2 * a1->high;
  a1->high = high;
  if (low < 0)
    a1->high = high + 1;
  a1->low = 2 * low;
  return 2 * low;
}

void long_divide_by_2(int64_helper *val) {
  int high = val->high;
  int result = val->low >> 1;
  val->low = result;
  if ((high & 1) != 0) {
    result |= 0x80000000;
    val->low = result;
  }
  val->high = high >> 1;
}

bool long_not_zero(int64_helper *a1) { return a1->low || a1->high; }

bool long_less_than(int64_helper *a, int64_helper *b) {
  if (a->high < b->high)
    return true;
  if (a->high > b->high)
    return false;
  return a->low < b->low;
}

int64_t to_int64(int64_helper *val) {
  return ((uint64_t)val->high << 32) | val->low;
}

void from_int64(int64_helper *val, uint64_t num) {
  val->low = num & 0xFFFFFFFF;
  val->high = (num >> 32) & 0xFFFFFFFF;
}

/*
void sub_10015CF0(int64_helper *a1, int16_t a2, int64_helper *result) {
  long_init(a1);

  int16_t v3 = a2;

  for (int64_helper i = *a1; v3; v3 >>= 1) {
    if (v3 == true)
      long_add(&i, a1);
    long_doublenum(&i);
  }
  result = a1;
}
*/

void sub_10015CF0(int64_helper *src, int16_t multiplier, int64_helper *result) {
  int64_helper acc;
  long_init_higher(&acc, 0);

  int64_helper base = *src;
  uint16_t m = (uint16_t)multiplier;

  while (m) {
    if (m & 1)
      long_add(&base, &acc);
    long_doublenum(&base);
    m >>= 1;
  }

  *result = acc;
}

bool sub_10016120(const std::string &str, int64_helper &accum) {
  if (str.length() >= 64)
    return false;

  char cstr[64];
  strncpy(cstr, str.c_str(), sizeof(cstr) - 1);
  cstr[sizeof(cstr) - 1] = '\0';

  filterCharacters(cstr);
  std::printf("filtered token: %s\n", cstr);

  int v5 = 0;
  int v9 = 58;
  long_init_higher(&accum, 0);

  int16_t v6 = 0;

  if (cstr[0]) {
    do {
      int16_t a =
          getCharIndex(cstr[v6 % 15], "5C74DFG6HJKL9MNPA2E1RSUVWX8YZT3");
      std::printf("v5=%d, v6=%d, v9=%d, char='%c', index=%d\n", v5, v6, v9,
                  cstr[v6 % 15], a);

      v6 = v9 - 4;
      v9 -= 4;

      if (a >= 0) {
        sub_10015CF0(&accum, 31, &accum);

        int64_helper v8;
        long_set_other(&v8, a);
        long_add(&v8, &accum);
        v6 = v9;
      }
      ++v5;

    } while (cstr[v5]);
  }

  return true;
}

uint64_t swizzleToken(int64_helper &a1, int64_helper &a2) {
  a2.low = a1.high ^ (a1.high ^ a1.low) & 0x55555555;
  uint32_t result = a1.low ^ (a1.high ^ a1.low) & 0x55555555;
  a2.high = result;
  return result;
}

/*
bool long_division(int64_helper accum, int16_t a2, int64_helper *quotient,
                   int64_helper *remainder) {
  int64_helper a1a;
  int64_helper v6;
  int64_helper v7;

  long_init_higher(&a1a, 0);
  if (a2) {
    long_init_higher(&v7, a2);
    long_init_higher(&v6, 1);
    // this should run until v7.high has its highest bit set
    while ((v7.high & 0x80000000) == 0) {
      // std::printf("v7.high: 0x%08lx, v6.high: 0x%08lx\n", v7.high, v6.high);
      long_doublenum(&v7);
      long_doublenum(&v6);
    }
    *remainder = accum;
    while (long_not_zero(&v6)) {
      if (long_less_than(&v7, remainder)) {
        long_sub(&v7, remainder); // v7 -= remainder
        long_add(&v6, &a1a);      // a1a += v6
      }
      long_divide_by_2(&v6);
      long_divide_by_2(&v7);
    }
  }
  *quotient = a1a;
  return long_not_zero(remainder);
}
*/

// fuck that, thanks chatgpt
bool long_division(int64_helper accum, int16_t a2, int64_helper *quotient,
                   int64_helper *remainder) {
  if (a2 == 0) {
    return false; // Division by zero
  }

  // Use unsigned arithmetic for full 64-bit range
  uint64_t dividend = ((uint64_t)accum.high << 32) | accum.low;
  uint64_t divisor = (a2 < 0) ? (uint64_t)(-a2) : (uint64_t)a2;

  uint64_t q = dividend / divisor;
  uint64_t r = dividend % divisor;

  // If divisor was negative, the quotient sign must flip
  if (a2 < 0) {
    // interpret q as signed and negate
    q = (uint64_t)(-(int64_t)q);
  }

  if (quotient) {
    quotient->low = (uint32_t)(q & 0xFFFFFFFF);
    quotient->high = (uint32_t)((q >> 32) & 0xFFFFFFFF);
  }

  if (remainder) {
    remainder->low = (uint32_t)(r & 0xFFFFFFFF);
    remainder->high = (uint32_t)((r >> 32) & 0xFFFFFFFF);
  }

  return !long_not_zero(remainder);
}

bool processToken(const std::string &token, int *a2, int *a3, int *expDate,
                  int *a5, int *a6) {
  int64_helper v9;
  int64_helper v10;
  int64_helper v11;

  if (!sub_10016120(token, v11))
    return false;

  std::printf("After sub_10016120: 0x%016lx\n", to_int64(&v11));

  uint8_t v6 = (v11.high >> 8) & 0xFF;

  v11.low ^= 0x43415049; // CAPI

  uint32_t high = v11.high;
  v11.high = (high & 0xFFFF00FF) | (v6 << 0) | ((high & 0xFF) << 8);

  v11.high ^= 0x4C414E4F; // LANO

  std::printf("after xor and swap: 0x%016lx\n", to_int64(&v11));

  swizzleToken(v11, v10);

  std::printf("after swizzle: 0x%016lx\n", to_int64(&v10));

  std::printf("Before loop: remainder=0x%016lx, accum=0x%016lx\n",
              to_int64(&v11), to_int64(&v9));

  if (long_division(v10, 1023, &v11, &v9)) {
    std::printf("calcToken failed:\n");
    std::printf("      v10: 0x%016lx\n", to_int64(&v10));
    std::printf("quotient: 0x%016lx\n", to_int64(&v11));
    std::printf("remainder: 0x%016lx\n", to_int64(&v9));

    std::printf("calcToken returned true, has remainder - FAIL!!!\n");
    return false;
  }

  bool v7 = ((v11.high >> 8) & 0xFF) == 0;
  *a2 = (v11.low >> 16) & 0xFF;                  // BYTE2(v11.low)
  *a3 = v11.low & 0xFFFF;                        // LOWORD(v11.low)
  *expDate = v11.high & 0xFF;                    // LOBYTE(v11.high)
  *a6 = (v11.high >> 16) & 0xFF;                 // BYTE2(v11.high)
  *a5 = (v11.high >> 8) & 0xFF;                  // BYTE1(v11.high)
  return v7 && (((v11.low >> 24) & 0xFF) == 74); // HIBYTE(v11.low) == 74
}

int main() {
  /*
  std::istringstream iss(key);
  std::string token;

  while (iss >> token) {
    std::cout << "\n Token: " << token << std::endl;

    std::transform(token.begin(), token.end(), token.begin(), ::toupper);

    int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;
    bool test = processToken(token, &a2, &a3, &expDate, &a5, &a6);

    std::printf("Result: %i, %s, a2=%i, a3=%i, expDate=%i, a5=%i, a6=%i\n\n",
                test, token.c_str(), a2, a3, expDate, a5, a6);
  }
  */

  std::cout << "\n Key: " << key << std::endl;

  std::transform(key.begin(), key.end(), key.begin(), ::toupper);

  int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;
  bool test = processToken(key, &a2, &a3, &expDate, &a5, &a6);

  std::printf("Result: %i, %s, a2=%i, a3=%i, expDate=%i, a5=%i, a6=%i\n\n",
              test, key.c_str(), a2, a3, expDate, a5, a6);

  /*
  for (char c1 = 'A'; c1 <= 'Z'; ++c1) {
    for (char c2 = 'A'; c2 <= 'Z'; ++c2) {
      for (char c3 = 'A'; c3 <= 'Z'; ++c3) {
        for (char c4 = 'A'; c4 <= 'Z'; ++c4) {
          for (char c5 = 'A'; c5 <= 'Z'; ++c5) {
            std::string bruteToken = {c1, c2, c3, c4, c5};
            // std::cout << "Bruteforcing token: " << bruteToken <<
            // std::endl;

            int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;
            bool test = processToken(bruteToken, &a2, &a3, &expDate, &a5, &a6);

            if (test == true) {
              std::printf("%i, %s, %i, %i, %i, %i, %i\n", test,
                          bruteToken.c_str(), a2, a3, expDate, a5, a6);
            }
          }
        }
      }
    }
  }
  */

  return 0;
}