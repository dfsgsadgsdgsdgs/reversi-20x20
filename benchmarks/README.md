# Historical timing data

The two CSVs contain only numeric measurements, with English column names. No names, timestamps, account identifiers, player logs or original document metadata are included.

| File | Records | Coverage |
| --- | ---: | --- |
| `historical-archive-depth1.csv` | 396 | Depth 1; occupied cells 4–399 |
| `historical-extracted-snapshot.csv` | 440 | Depth 1: 396 records; depth 2: 44 records (occupied cells 4–47) |

These are separate saved snapshots; they are not pooled or treated as independent experimental replicates. The second snapshot has incomplete depth-2 coverage. The historical source files used a misleading `Czas_s` (seconds) CSV header, but the AI implementation computes `(clock() - start) / CLOCKS_PER_SEC * 1000.0` and writes rounded integer milliseconds. The final source corrects the header to `Czas_ms`. The exported field `decision_time_ms` therefore reflects the units used by the source implementation, without rescaling values.

Timing starts after generating the root legal moves and ends after evaluating all candidate moves, before executing the selected move. The recorded occupied-cell count is from before that move. The meaning of `clock()` varies by runtime, and the original compiler flags, machine configuration, load conditions and exact run provenance were not established. The data must not be used to claim a current performance baseline, a speedup or a benchmark result for the final portfolio build.

To collect new data, build the program in Release mode, run it from a writable directory and choose option `4`. Start with search depth `1`. The program rewrites its working-directory `pomiary_czasu.csv`; the archived datasets in this directory are not modified by the program.
