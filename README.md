# C++ MPI Word Count

I built this project with Isaías Jesús García Moreno for ITAM’s Parallel and Cloud Computing course. It compares sequential and parallel implementations of a bag-of-words algorithm on six books by Charles Dickens and William Shakespeare. The output records how many times each vocabulary word appears in each book.

## What is MPI?

MPI stands for **Message Passing Interface**. It is a standard for communication between processes that each have their own memory. A process has a numeric ID called a *rank*. MPI provides collective operations to coordinate the processes and exchange their results. This project uses Microsoft MPI on Windows. [MPI Forum standard](https://www.mpi-forum.org/docs/mpi-4.1/mpi41-report/mpi41-report.htm)

## How the parallel implementation works

The sequential program counts all six books in one process. The MPI program runs the same counting routine concurrently, with one process per book.

1. `mpiexec -n 6` starts six copies of the program. Each rank uses its index from 0 to 5 to select a book from the argument list.
2. Each rank reads the same vocabulary file and counts the comma-separated tokens in its assigned book. It produces a vector containing one count per vocabulary word.
3. `MPI_Allreduce` checks for failures across all ranks before collection. If any rank could not read its input, the entire run exits with an error.
4. `MPI_Gather` collects the six vectors in rank order at rank 0. Rank 0 writes the CSV with one row per vocabulary word and one column per book. [MPI Gather specification](https://www.mpi-forum.org/docs/mpi-5.0/mpi50-report/node124.htm)

## Project structure

| Path | Purpose |
| --- | --- |
| [Serial_Words_Bag.cpp](Serial_Words_Bag.cpp) | Counts the six books sequentially and writes `serial_output.csv`. |
| [Parallel_Words_Bag.cpp](Parallel_Words_Bag.cpp) | Assigns books to MPI ranks, aggregates results, and writes `parallel_output.csv`. |
| [Words_Bag.h](Words_Bag.h) | Shared vocabulary parsing, token counting, and CSV serialization. |
| [Books/](Books/) and [vocabulario.csv](vocabulario.csv) | Six tokenized books and the vocabulary used by both programs. The vocabulary file begins with the number of entries. |
| [run_serial.bat](run_serial.bat) and [run_parallel.bat](run_parallel.bat) | Run the compiled programs with matching inputs. |
| [Experiment notebook](computo_paralelo_bolsa_de_palabras.ipynb) | Records the original coursework experiment. |

## Build on Windows

Install 64-bit MinGW-w64 with `g++`, the Microsoft MPI Runtime with `mpiexec`, and the Microsoft MPI SDK. The commands use the SDK’s `MSMPI_INC` and `MSMPI_LIB64` environment variables. Run them in PowerShell from the repository root.

~~~powershell
New-Item -ItemType Directory -Force build | Out-Null

g++ -std=c++17 -O2 -Wall -Wextra Serial_Words_Bag.cpp -o build/Serial_Words_Bag.exe
if ($LASTEXITCODE -ne 0) { throw 'Sequential build failed' }

g++ -std=c++17 -O2 -Wall -Wextra "-I$env:MSMPI_INC" Parallel_Words_Bag.cpp "$env:MSMPI_LIB64/msmpi.lib" -o build/Parallel_Words_Bag.exe
if ($LASTEXITCODE -ne 0) { throw 'MPI build failed' }
~~~

## Run and validate

The scripts use the same six books in the same order. Running them from the repository root overwrites the two output CSVs.

~~~powershell
.\run_serial.bat
if ($LASTEXITCODE -ne 0) { throw 'Sequential run failed' }

.\run_parallel.bat
if ($LASTEXITCODE -ne 0) { throw 'MPI run failed' }

$serial = (Get-FileHash serial_output.csv).Hash
$parallel = (Get-FileHash parallel_output.csv).Hash
if ($serial -ne $parallel) { throw 'Word counts differ' }
"Identical CSV files: $serial"
~~~

The bundled inputs produced identical CSVs in ten paired runs. An independent Python calculation confirmed all 90,984 counts across 15,164 vocabulary entries and six books.

## Benchmark timing

Both programs report milliseconds from reading the vocabulary through writing the CSV. MPI timing starts after initialization and synchronization, and includes communication between ranks. Run each implementation ten times with the same inputs on the same machine, then divide the mean sequential time by the mean MPI time to calculate speedup. In one local Windows run of that experiment, the means were 87.55 ms sequential and 37.99 ms with MPI, a 2.30× speedup for these inputs on that machine.
