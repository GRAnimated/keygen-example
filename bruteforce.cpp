#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

enum PlacementMode { ANYWHERE = 0, START = 1, END = 2 };

constexpr PlacementMode PLACEMENT_MODE = START;
constexpr const char bruteforceLookup[] = "123456789ACDEFGHJKLMNPRSTUVWXYZ";

constexpr const char substring[] = "AE1T1234";
constexpr int FIXED_LEN = sizeof(substring) - 1;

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

bool processToken(const char *token, int *expDate) {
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
  *expDate = v11.high & 0xFF;                    // LOBYTE(v11.high)
  return v7 && (((v11.low >> 24) & 0xFF) == 74); // HIBYTE(v11.low) == 74
}

static std::vector<int> computePlacements(PlacementMode mode) {
  std::vector<int> placements;
  int maxStart = KEY_LENGTH - FIXED_LEN;
  // freePositions.reserve(maxStart);

  switch (mode) {
  case START:
    placements.push_back(0);
    break;
  case END:
    placements.push_back(maxStart);
    break;
  case ANYWHERE:
    for (int p = 0; p <= maxStart; ++p)
      placements.push_back(p);
    break;
  }

  return placements;
}

std::mutex fileMutex;

void searchRange(uint64_t start, uint64_t end, int placement) {
  std::ofstream goodFile("good_keys.txt", std::ios::app);
  if (!goodFile.is_open()) {
    std::cerr << "failed to open good_keys.txt" << std::endl;
    return;
  }

  std::vector<int> freePositions;
  freePositions.reserve(KEY_LENGTH - FIXED_LEN);
  for (int i = 0; i < KEY_LENGTH; ++i) {
    if (i >= placement && i < placement + FIXED_LEN)
      continue;
    freePositions.push_back(i);
  }

  // will be overwritten
  std::string candidate(KEY_LENGTH, bruteforceLookup[0]);

  for (int i = 0; i < FIXED_LEN; ++i)
    candidate[placement + i] = substring[i];

  for (uint64_t attempt = start; attempt < end; ++attempt) {
    uint64_t tmp = attempt;
    for (int posIdx = freePositions.size() - 1; posIdx >= 0; --posIdx) {
      candidate[freePositions[posIdx]] = bruteforceLookup[tmp % LOOKUP_LEN];
      tmp /= LOOKUP_LEN;
    }

    int expDate;
    if (processToken(candidate.c_str(), &expDate)) {
      std::lock_guard<std::mutex> lock(fileMutex);

      std::printf("Found: %s, expDate=%i\n", candidate.c_str(), expDate);
      goodFile << candidate << "," << expDate << std::endl;
    }
  }

  goodFile.close();
}

uint64_t pow_u64(uint64_t base, int exp) {
  uint64_t r = 1;
  for (int i = 0; i < exp; ++i)
    r *= base;
  return r;
}

int testWorkingKey() {
  // this is a known working key with no expiry date to test the algorithm
  std::string testKey = "SEW9JGCKV58NM5A";
  int expDate = 0;
  bool result = processToken(testKey.c_str(), &expDate);
  std::printf("Test key: %s: %i, expDate=%i\n", testKey.c_str(), result,
              expDate);
  return result ? 0 : 1;
}

int main() {
  testWorkingKey();

  std::printf("Starting bruteforce search\n");

  std::vector<int> placements = computePlacements(PLACEMENT_MODE);
  int freePositions = KEY_LENGTH - FIXED_LEN;
  uint64_t combinationsPerPlacement = pow_u64(LOOKUP_LEN, freePositions);
  std::printf("Total combinations to try: %llu\n", combinationsPerPlacement);

  int numThreads = std::thread::hardware_concurrency();
  std::printf("Using %d threads\n", numThreads);

  std::vector<std::thread> threads;
  for (int placement : placements) {
    uint64_t rangeSize = combinationsPerPlacement / numThreads;
    uint64_t remainder = combinationsPerPlacement % numThreads;
    uint64_t start = 0;
    for (int j = 0; j < numThreads; ++j) {
      uint64_t curSize = rangeSize + (j < remainder ? 1 : 0);
      uint64_t end = start + curSize;
      threads.emplace_back(searchRange, start, end, placement);
      start = end;
    }
  }

  for (auto &t : threads) {
    t.join();
  }

  return 0;
}
