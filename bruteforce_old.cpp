#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

std::string key = "SEW9JGCKV58NM5A";

constexpr const char lookup[] = "5C74DFG6HJKL9MNPA2E1RSUVWX8YZT3";
constexpr auto makeTable() {
  std::array<int8_t, 128> table{};
  // table.fill(-1); // only supported in C++20 and higher
  for (auto &x : table)
    x = -1;

  for (int i = 0; lookup[i] != 0; i++) {
    table[lookup[i]] = i;
  }
  return table;
}

constexpr int KEY_LENGTH = 15;
constexpr int LOOKUP_LEN = sizeof(lookup) - 1;

constexpr auto INDEX_TABLE = makeTable();

constexpr int16_t getIndex(char c) { return INDEX_TABLE[c]; }

struct int64_helper {
  uint32_t low;
  uint32_t high;
};

void long_add(int64_helper *a1, int64_helper *a2) {
  uint64_t sum = (uint64_t)a1->low + a2->low;
  a2->high += a1->high + (sum >> 32);
  a2->low = (uint32_t)sum;
}

void long_sub(int64_helper *a1, int64_helper *a2) {
  uint32_t v2;
  uint32_t v3;
  int64_helper v5;

  v2 = ~a1->high;
  v3 = ~a1->low;
  v5.high = v2;
  v5.low = v3 + 1;
  if (v3 == -1)
    v5.high = v2 + 1;
  long_add(&v5, a2);
}

void long_doublenum(int64_helper *a1) {
  uint32_t low = a1->low;
  uint32_t high = a1->high;

  a1->high = (high << 1) | (low >> 31);
  a1->low = low << 1;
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

void sub_10015CF0(int64_helper *arg0, int64_t a2, int64_helper *result_1) {
  int64_t v3;
  int64_helper a1;
  int64_helper i;

  // long_init_higher(&a1, 0);
  a1.high = 0;
  a1.low = 0;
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

  int v9 = 58;
  accum->low = 0;
  accum->high = 0;

  // int16_t v6 = 0;

  for (int16_t i = 0; cstr[i]; i++) {
    // 0, 0, 6, 12, D, 17, 9, 15, E, A, C, 10, 1A, 1, 18
    // int16_t a = getCharIndex(cstr[v9 % 15],
    // "5C74DFG6HJKL9MNPA2E1RSUVWX8YZT3");
    int16_t a = getIndex(cstr[v9 % 15]);
    v9 -= 4;
    // std::printf("i=%d, v9=%d, char='%c', index=%X\n", i, v9, cstr[v9], a);

    if (a >= 0) {
      sub_10015CF0(accum, 31, accum);
      // std::printf("accum: 0x%016llx\n", to_int64(accum));

      int64_helper v8;
      // long_set_other(&v8, a);
      v8.low = a;
      v8.high = 0;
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

bool long_division(int64_helper accum, int16_t a2, int64_helper *quotient,
                   int64_helper *remainder) {
  if (a2 == 0) {
    return false;
  }

  uint64_t dividend = ((uint64_t)accum.high << 32) | accum.low;
  uint64_t divisor = (a2 < 0) ? (uint64_t)(-a2) : (uint64_t)a2;

  uint64_t q = dividend / divisor;
  uint64_t r = dividend % divisor;

  if (a2 < 0) {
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

  // std::printf("After sub_10016120: 0x%016llx\n", to_int64(&v11));

  uint8_t low_byte = (uint8_t)(v11.high & 0xFF);
  uint8_t high_byte = (uint8_t)((v11.high >> 24) & 0xFF);

  // "CAPI"
  v11.low ^= 0x43415049u;

  uint32_t temp_high = v11.high;
  temp_high &= 0x00FFFF00;
  temp_high |= ((uint32_t)high_byte);
  temp_high |= ((uint32_t)low_byte << 24);

  // "LANO"
  v11.high = temp_high ^ 0x4C414E4Fu;

  // std::printf("after xor and swap: 0x%016llx\n", to_int64(&v11));

  swizzleToken(v11, v10);

  // std::printf("after swizzle: 0x%016llx\n", to_int64(&v10));

  // std::printf("Before loop: remainder=0x%016llx, accum=0x%016llx\n",
  //             to_int64(&v11), to_int64(&v9));

  if (long_division(v10, 1023, &v11, &v9)) {
    // std::printf("calcToken returned true, has remainder - FAIL!!!\n");
    return false;
  }

  int64_t final = to_int64(&v11);

  // expected final value: 00 01 00 00 4A 00 05 BA
  // std::printf("Final value: 0x%016llx\n", final);

  bool v7 = ((v11.high >> 8) & 0xFF) == 0;
  *a2 = (v11.low >> 16) & 0xFF;                  // BYTE2(v11.low)
  *a3 = v11.low & 0xFFFF;                        // LOWORD(v11.low)
  *expDate = v11.high & 0xFF;                    // LOBYTE(v11.high)
  *a6 = (v11.high >> 16) & 0xFF;                 // BYTE2(v11.high)
  *a5 = (v11.high >> 8) & 0xFF;                  // BYTE1(v11.high)
  return v7 && (((v11.low >> 24) & 0xFF) == 74); // HIBYTE(v11.low) == 74
}

std::mutex fileMutex;

void searchRange(uint64_t start, uint64_t end) {
  std::ofstream goodFile("good_keys.txt", std::ios::app);
  if (!goodFile.is_open()) {
    std::cerr << "failed to open good_keys.txt" << std::endl;
    return;
  }

  std::string candidate(KEY_LENGTH, lookup[0]);

  for (uint64_t attempt = start; attempt < end; ++attempt) {
    uint64_t tmp = attempt;
    for (int pos = KEY_LENGTH - 1; pos >= 0; --pos) {
      candidate[pos] = lookup[tmp % LOOKUP_LEN];
      tmp /= LOOKUP_LEN;
      if (tmp == 0)
        break;
    }

    int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;
    if (processToken(candidate.c_str(), &a2, &a3, &expDate, &a5, &a6)) {
      std::lock_guard<std::mutex> lock(fileMutex);

      std::printf("Found: %s, a2=%i, a3=%i, expDate=%i, a5=%i, a6=%i\n",
                  candidate.c_str(), a2, a3, expDate, a5, a6);
      goodFile << candidate << "," << a2 << "," << a3 << "," << expDate << ","
               << a5 << "," << a6 << std::endl;
    }
  }

  goodFile.close();
}

int main() {
  std::transform(key.begin(), key.end(), key.begin(), ::toupper);

  int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;

  bool test = processToken(key.c_str(), &a2, &a3, &expDate, &a5, &a6);

  std::printf("Test key: %s: %i, a2=%i, a3=%i, expDate=%i, a5=%i, a6=%i\n",
              key.c_str(), test, a2, a3, expDate, a5, a6);

  std::printf("starting bruteforce search\n");

  uint64_t total_combinations = 1;
  for (int i = 0; i < KEY_LENGTH; ++i)
    total_combinations *= LOOKUP_LEN;
  std::printf("Total combinations to try: %llu\n", total_combinations);

  int numThreads = std::thread::hardware_concurrency();
  std::printf("Using %d threads\n", numThreads);
  uint64_t rangeSize = total_combinations / numThreads;
  std::printf("Each thread will search %llu combinations\n", rangeSize);

  std::vector<std::thread> threads;

  for (int i = 0; i < numThreads; ++i) {
    uint64_t start = i * rangeSize;
    uint64_t end =
        (i == numThreads - 1) ? total_combinations : start + rangeSize;
    threads.emplace_back(searchRange, start, end);
  }

  for (auto &t : threads) {
    t.join();
  }

  /*
  std::array<int, KEY_LENGTH> candidate_idx{};
  std::string candidate(KEY_LENGTH, lookup[0]);

  uint64_t total_combinations = 1;
  for (int i = 0; i < KEY_LENGTH; ++i)
    total_combinations *= LOOKUP_LEN;
  std::printf("Total combinations to try: %llu\n", total_combinations);

  std::ofstream goodFile("good_keys.txt", std::ios::app);

  uint64_t lastAttempt = 0;

  // get starting point from existing good keys
  std::ifstream goodFileIn("good_keys.txt");
  if (goodFileIn.is_open()) {
    std::string line;
    while (std::getline(goodFileIn, line)) {
      size_t commaPos = line.find(',');
      if (commaPos != std::string::npos) {
        lastAttempt = std::stoull(line.substr(0, commaPos));
      }
    }
    goodFileIn.close();
    std::printf("Resuming from attempt: %llu\n", lastAttempt);
  }

  for (uint64_t attempt = lastAttempt + 1; attempt < total_combinations;
       ++attempt) {
    for (int i = 0; i < KEY_LENGTH; ++i) {
      candidate[i] = lookup[candidate_idx[i]];
    }

    if (attempt % 1000000000 == 0) {
      std::printf("Attempt: %llu\n", attempt);
    }

    int a2 = 0, a3 = 0, expDate = 0, a5 = 0, a6 = 0;
    if (processToken(candidate.c_str(), &a2, &a3, &expDate, &a5, &a6)) {
      std::printf("Valid key found: %s\n", candidate.c_str());
      std::printf("a2=%i, a3=%i, expDate=%i, a5=%i, a6=%i\n", a2, a3, expDate,
                  a5, a6);
      goodFile << attempt << "," << candidate << "," << a2 << "," << a3 << ","
               << expDate << "," << a5 << "," << a6 << std::endl;
    }

    // increment candidate indices starting from lastAttempt
    if (attempt == lastAttempt + 1) {
      uint64_t temp = attempt;
      for (int pos = KEY_LENGTH - 1; pos >= 0; --pos) {
        candidate_idx[pos] = temp % LOOKUP_LEN;
        temp /= LOOKUP_LEN;
      }
    } else {
      int pos = KEY_LENGTH - 1;
      while (pos >= 0) {
        if (++candidate_idx[pos] < LOOKUP_LEN)
          break;
        candidate_idx[pos] = 0;
        --pos;
      }
    }
  }

  goodFile.close();
  */

  return 0;
}