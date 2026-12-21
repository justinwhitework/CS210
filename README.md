# SNHU CS-210: Programming Languages

C++ assignments and projects completed for SNHU's CS-210 Programming Languages course.

## Repository Structure

| Module | Directory | Description |
| --- | --- | --- |
| Module Two | [`course/module_two/`](course/module_two/source/calculator.cpp) | Console calculator |
| Module Three | [`course/module_three/`](course/module_three/source/clock.cpp) | 12-hour / 24-hour clock display |
| Module Five | [`course/module_five/`](course/module_five/) | Temperature converter & investment calculator (`project_two`) |
| Module Seven | [`course/module_seven/`](course/module_seven/source/main.cpp) | **Corner Grocer Item Tracker** (final portfolio project) |

---

## Portfolio Project: Corner Grocer Item Tracker

A C++ console app (`GroceryTracker`) in [`course/module_seven/`](course/module_seven/source/main.cpp) that reads grocery purchase records from a file, writes a `frequency.dat` backup, and provides an interactive menu for exact and fuzzy item lookups, frequency tables, and text-based histograms.

### Reflection

The strongest parts of this project are its clean OOP encapsulation (keeping all data, file I/O, menu logic, and search helpers inside `GroceryTracker` with a clear public/private boundary) and its resilient UX. Menu inputs validate type and range (`1-4`) with stream recovery, file handlers fail gracefully on I/O errors, and item lookups trim whitespace before falling back to a **Bitap fuzzy search** for typos and case mismatches. To keep the code readable, maintainable, and adaptable, I used self-documenting method names (`loadInputFile`, `getValidatedMenuChoice`, `printHistogram`), concise comments, `const`-correct read-only methods, and constructor parameters with sensible defaults (`input.txt` and `frequency.dat`) so the class is easy to reuse with different datasets or tests.

The hardest part was implementing the Bitap (Shift-Or) algorithm in `bitapDistance()`, specifically tracking 64-bit bitmasks, handling safe `unsigned char` casing casts, guarding against strings longer than 63 characters, and tuning error thresholds. I overcame this by building it incrementally (verifying `patternMask` and exact matches (`R[0]`) first before layering in `d`-error approximate matching) and leaning on [Wikipedia: Bitap Algorithm](https://en.wikipedia.org/wiki/Bitap_algorithm), [W3Schools C++ Files](https://www.w3schools.com/cpp/cpp_files.asp), [Microsoft Learn C++ Docs](https://learn.microsoft.com/en-us/cpp/standard-library/basic-istream-class), Stack Overflow, and inline AI tooling (used strictly for syntax checks and edge cases). Going forward, I could enhance the code by storing lowercase keys (or using `std::unordered_map`) for faster case-insensitive exact lookups, precomputing lowercase strings in `bitapDistance()`, adding file-size bounds checks with `std::filesystem` and CLI path arguments for better security and portability, and splitting `GroceryTracker` into `.h`/`.cpp` files like [`module_five/project_two/`](course/module_five/project_two/source/). Overall, this project reinforced transferable skills in `const`-correct class design, `std::map` aggregation, bitwise algorithms, defensive stream/file I/O programming, and incremental development backed by planning artifacts (`plan.md`) and clear citations.

## License

Licensed under the terms in the [LICENSE](LICENSE) file.