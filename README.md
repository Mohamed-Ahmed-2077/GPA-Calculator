# GPA Calculator

A C++17 command-line tool for calculating semester and cumulative GPA on a 4.0 scale. Enter each course's grade points and credit hours, then check what you need next semester to reach a target GPA.

[![C++17, standard library only, MIT license](assets/badges.svg)](LICENSE)

![Semester summary for three courses with a weighted GPA of 3.74](assets/semester.png)

## Quick start

Build from the project root with a C++17 compiler. The application uses only the standard library.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o gpa_calculator
```

Run `./gpa_calculator` on Linux or macOS, or `.\gpa_calculator.exe` in Windows PowerShell.

Choose **1** to start a semester. Enter a name, a grade from **0 to 4** and a positive number of credits for each course. Fractional credits are supported. If your university reports percentages or letter grades, convert them to grade points using its own grading policy first.

To replay the [sample input](examples/semester.txt) in a POSIX shell, run `./gpa_calculator < examples/semester.txt`. The [interactive transcript](examples/session.txt) includes the typed answers.

## Menu

| Option | Action |
| --- | --- |
| 1 · New semester | Replace the current semester, enter courses and display the results. |
| 2 · Edit course | Update one course by number and recalculate the GPA. |
| 3 · Semester summary | Review grades, credit hours, quality points and GPA. |
| 4 · Cumulative GPA | Combine the current semester with a previous GPA and completed credits. |
| 5 · Target GPA | Find the minimum GPA needed over a planned number of credits. This works independently of the current semester. |
| 6 · Export summary | Save the semester table to `gpa-summary.txt` in the working directory. Confirm before replacing an existing report. |
| 0 · Exit | Close the program. Export any results you want to keep first. |

The calculator asks again when a name is blank, a number is invalid or a grade is outside the scale.

## How the calculation works

Each course contributes **grade points × credit hours**. Divide the sum of these quality points by the total number of credits.

| Course | Grade | Credits | Quality points |
| --- | ---: | ---: | ---: |
| Artificial Intelligence | 4.00 | 3 | 12.00 |
| Data Structures | 3.70 | 3 | 11.10 |
| Database Systems | 3.40 | 2 | 6.80 |
| **Total** | | **8** | **29.90** |

The semester GPA is **29.90 ÷ 8 = 3.7375**, displayed as **3.74**. With a previous GPA of 3.50 over 32 credits, the cumulative GPA is **(3.50 × 32 + 29.90) ÷ 40 = 3.5475**, displayed as **3.55**. The calculation uses the original quality points before rounding.

## Planning for a target

With a 3.50 GPA over 32 credits, reaching 3.60 after 8 more credits requires **4.00** across those 8 credits.

![Target GPA calculation showing a minimum required GPA of 4.00](assets/target.png)

The planner rounds the required GPA **up** to the nearest hundredth. If the target would require more than 4.00, it shows the highest possible cumulative GPA. If a 0.00 would still meet the goal, it reports that the target is already secured.

## Tests

Run `python tests/test_cli.py -v` with Python 3 and `g++` available. Set `CXX` to another compatible compiler if needed. The [test suite](tests/test_cli.py) builds the [source](src/main.cpp) in a temporary directory and checks calculations, input validation, edits, target feasibility and file export.

## Possible extensions

- Import and export course lists as CSV files.
- Track multiple semesters and support additional grading scales.
- Add a graphical interface.

## License

Released under the [MIT License](LICENSE).
