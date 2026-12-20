#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
using Number = long double;

struct Course {
    std::string name;
    Number grade;
    Number hours;
};

struct Summary {
    Number credits = 0;
    Number qualityPoints = 0;

    Number gpa() const { return qualityPoints / credits; }
};

Summary summarize(const std::vector<Course>& courses) {
    Summary result;
    for (const auto& course : courses) {
        result.credits += course.hours;
        result.qualityPoints += course.grade * course.hours;
    }
    return result;
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\n";
        std::exit(0);
    }
    return line;
}

template <typename T, typename Valid>
T readNumber(const std::string& prompt, Valid valid, const std::string& hint) {
    while (true) {
        std::istringstream input(readLine(prompt));
        T value{};
        char extra;
        if ((input >> value) && !(input >> extra) && std::isfinite(value) && valid(value)) {
            return value;
        }
        std::cout << hint << "\n";
    }
}

int readChoice(const std::string& prompt, int minimum, int maximum) {
    return readNumber<int>(prompt, [=](int n) { return minimum <= n && n <= maximum; },
        "Enter a whole number from " + std::to_string(minimum) + " to " + std::to_string(maximum) + ".");
}

Number readGrade(const std::string& prompt) {
    return readNumber<Number>(prompt, [](Number n) { return n >= 0 && n <= 4; },
                              "Enter grade points between 0 and 4.");
}

Number readCredits(const std::string& prompt) {
    return readNumber<Number>(prompt, [](Number n) { return n > 0 && n <= 1000000; },
                              "Enter positive credit hours (up to 1000000).");
}

Course readCourse(int index) {
    std::cout << "\nCourse " << index << "\n";
    std::string name;
    while (true) {
        name = readLine("Course name: ");
        const auto start = name.find_first_not_of(" \t\r");
        if (start != std::string::npos) {
            name = name.substr(start, name.find_last_not_of(" \t\r") - start + 1);
            if (name.find_first_of("\t\r\033") == std::string::npos) break;
        }
        std::cout << "Enter a course name without tabs or control characters.\n";
    }
    return {name, readGrade("Grade points (0-4): "), readCredits("Credit hours: ")};
}

std::string fixed2(Number n) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << std::round(n * 100) / 100;
    return out.str();
}

void printSummary(std::ostream& out, const std::vector<Course>& courses) {
    auto total = summarize(courses);
    std::size_t width = 22;
    for (const auto& c : courses) width = std::max(width, c.name.size() + 2);
    auto rule = std::string(width + 38, '-');
    out << "\nSEMESTER SUMMARY\n" << rule << "\n"
        << std::left << std::setw(5) << "#" << std::setw(static_cast<int>(width)) << "Course"
        << std::right << std::setw(9) << "Grade" << std::setw(13) << "Credits"
        << std::setw(11) << "Points" << "\n" << rule << "\n";
    int number = 0;
    for (const auto& c : courses) {
        out << std::left << std::setw(5) << ++number << std::setw(static_cast<int>(width)) << c.name
            << std::right << std::setw(9) << fixed2(c.grade)
            << std::setw(13) << fixed2(c.hours) << std::setw(11) << fixed2(c.grade * c.hours) << "\n";
    }
    out << rule << "\nTotal credits: " << fixed2(total.credits)
        << "    Quality points: " << fixed2(total.qualityPoints)
        << "\nSemester GPA: " << fixed2(total.gpa()) << " / 4.00\n";
}

void cumulative(const Summary& semester) {
    Number previous = readGrade("Previous cumulative GPA: ");
    Number hours = readCredits("Previously completed credit hours: ");
    Number result = (previous * hours + semester.qualityPoints) / (hours + semester.credits);
    std::cout << "Cumulative GPA: " << fixed2(result) << " / 4.00\n";
}

void target() {
    Number current = readGrade("Current cumulative GPA: ");
    Number completed = readCredits("Completed credit hours: ");
    Number future = readCredits("Planned credit hours: ");
    Number goal = readGrade("Target cumulative GPA: ");
    Number required = (goal * (completed + future) - current * completed) / future;
    constexpr Number tolerance = 1e-12L;
    if (required > 4 + tolerance) {
        Number best = (current * completed + 4 * future) / (completed + future);
        std::cout << "Target unreachable in the planned credits. Maximum GPA: " << fixed2(best) << "\n";
    } else if (required <= tolerance) {
        std::cout << "Minimum required GPA: 0.00. The target is already secured for these credits.\n";
    } else {
        // Round the minimum upward so a displayed target never understates the goal.
        Number minimum = std::ceil((required - tolerance) * 100) / 100;
        std::cout << "Minimum required GPA: " << fixed2(minimum) << " / 4.00\n";
    }
}

void exportSummary(const std::vector<Course>& courses) {
    const std::string path = "gpa-summary.txt";
    if (std::ifstream(path)) {
        auto answer = readLine("Replace gpa-summary.txt? [y/N] ");
        if (answer != "y" && answer != "Y") {
            std::cout << "Export cancelled.\n";
            return;
        }
    }
    std::ofstream file(path);
    printSummary(file, courses);
    file.close();
    std::cout << (file ? "Saved gpa-summary.txt.\n" : "Could not save gpa-summary.txt.\n");
}
} // namespace

int main() {
    std::vector<Course> courses;
    std::cout << "GPA CALCULATOR  /  4.0 scale\n";
    while (true) {
        std::cout << "\n1  New semester       2  Edit course\n"
                     "3  Semester summary   4  Cumulative GPA\n"
                     "5  Target GPA         6  Export summary\n"
                     "0  Exit\n";
        const int choice = readChoice("Choose an option: ", 0, 6);
        if (choice == 0) break;
        if (choice == 5) {
            target();
            continue;
        }
        if (choice == 1) {
            const int count = readChoice("Number of courses: ", 1, 1000);
            courses.clear();
            for (int i = 1; i <= count; ++i) courses.push_back(readCourse(i));
            printSummary(std::cout, courses);
            continue;
        }
        if (courses.empty()) {
            std::cout << "Enter a semester first using option 1.\n";
            continue;
        }
        if (choice == 2) {
            const int index = readChoice("Course number: ", 1, static_cast<int>(courses.size()));
            courses[index - 1] = readCourse(index);
            printSummary(std::cout, courses);
        } else if (choice == 3) {
            printSummary(std::cout, courses);
        } else if (choice == 4) {
            cumulative(summarize(courses));
        } else {
            exportSummary(courses);
        }
    }
}
