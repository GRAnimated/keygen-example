#include "pch.h"

#include <iostream>
#include <windows.h>

struct int64_helper {
  uint32_t low;
  uint32_t high;
};

uint64_t to_int64(int64_helper *val) {
  return ((uint64_t)val->high << 32) | val->low;
}

static HMODULE g_hModule = nullptr;

int filterCharactersAddr = 0x15790;
int processTokenAddr = 0x158E0;
int swizzleTokenAddr = 0x160F0;
int sub_16120Addr = 0x16120;
int sub_15CF0Addr = 0x15CF0;
int longAddAddr = 0x15480;

typedef int(__cdecl *FilterCharactersType)(char *);
typedef bool(__cdecl *ProcessTokenType)(const char *, int *, int *, int *,
                                        int *, int *);
typedef void(__cdecl *SwizzleTokenType)(int64_helper &, int64_helper &);
typedef int(__cdecl *Sub_16120Type)(const char *str, int64_helper *accum);
typedef void(__cdecl *Sub_15CF0Type)(int64_helper *, int16_t, int64_helper *);
typedef int(__cdecl *LongAddType)(int64_helper *, int64_helper *);

static FilterCharactersType filterCharacters = nullptr;
static ProcessTokenType processToken = nullptr;
static SwizzleTokenType swizzleToken = nullptr;
static Sub_16120Type sub_10016120 = nullptr;
static Sub_15CF0Type sub_10015CF0 = nullptr;
static LongAddType long_add = nullptr;

bool initFunctionPointers() {
  if (g_hModule == nullptr)
    return false;

  uintptr_t base = reinterpret_cast<uintptr_t>(g_hModule);
  filterCharacters = (FilterCharactersType)(base + filterCharactersAddr);
  processToken = (ProcessTokenType)(base + processTokenAddr);
  swizzleToken = (SwizzleTokenType)(base + swizzleTokenAddr);
  sub_10016120 = (Sub_16120Type)(base + sub_16120Addr);
  sub_10015CF0 = (Sub_15CF0Type)(base + sub_15CF0Addr);
  long_add = (LongAddType)(base + longAddAddr);

  return true;
}

void testFuncs() {
  std::printf("Testing functions...\n");

  char buff[64] = {0};
  strcpy_s(buff, "SEW9J GCKV5 8NM5A");
  // int res = filterCharacters(buff);
  // std::printf("filterCharacters: %i, %s\n", res, buff);

  int64_helper accum = {0};
  int test_16120 = sub_10016120(buff, &accum);
  std::printf("sub_10016120: %i, %s, %llx\n", test_16120, buff,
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
  std::printf("swizzleToken: %llx\n", to_int64(&dest));

  const char *key = "SEW9J GCKV5 8NM5A";
  int a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0;
  bool test = processToken(key, &a2, &a3, &a4, &a5, &a6);

  std::printf("processToken: %i, %s, %i, %i, %i, %i, %i\n", test, key, a2, a3,
              a4, a5, a6);
}

int loadDll() {
  g_hModule = GetModuleHandleA("System.dll");

  if (!g_hModule) {
    std::cout << "System.dll is not loaded." << std::endl;
    return 1;
  }

  std::cout << "Found System.dll!" << std::endl;

  initFunctionPointers();

  return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call,
                      LPVOID lpReserved) {
  switch (ul_reason_for_call) {
  case DLL_PROCESS_ATTACH:
    if (AllocConsole()) {
      FILE *fp;
      freopen_s(&fp, "CONOUT$", "w", stdout);
      std::cout << "Hello from the DLL!" << std::endl;

      if (loadDll() == 0) {
        testFuncs();
      }
    }
    break;
  case DLL_THREAD_ATTACH:
  case DLL_THREAD_DETACH:
  case DLL_PROCESS_DETACH:
    FreeConsole();
    break;
  }
  return TRUE;
}