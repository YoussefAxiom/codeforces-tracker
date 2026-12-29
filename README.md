# Codeforces Progress Tracker

A console program in C++ that reads a CSV file of solved Codeforces problems and prints progress statistics.

## What it does

- Reads a CSV file (default `solved.csv`) and finds the `name`, `rating` and `tags` columns in the header, in any order.
- Skips a line that cannot be read and says how many lines were skipped.
- Prints:
  - total solved problems
  - average rating (rated problems only)
  - a table of solved problems per rating, with a small bar
  - a table of solved problems per tag, from the most solved tag to the least
- Problems with no rating are counted as `unrated`.
- Tags can be separated by `;` or `/`.

## How to build and run

You need a C++ compiler. With g++:

```bash
g++ -std=c++17 main.cpp -o tracker
./tracker
```

It asks for the file name; press Enter to use `solved.csv`.

## CSV format

```csv
name,rating,tags
Watermelon,800,math;brute force
Petya and Strings,800,implementation;strings
Theatre Square,1000,math
```

The file that comes with the program has 12 sample rows. Replace them with your own solved problems.

## What I learned

- Reading a CSV with `getline` and `splitLine`, and finding columns by their header name instead of their position.
- Counting with `map`: `map<int, int>` for ratings and `map<string, int>` for tags.
- Sorting a `vector` of pairs with a lambda comparator, so the most solved tags come first.
- Printing a simple bar chart from counts, and handling the edge cases (empty file, missing columns, bad lines, no rated problems).

## Interview question

**Why read the CSV header instead of assuming the columns are in a fixed order?**

Because a real export can reorder or add columns, and a fixed-order parser silently reads the wrong field instead of failing. Reading the header once and mapping each name to its index makes the program work with any column order and makes a missing column an error you can see.

