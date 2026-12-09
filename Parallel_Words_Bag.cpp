#include "Words_Bag.h"

#include <iostream>
#include <mpi.h>

int main(int argc, char* argv[]) {
    using namespace words_bag;
    MPI_Init(&argc, &argv);

    int rank = 0;
    int size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (argc != book_count + 2 || size != book_count) {
        if (rank == 0) {
            std::cerr << "Usage: mpiexec -n " << book_count << ' ' << argv[0]
                      << " <six book filenames> <vocabulary>\n";
        }
        MPI_Finalize();
        return 1;
    }

    const auto names = book_names(argv);
    MPI_Barrier(MPI_COMM_WORLD);
    const double start = MPI_Wtime();

    int local_failure = 0;
    std::vector<std::string> vocabulary;
    std::vector<int> local_counts;
    try {
        vocabulary = read_vocabulary(argv[book_count + 1]);
        local_counts = count_words(names[rank], vocabulary);
    } catch (const std::exception& error) {
        std::cerr << "Rank " << rank << ": " << error.what() << '\n';
        local_failure = 1;
    }

    int failed = 0;
    MPI_Allreduce(&local_failure, &failed, 1, MPI_INT, MPI_MAX, MPI_COMM_WORLD);
    if (failed) {
        MPI_Finalize();
        return 1;
    }

    const int word_count = static_cast<int>(vocabulary.size());
    std::vector<int> all_counts;
    if (rank == 0) {
        all_counts.resize(book_count * vocabulary.size());
    }
    MPI_Gather(local_counts.data(), word_count, MPI_INT,
               all_counts.data(), word_count, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        try {
            write_counts("parallel_output.csv", names, vocabulary, all_counts);
            std::cout << "Execution time: " << (MPI_Wtime() - start) * 1000
                      << " ms\n";
        } catch (const std::exception& error) {
            std::cerr << error.what() << '\n';
            failed = 1;
        }
    }

    MPI_Bcast(&failed, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Finalize();
    return failed;
}
