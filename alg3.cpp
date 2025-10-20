#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

// std::string key = "SEW9J GCKV5 8NM5A";
std::string key = "SEW9J GCKV5 8NM5A";
// std::string key = "ABCDF GHJKL MNOPQ";

int16_t getCharIndex(char a1, const char *a2) {
  int16_t v2; // dx
  char i;     // al

  v2 = 0;
  for (i = *a2; i != a1; i = a2[++v2]) {
    if (!i)
      break;
  }
  if (a2[v2] == a1)
    return v2;
  else
    return -1;
}

// Expected output:
// "SEW9J GCKV5 8NM5A" becomes "SEW9JGCKV58NM5A"
// "ABCDF GHJKL MNOPQ" becomes "ABCDFGHJKLMNP.OPQ..............."
int filterCharacters(char *token) {
  int v2 = 0;
  int v3 = 0;
  char curCharacter = *token;

  const char *alphabet = "BCDFGHJKLMNPAERSUVWXYZT123456789";

  if (*token) {
    do {
      char tempChar = curCharacter;
      // removes vowels except for A and E
      int16_t idx = getCharIndex(curCharacter, alphabet);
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
  a1->high = high;
  a1->low = 0;
}

void long_set_other(int64_helper *a1, int value) {
  a1->low = value;
  a1->high = 0;
}

/*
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
*/
void long_add(int64_helper *a1, int64_helper *a2) {
  uint64_t sum = (uint64_t)a1->low + a2->low;
  a2->high += a1->high + (sum >> 32);
  a2->low = (uint32_t)sum;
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
  uint32_t low = a1->low;
  uint32_t high = a1->high;

  a1->high = (high << 1) | (low >> 31);
  a1->low = low << 1;

  return (a1->low != 0 || a1->high != 0);
}

void long_divide_by_2(int64_helper *val) {
  uint32_t high = val->high;
  uint32_t result = val->low >> 1;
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

void sub_10015CF0(int64_helper *arg0, int64_t a2, int64_helper *result_1) {
  int64_t v3;      // bx
  int64_helper a1; // [esp+4h] [ebp-10h] BYREF
  int64_helper i;  // [esp+Ch] [ebp-8h] BYREF

  long_init_higher(&a1, 0);
  v3 = a2;
  for (i = *arg0; v3; v3 >>= 1) {
    if ((v3 & 1) != 0)
      long_add(&i, &a1);
    long_doublenum(&i);
  }
  result_1->low = a1.low;
  result_1->high = a1.high;
}

bool sub_10016120(const char *str, int64_helper *accum) {
  if (strlen(str) >= 64)
    return false;

  char cstr[64];
  strcpy(cstr, str);

  filterCharacters(cstr);
  // std::printf("filtered token: %s\n", cstr);

  int v9 = 58;
  long_init_higher(accum, 0);

  // int16_t v6 = 0;

  for (int16_t i = 0; cstr[i]; i++) {
    // 0, 0, 6, 12, D, 17, 9, 15, E, A, C, 10, 1A, 1, 18
    int16_t a = getCharIndex(cstr[v9 % 15], "5C74DFG6HJKL9MNPA2E1RSUVWX8YZT3");
    v9 -= 4;
    // std::printf("i=%d, v9=%d, char='%c', index=%X\n", i, v9, cstr[v9], a);

    if (a >= 0) {
      // 0
      // 0
      // 0
      // BA
      // B4 18
      // 5F FF 02
      // 4A EF 5C
      // 0D FB 40 0B
      // 1E 69 DE 5C 01
      // 54 BC EE 3E 2A
      // 62 CF E8 9E 1D 05
      // 52 1E 31 3E 96 9E
      // DE AD F2 87 31 34 13
      // 08 11 63 76 FF 51 53 02
      // 17 10 FF 55 EF ED 16 48
      sub_10015CF0(accum, 31, accum);
      // std::printf("accum: 0x%016llx\n", to_int64(accum));

      int64_helper v8;
      long_set_other(&v8, a);
      long_add(&v8, accum);
    }
  };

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

  return long_not_zero(remainder);
}

bool processToken(const char *token, int *a2, int *a3, int *expDate, int *a5,
                  int *a6) {
  int64_helper v9;
  int64_helper v10;
  int64_helper v11;

  if (!sub_10016120(token, &v11))
    return false;

  std::printf("After sub_10016120: 0x%016llx\n", v11);

  // 2F10FF55 EFED1648
  // v11.low = 0x2F10FF55;
  // v11.high = 0xEFED1648;

  // std::printf("After sub_10016120: 0x%016llx\n", to_int64(&v11));

  uint8_t low_byte = (uint8_t)(v11.high & 0xFF);
  uint8_t high_byte = (uint8_t)((v11.high >> 24) & 0xFF);

  // "CAPI"
  v11.low ^= 0x43415049u;

  std::printf("after xor: 0x%016llx\n", v11);

  uint32_t temp_high = v11.high;
  std::printf("temp_high before swap: 0x%08x\n", temp_high);
  temp_high &= 0x00FFFF00;
  temp_high |= ((uint32_t)high_byte);
  temp_high |= ((uint32_t)low_byte << 24);

  std::printf("temp_high before LANO: 0x%08x\n", temp_high);

  // "LANO"
  v11.high = temp_high ^ 0x4C414E4Fu;

  std::printf("after xor and swap: 0x%016llx\n", to_int64(&v11));

  swizzleToken(v11, v10);

  std::printf("after swizzle: 0x%016llx\n", to_int64(&v10));

  // std::printf("Before loop: remainder=0x%016llx, accum=0x%016llx\n",
  //             to_int64(&v11), to_int64(&v9));

  if (long_division(v10, 1023, &v11, &v9)) {
    // std::printf("calcToken failed:\n");
    // std::printf("      v10: 0x%016llx\n", to_int64(&v10));
    // std::printf("quotient: 0x%016llx\n", to_int64(&v11));
    // std::printf("remainder: 0x%016llx\n", to_int64(&v9));

    // std::printf("calcToken returned true, has remainder - FAIL!!!\n");
    return false;
  }

  int64_t final = to_int64(&v11);

  // expected final value: 00 01 00 00 4A 00 05 BA
  std::printf("Final value: 0x%016llx\n", final);

  bool v7 = ((v11.high >> 8) & 0xFF) == 0;
  *a2 = (v11.low >> 16) & 0xFF;                  // BYTE2(v11.low)
  *a3 = v11.low & 0xFFFF;                        // LOWORD(v11.low)
  *expDate = v11.high & 0xFF;                    // LOBYTE(v11.high)
  *a6 = (v11.high >> 16) & 0xFF;                 // BYTE2(v11.high)
  *a5 = (v11.high >> 8) & 0xFF;                  // BYTE1(v11.high)
  return v7 && (((v11.low >> 24) & 0xFF) == 74); // HIBYTE(v11.low) == 74
}

void test() {
  std::printf("Testing functions...\n");

  char buff[64] = {0};
  strcpy(buff, "SEW9JGCKV58NM5A");
  // int res = filterCharacters(buff);
  // std::printf("filterCharacters: %i, %s\n", res, buff);

  /*

  int64_helper accum = {0};
  int test16120 = sub_10016120(buff, &accum);
  std::printf("sub_10016120: %i, %s, %llx\n", test16120, buff,
              to_int64(&accum));

  int64_helper add1 = {0xFFFFFFFF, 0x00000001};
  int64_helper add2 = {0x1, 0x0};
  long_add(&add1, &add2);
  std::printf("long_add: 0x%llx\n", to_int64(&add2));

  int64_helper add3 = {0x12345678, 0x9ABCDEF0};
  int64_helper add4 = {0x87654321, 0x6543210F};
  long_add(&add3, &add4);
  std::printf("long_add: 0x%llx\n", to_int64(&add4));

  int64_helper add5 = {0x0, 0xFFFFFFFF};
  int64_helper add6 = {0x1, 0x0};
  long_add(&add5, &add6);
  std::printf("long_add: 0x%llx\n", to_int64(&add6));

  int64_helper add7 = {0xFFFFFFFF, 0xFFFFFFFF};
  int64_helper add8 = {0xFFFFFFFF, 0xFFFFFFFF};
  long_add(&add7, &add8);
  std::printf("long_add: 0x%llx\n", to_int64(&add8));

  int64_helper src = {123456789, 987654321};
  int64_helper result = {0};
  int16_t multiplier = 31;

  sub_10015CF0(&src, multiplier, &result);
  std::printf("sub_10015CF0: src=0x%llx, multiplier=%d, result=0x%llx\n",
              to_int64(&src), multiplier, to_int64(&result));

  for (int i = 0; i < 13; ++i) {
    sub_10015CF0(&result, multiplier, &result);
    std::printf("Iteration %d: result=0x%llx\n", i + 1, to_int64(&result));
  }

  int64_helper helper = {0};
  int64_helper dest = {0};
  swizzleToken(helper, dest);
  std::printf("swizzleToken: %lx\n", to_int64(&dest));

  */

  const char *key = "SEW9JGCKV58NM5A";
  int a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0;
  bool test = processToken(key, &a2, &a3, &a4, &a5, &a6);

  std::printf("processToken: %i, %s, %i, %i, %i, %i, %i\n", test, key, a2, a3,
              a4, a5, a6);
}

int testWeirdKey() {
  std::string testKey = "DREXELU6U7E9Z9R";
  int a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0;
  bool test = processToken(testKey.c_str(), &a2, &a3, &a4, &a5, &a6);
  std::printf("Test key: %s: %i, expDate=%i\n", testKey.c_str(), test, a2);
  return test ? 0 : 1;
}

int main() {
  testWeirdKey();
  return 0;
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

  test();
  return 0;

  std::cout << "\n Key: " << key << std::endl;

  std::transform(key.begin(), key.end(), key.begin(), ::toupper);

  int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;

  bool test = processToken(key.c_str(), &a2, &a3, &expDate, &a5, &a6);

  std::printf("Result: %i, %s, a2=%i, a3=%i, expDate=%i, a5=%i, a6=%i\n\n",
              test, key.c_str(), a2, a3, expDate, a5, a6);

  /*
  bool test = processToken(key, &a2, &a3, &expDate, &a5, &a6);

  std::printf("Result: %i, %s, a2=%i, a3=%i, expDate=%i, a5=%i, a6=%i\n\n",
              test, key.c_str(), a2, a3, expDate, a5, a6);

  */

  /*
  for (char c1 = 'A'; c1 <= 'Z'; ++c1) {
    for (char c2 = 'A'; c2 <= 'Z'; ++c2) {
      for (char c3 = 'A'; c3 <= 'Z'; ++c3) {
        for (char c4 = 'A'; c4 <= 'Z'; ++c4) {
          for (char c5 = 'A'; c5 <= 'Z'; ++c5) {
            std::string bruteToken = {c1, c2, c3, c4, c5};
            // std::cout << "Brute-forcing token: " << bruteToken <<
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