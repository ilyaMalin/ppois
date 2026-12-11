# PPOIS Labs

Laboratory assignments for the PPOIS course, implemented in **C++20**.

## Structure

| **Lab** | **Language** | **Contents** | **Source** | **Documentation** |
| ------- | ------------ | ------------ | ---------- | ----------------- |
| 1 | C++20 | Multiset and Post machine with a console menu | [lab1](https://github.com/ilyaMalin/ppois/tree/lab3/lab1) | [Doxygen](https://ilyamalin.github.io/ppois/) |
| 3 | C++20 | Airport management system: airport entities, services, flights, passengers, and custom exceptions | [lab3](https://github.com/ilyaMalin/ppois/tree/lab3/lab3) | [README.md](https://github.com/ilyaMalin/ppois/blob/main/lab3/README.md) |
| 4 | C++20 | Generic graph implementation and sorting algorithms (`selectionSort`, `bucketSort`), including `bookShop` objects | [lab4](https://github.com/ilyaMalin/ppois/tree/main/lab4) | — |

## Project layout

Lab 1:

```text
lab1/
├── include/   class declarations (.hpp)
├── src/       class implementations and console entry point (main.cpp)
├── tests/     unit tests (UnitTest++)
├── docs/      Doxygen documentation sources / generated output
└── Doxyfile   Doxygen configuration
```

Labs 3 and 4:

```text
labN/
├── include/   class declarations (.hpp)
├── src/       class implementations
├── cli/       console application entry point (main.cpp)
└── tests/     unit tests (UnitTest++)
```

## Requirements

- C++20-compatible compiler (GCC or another compiler supporting the required C++20 features)
- [CMake](https://cmake.org/) 3.20+
- [UnitTest++](https://github.com/unittest-cpp/unittest-cpp) 2.0.0 — unit testing
- [gcovr](https://gcovr.com/) — code coverage reports
- [cppcheck](https://cppcheck.sourceforge.io/) — static analysis
- [Doxygen](https://www.doxygen.nl/) — source code documentation (where a `Doxyfile` is provided)

## Build and run

Run the commands from the directory of the selected laboratory project (`lab1`, `lab3`, or `lab4`):

```bash
cmake -S . -B build
cmake --build build --parallel
```

Run the console application:

```bash
./build/main
```

On Windows PowerShell:

```powershell
.\build\main.exe
```

The CMake project creates the application target `main` and, when test sources are present, the test target `test`.

## Tests

Build the project and run the UnitTest++ test executable:

```bash
cmake --build build --parallel
./build/test
```

On Windows PowerShell:

```powershell
.\build\test.exe
```

## Code coverage

The CMake option `ENABLE_COVERAGE` is enabled by default. For a separate Debug build with coverage explicitly enabled:

```bash
cmake -S . -B build/cvrg \
  -DCMAKE_BUILD_TYPE=Debug \
  -DENABLE_COVERAGE=ON

cmake --build build/cvrg --parallel
./build/test
```

Generate a text coverage report with `gcovr`:

```bash
gcovr --root . \
  --object-directory build/cvrg \
  --filter 'src/' \
  --filter 'include/' \
  --exclude-throw-branches \
  --exclude-unreachable-branches \
  --fail-under-line 90 \
  --fail-under-function 90 \
  --fail-under-branch 90 \
  --html-details build/cvrg/coverage.html \
  --print-summary
```

## Static analysis

Run `cppcheck` from the laboratory project directory:

```bash
cppcheck --enable=style --std=c++20 --language=c++ -I include src
```

## Documentation

### Lab 1

Documentation is generated with [Doxygen](https://www.doxygen.nl/) using the `Doxyfile` configuration:

```bash
doxygen Doxyfile
```

The configured HTML output is generated in `docs/generated/html`. Open `docs/generated/html/index.html` in a browser. If Doxygen was detected during CMake configuration, the same documentation can be built with:

```bash
cmake --build build --target docs
```

### Lab 3

The [lab3 README](https://github.com/ilyaMalin/ppois/blob/lab3/lab3/README.md) describes the airport system class model, associations, custom exceptions, and model statistics.

## Release

Project archives for Linux are published in [Releases](https://github.com/ilyaMalin/ppois/releases).