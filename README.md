## Unnamed software keygen

Reverse-engineered for my Computer Hardware class.

`alg.cpp`, `alg2.cpp`, `alg3.cpp`: My attempts to recreate the key-verification logic.

`hook.cpp`: To debug the original functions from the program. Meant to be injected into the executable while it's running.

`bruteforce.cpp`: Multithreaded bruteforcer for keys with slightly optimized logic.

## Building

You can build the files with a command similar to the one below:

```g++ bruteforce.cpp -O3 -std=c++20 -funroll-loops -o bruteforce```

The hook is designed to be built for Windows, and I recommend doing that in Visual Studio within a new DLL project.

## Notes

Most of the final key is unchecked by the code. Apart from the string verification itself, an expiration date is also encoded into the key and checked against the current month and year.

```c++
if (processToken(token, &v15, &v12, &expDate, v13, v14)) {
    unsigned int v9;
    unsigned int v10;

    __time64_t Time = time64(0);
    // convert Time to a tm, which contains a year, month, day, etc.
    if ( localtime64_s(&Tm, &Time) )
        v9 = 0xFFFFA1EB; // if it couldn't convert
    else
        v9 = 12 * Tm.tm_year - 1285;
    if ( localtime64_s(&v22, &Time) )
        v10 = 0;
    else
        v10 = v22.tm_mon + 1;
    if ( expDate && v9 + v10 >= expDate )
        // fail
```

The conditions here simplify to:
- Calculate the current month: `current_month = 12 * (year) - 1285 + (month)
- - (year) starts at 0 for 1900 and goes up from there.
- If expDate is greater or equal to the the current month, the key is invalid
- If expDate is zero, skip the fail check entirely (indefinite key)

The 1285 seems to offset the check to a more sensible number so expDate can be smaller.

With that logic, October 2025 would be 225.

There's an issue here: expDate is extracted from the calculated key as a byte, which means it's only 0-255. This key check will no longer work after **May 1st, 2028**. There are no time-sensitive keys that will work past that date.

