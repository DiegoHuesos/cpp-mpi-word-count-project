#pragma once

#include <array>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace words_bag {

constexpr int book_count = 6;
using BookNames = std::array<std::string, book_count>;

inline BookNames book_names(char* argv[]) {
    BookNames names;
    for (int book = 0; book < book_count; ++book) {
        names[book] = argv[book + 1];
    }
    return names;
}

inline std::vector<std::string> read_vocabulary(const std::string& path) {
    std::ifstream input(path);
    int size = 0;
    if (!(input >> size) || size <= 0) {
        throw std::runtime_error("Invalid vocabulary size in " + path);
    }

    std::vector<std::string> vocabulary(size);
    for (auto& word : vocabulary) {
        if (!(input >> word)) {
            throw std::runtime_error("Incomplete vocabulary in " + path);
        }
    }
    return vocabulary;
}

inline std::vector<int> count_words(const std::string& book,
                                    const std::vector<std::string>& vocabulary) {
    const std::string path = "Books/" + book;
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Cannot open " + path);
    }

    std::map<std::string, int> counts;
    for (const auto& word : vocabulary) {
        counts.emplace(word, 0);
    }

    std::string line;
    while (std::getline(input, line)) {
        std::size_t start = 0;
        while (start < line.size()) {
            const auto end = line.find(',', start);
            const auto word = counts.find(line.substr(start, end - start));
            if (word != counts.end()) {
                ++word->second;
            }
            if (end == std::string::npos) {
                break;
            }
            start = end + 1;
        }
    }
    if (input.bad()) {
        throw std::runtime_error("Cannot read " + path);
    }

    std::vector<int> result;
    result.reserve(vocabulary.size());
    for (const auto& word : vocabulary) {
        result.push_back(counts.at(word));
    }
    return result;
}

inline void write_counts(const std::string& path, const BookNames& names,
                         const std::vector<std::string>& vocabulary,
                         const std::vector<int>& counts) {
    std::ofstream output(path);
    output << "Palabras,";
    for (const auto& name : names) {
        output << name << ',';
    }
    output << '\n';

    for (std::size_t word = 0; word < vocabulary.size(); ++word) {
        output << vocabulary[word] << ',';
        for (int book = 0; book < book_count; ++book) {
            output << counts[book * vocabulary.size() + word] << ',';
        }
        output << '\n';
    }
    output.close();
    if (!output) {
        throw std::runtime_error("Cannot write " + path);
    }
}

}  // namespace words_bag
