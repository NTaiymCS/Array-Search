# Array Search Comparison

A C program that compares linear search with binary search using the same input values.

The program reads a list of integers, makes a sorted copy, and then searches for each requested value in both arrays. It prints whether each value was found and how many comparisons each search performed.

## Build

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o array-search
```

## Run

```bash
./array-search
```

Enter the array values first, ending that list with `-999`. Then enter the values to search for, also ending with `-999`.

The linear search uses the original input order. The binary search uses the sorted copy.