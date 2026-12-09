#include "Words_Bag.h"

#include <chrono>
#include <iostream>

int main(int argc, char* argv[]) {
    using namespace words_bag;
    if (argc != book_count + 2) {
        std::cerr << "Usage: " << argv[0] << " <six book filenames> <vocabulary>\n";
        return 1;
    }

    try {
        const auto names = book_names(argv);
        const auto start = std::chrono::steady_clock::now();
        const auto vocabulary = read_vocabulary(argv[book_count + 1]);
        std::vector<int> counts;
        counts.reserve(book_count * vocabulary.size());
        for (const auto& name : names) {
            const auto book_counts = count_words(name, vocabulary);
            counts.insert(counts.end(), book_counts.begin(), book_counts.end());
        }

        write_counts("serial_output.csv", names, vocabulary, counts);
        const std::chrono::duration<double, std::milli> elapsed =
            std::chrono::steady_clock::now() - start;
        std::cout << "Execution time: " << elapsed.count() << " ms\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
