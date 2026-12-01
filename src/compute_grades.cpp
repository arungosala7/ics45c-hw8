#include "compute_grades.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <stdexcept>
#include <vector>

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
}

void Student::compute_hw_avg() {
}

void Student::compute_course_score() {
}

void Student::compute_grade() {
}

std::strong_ordering Student::operator<=>(const Student& other) const {
    return std::strong_ordering::equal;
}

bool Student::operator==(const Student& other) const {
    return true;
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
    out << s.first_name << " | " << s.last_name
        << " | quizzes " << s.quiz.size()
        << " | hw " << s.hw.size()
        << " | final " << s.final_score << '\n';
    return out;
}

void Gradebook::compute_grades() {
}

void Gradebook::sort() {
}

void Gradebook::validate() const {
    std::ranges::for_each(students, [](const Student& s) { s.validate(); });
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
    std::ranges::for_each(b.students, [&](const Student& s) { out << s; });
    return out;
}