#include "compute_grades.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <utility>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <stdexcept>
#include <vector>
#include <tuple>

std::istream& operator>>(std::istream& in, Student& s) {
    std::string line;
    bool read_any = false;

    while (std::getline(in, line)) {
        if (line.empty()) {
            if (read_any) {
                break;
            }
            continue;
        }
        read_any = true;

        std::istringstream words{line};
        std::string keyword;
        words >> keyword;

        if (keyword == "Name") {
            words >> s.first_name;
            std::getline(words >> std::ws, s.last_name);
        } else if (keyword == "Quiz") {
            s.quiz.assign(std::istream_iterator<int>{words},
                          std::istream_iterator<int>{});
        } else if (keyword == "HW") {
            s.hw.assign(std::istream_iterator<int>{words},
                        std::istream_iterator<int>{});
        } else if (keyword == "Final") {
            words >> s.final_score;
        }
    }

    if (read_any && in.eof()) {
        in.clear(std::ios::eofbit);
    }
    return in;
}

std::istream& operator>>(std::istream& in, Gradebook& b) {
    Student s;
    while (in >> s) {
        b.students.push_back(s);
        s = Student{};
    }
    return in;
}

void Student::validate() const {
    const auto invalid = [](int score) { return score < 0 || score > 100; };

    const auto check = [&](const std::vector<int>& scores) {
        const auto bad = std::ranges::find_if(scores, invalid);
        if (bad != scores.end()) {
            throw std::domain_error("Error: invalid percentage " + std::to_string(*bad));
        }
    };

    check(quiz);
    check(hw);

    const int final_int = static_cast<int>(final_score);
    if (invalid(final_int)) {
        throw std::domain_error("Error: invalid percentage " + std::to_string(final_int));
    }
}

void Student::compute_quiz_avg() {
    if (quiz.empty()) {
        quiz_avg = 0.0;
        return;
    }
    if (quiz.size() == 1) {
        quiz_avg = quiz.front();
        return;
    }
    const int total = std::accumulate(quiz.begin(), quiz.end(), 0);
    const int lowest = std::ranges::min(quiz);
    quiz_avg = static_cast<double>(total - lowest) / (quiz.size() - 1);
}

void Student::compute_hw_avg() {
    if (hw.empty()) {
        hw_avg = 0.0;
        return;
    }
    const int total = std::accumulate(hw.begin(), hw.end(), 0);
    hw_avg = static_cast<double>(total) / hw.size();
}

void Student::compute_course_score() {
    course_score = static_cast<int>(
        std::round(0.4 * quiz_avg + 0.3 * hw_avg + 0.3 * final_score));
}

void Student::compute_grade() {
    compute_quiz_avg();
    compute_hw_avg();
    compute_course_score();

    static const std::vector<std::pair<int, std::string>> bands{
        {97, "A+"}, {93, "A"}, {90, "A-"},
        {87, "B+"}, {83, "B"}, {80, "B-"},
        {77, "C+"}, {73, "C"}, {70, "C-"},
        {67, "D+"}, {63, "D"}, {60, "D-"},
        {0, "F"}};

    const auto band = std::ranges::find_if(
        bands, [&](const auto& b) { return course_score >= b.first; });
    course_grade = band->second;
}

std::strong_ordering Student::operator<=>(const Student& other) const {
    return std::tie(last_name, first_name) <=> std::tie(other.last_name, other.first_name);
}

bool Student::operator==(const Student& other) const {
    return std::tie(last_name, first_name) == std::tie(other.last_name, other.first_name);
}
std::ostream& operator<<(std::ostream& out, const Student& s) {
    out << std::left
        << std::setw(8) << "Name:" << s.first_name << ' ' << s.last_name << '\n'
        << std::setw(8) << "HW Ave:" << s.hw_avg << '\n'
        << std::setw(8) << "QZ Ave:" << s.quiz_avg << '\n'
        << std::setw(8) << "Final:" << s.final_score << '\n'
        << std::setw(8) << "Total:" << s.course_score << '\n'
        << std::setw(8) << "Grade:" << s.course_grade << '\n'
        << '\n';
    return out;
}
void Gradebook::compute_grades() {
    std::ranges::for_each(students, [](Student& s) { s.compute_grade(); });
}

void Gradebook::sort() {
    std::ranges::sort(students);
}

void Gradebook::validate() const {
    std::ranges::for_each(students, [](const Student& s) { s.validate(); });
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
    std::ranges::for_each(b.students, [&](const Student& s) { out << s; });
    return out;
}