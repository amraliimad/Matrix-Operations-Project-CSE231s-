# Matrix Operations Project (CSE231s)

## Project Goal
A C++ console program that reads a matrix such as `[1 -2.5;4 5.2]`, then an operator, and prints the result in the same format.

- Operators: `+` `-` `*` `^` `T` `D` `I` `/`
- Supports complex numbers and sizes up to 100x100
- No prompts, no extra spaces or text in the output
- On any error, print `ERROR` and exit

## What Each Member Submits

| Member | Responsible for | Code files | Test file | Extra duty |
|---|---|---|---|---|
| 1 | Complex numbers | `Complex.h`, `Complex.cpp` | `test_complex.cpp` | Project folder and `.github/copilot-instructions.md` |
| 2 | Matrix parsing and printing | `Matrix.h`, `matrix.cpp` | `test_parser.cpp` | Code design diagram |
| 3 | `+` `-` `T` and validation | `basic_ops.h`, `basic_ops.cpp` | `test_basic_ops.cpp` | `tests/` folder and results table |
| 4 | `*` `^` | `mul_pow.h`, `mul_pow.cpp` | `test_mul_pow.cpp` | Work distribution table and Copilot testing demo |
| 5 | `D` | `Determinant.h`, `determinant.cpp` | `test_determinant.cpp` | Video script |
| 6 | `I` `/` and `main` | `inverse_div.h`, `inverse_div.cpp`, `main.cpp` | `test_inverse_div.cpp` | Final build, video upload, comments screenshot |

## Team Deliverables
1. Code design diagram
2. Work distribution table (names, IDs, functions, test files)
3. YouTube video, 10 to 15 minutes, with all members speaking
4. 3 comments from students outside the team, each mentioning 3 details with the presenters' names

**Deadline:** Monday, December 28, 2026, 11:59 PM

## Important Rules
- Each member writes their own code and must be able to explain the whole program.
- The project document allows only GitHub Copilot as the AI tool, and no complete functions from it.

## Build Command
```
g++ main.cpp Complex.cpp matrix.cpp basic_ops.cpp mul_pow.cpp determinant.cpp inverse_div.cpp -o matrix
```
"# Matrix-Operations-Project-CSE231s-" 
