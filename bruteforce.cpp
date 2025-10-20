#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

enum class PlacementMode { ANYWHERE = 0, START = 1, END = 2 };

// bruteforce options
constexpr bool enableSearch = false;
constexpr char bruteforceLookup[] = "123456789ACDEFGHJKLMNPRSTUVWXYZ";
constexpr char substring[] = "1";
constexpr PlacementMode PLACEMENT_MODE = PlacementMode::START;

// precompute values to speed up the bruteforcer
constexpr char lookup[] = "5C74DFG6HJKL9MNPA2E1RSUVWX8YZT3";
constexpr int KEY_LENGTH = 15;
constexpr int LOOKUP_LEN = sizeof(lookup) - 1;

constexpr auto makeTable() {
  std::array<int8_t, 128> table{};
  for (auto &x : table)
    x = -1;
  for (int i = 0; lookup[i] != 0; i++)
    table[lookup[i]] = i;
  return table;
}

constexpr auto INDEX_TABLE = makeTable();
constexpr int16_t getIndex(char c) { return INDEX_TABLE[c]; }

constexpr int FIXED_LEN = sizeof(substring) - 1;

bool sub_10016120(const char *str, int64_t *accum) {
  if (strlen(str) >= 64)
    return false;

  char cstr[64];
  strcpy(cstr, str);

  int v9 = 58;
  *accum = 0;

  for (int16_t i = 0; cstr[i]; i++) {
    int16_t a = getIndex(cstr[v9 % 15]);
    v9 -= 4;

    if (a >= 0) {
      *accum *= 31;
      *accum += a;
    }
  }

  return true;
}

uint64_t swizzleToken(uint64_t a1) {
  uint32_t low = a1 & 0xFFFFFFFF;
  uint32_t high = a1 >> 32;

  uint32_t new_low = high ^ ((high ^ low) & 0x55555555);
  uint32_t new_high = low ^ ((high ^ low) & 0x55555555);

  uint64_t result = ((uint64_t)new_high << 32) | new_low;
  return result;
}

// for some reason, this works differently than the commented division function
// below, but this one is correct for keys so we keep it
bool long_division(int64_t accum, int16_t a2, int64_t *quotient,
                   int64_t *remainder) {
  if (a2 == 0) {
    return false;
  }

  uint64_t dividend = ((uint64_t)(accum >> 32) << 32) | (accum & 0xFFFFFFFF);
  uint64_t divisor = (a2 < 0) ? (uint64_t)(-a2) : (uint64_t)a2;

  uint64_t q = dividend / divisor;
  uint64_t r = dividend % divisor;

  if (a2 < 0) {
    q = (uint64_t)(-(int64_t)q);
  }

  if (quotient) {
    *quotient = q;
  }

  if (remainder) {
    *remainder = r;
  }

  return *remainder != 0;
}

/*
bool division(int64_t accum, int16_t a2, int64_t *quotient,
              int64_t *remainder) {
  if (a2 == 0) {
    return false;
  }

  int64_t q = accum / a2;
  int64_t r = accum % a2;

  if (quotient) {
    *quotient = q;
  }
  if (remainder) {
    *remainder = r;
  }

  return r != 0;
}
*/

bool processToken(const char *token, int *expDate) {
  int64_t v9;
  int64_t v10;
  int64_t v11;

  if (!sub_10016120(token, &v11))
    return false;

  uint8_t low_byte = (uint8_t)((v11 >> 32) & 0xFF);
  uint8_t high_byte = (uint8_t)(((v11 >> 32) >> 24) & 0xFF);

  /*
  // "CAPI"
  v11 ^= 0x43415049u;

  uint32_t temp_high = (uint32_t)(v11 >> 32);
  temp_high &= 0x00FFFF00;
  temp_high |= ((uint32_t)high_byte);
  temp_high |= ((uint32_t)low_byte << 24);

  // "LANO"
  temp_high = temp_high ^ 0x4C414E4Fu;

  v11 = ((uint64_t)temp_high << 32) | (v11 & 0xFFFFFFFF);
  */

  // looks smaller, probably faster
  uint64_t mask_high = ((v11 >> 32) & 0xFF0000FF) ^ ((uint64_t)low_byte << 24) ^
                       (uint64_t)high_byte ^ 0x4C414E4F;
  v11 ^= (mask_high << 32) | 0x43415049;

  v10 = swizzleToken(v11);

  if (long_division(v10, 1023, &v11, &v9)) {
    return false;
  }

  // std::printf("Final value: 0x%016llx\n", v11);

  bool v7 = (((v11 >> 32) >> 8) & 0xFF) == 0;
  *expDate = (v11 >> 32) & 0xFF;
  return v7 && ((((v11 & 0xFFFFFFFF) >> 24) & 0xFF) == 74);
}

static std::vector<int> computePlacements(PlacementMode mode) {
  std::vector<int> placements;
  int maxStart = KEY_LENGTH - FIXED_LEN;
  // freePositions.reserve(maxStart);

  switch (mode) {
  case PlacementMode::START:
    placements.push_back(0);
    break;
  case PlacementMode::END:
    placements.push_back(maxStart);
    break;
  case PlacementMode::ANYWHERE:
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

int main() {
  // test();

  // testWorkingKey();
  // return 0;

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
