#include "mapset.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <iterator>

std::string to_lowercase(const std::string& str) {
    std::string result = str;
    std::ranges::transform(result, result.begin(),
                           [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::set<std::string> load_stopwords(std::istream& stopwords) {
    std::set<std::string> words;
    std::transform(std::istream_iterator<std::string>{stopwords},
                   std::istream_iterator<std::string>{},
                   std::inserter(words, words.end()),
                   to_lowercase);
    return words;
}

std::map<std::string, int> count_words(std::istream& document,
                                       const std::set<std::string>& stopwords) {
    std::map<std::string, int> counts;
    std::for_each(std::istream_iterator<std::string>{document},
                  std::istream_iterator<std::string>{},
                  [&](const std::string& word) {
                      const std::string lower = to_lowercase(word);
                      if (!stopwords.contains(lower)) {
                          ++counts[lower];
                      }
                  });
    return counts;
}

void output_word_counts(const std::map<std::string, int>& word_counts,
                        std::ostream& output) {
    for (const auto& [word, count] : word_counts) {
        output << word << ' ' << count << '\n';
    }
}