# Assignment 7: Campus Directory Sorting

## Student

Tatiana Jara

## Initial Plan and Prediction

I plan to implement Merge Sort using the divide-and-conquer approach. The vector will be divided into smaller ranges, which will be sorted recursively and merged back together.

I will compare the location names first in ascending, case-sensitive order. If two records have the same location name, I will compare their numeric room IDs in ascending order.

I will use a reusable temporary vector to merge the records while keeping each room ID with its original location.

### Predicted Order

| Room ID | Location |
| --- | --- |
| 11 | Cafeteria |
| 24 | Computer Lab |
| 10 | Library |
| 31 | Library |
| 17 | Tutoring |

Predicted ID order: 11, 24, 10, 31, 17.

## Implementation

This assignment uses Merge Sort to sort campus room records by location name and then by numeric room ID.

The implementation uses a recursive mergeRange function, a comparison helper, and one reusable temporary vector. Each record is copied as a complete object to preserve its original ID and location.

## Build and Run

A C++23-capable GCC compiler and Python 3 are required.

### Directory Demonstration

Compile:
```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
```

Run:
```bash
./directory_demo
```

### Student Tests

Compile:
```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
```

Run:
```bash
./student_tests
```

### Public Validator

```bash
python validate.py
```

On Windows PowerShell, use `.\directory_demo.exe` and `.\student_tests.exe` to run the compiled programs.

The programs were compiled and executed using GitHub Actions on Ubuntu 24.04. The additional `student_checks.yml` workflow runs the demonstration and student tests separately from the instructor's public validator.

## Test Results

### Directory Demonstration

The actual output matches the initial prediction.

### Student Tests

| Test | Expected ID Order | Actual ID Order | Result |
| --- | --- | --- | --- |
| Campus directory example | 11, 24, 10, 31, 17 | 11, 24, 10, 31, 17 | PASS |
| Empty vector | Empty | Empty | PASS |
| One room | 15 | 15 | PASS |
| Already sorted | 5, 8, 20 | 5, 8, 20 | PASS |
| Reverse sorted | 5, 8, 20 | 5, 8, 20 | PASS |
| Empty name and ID zero | 7, 0, 3, 12 | 7, 0, 3, 12 | PASS |

Each test checks the vector size, room IDs, and location names.

All six student tests passed in GitHub Actions.

### Public Validator Results

| Public Test | Result |
| --- | --- |
| Empty | PASS |
| Singleton | PASS |
| Two out of order | PASS |
| Campus directory | PASS |
| Same location, numeric IDs | PASS |
| Case, prefixes, and an empty location | PASS |
| Already sorted | PASS |
| Reverse sorted | PASS |

All eight public tests passed in GitHub Actions.

## Analysis Questions

### 1. Trace one step. For merge sort, show two sorted runs from your example, each choice between their front records, and the merged run. For heapsort, show the built max-heap by ID, then show the vector after the first extraction and sift-down. Mark the boundary of the remaining heap. Explain why your pictured step preserves the algorithm’s ordering rule.

After recursively sorting the two ranges, the final merge starts with the following sorted runs:

Left run:
- 24 - Computer Lab
- 31 - Library

Right run:
- 11 - Cafeteria
- 10 - Library
- 17 - Tutoring

| Step | Left Front | Right Front | Selected ID |
| --- | --- | --- | --- |
| 1 | 24 - Computer Lab | 11 - Cafeteria | 11 |
| 2 | 24 - Computer Lab | 10 - Library | 24 |
| 3 | 31 - Library | 10 - Library | 10 |
| 4 | 31 - Library | 17 - Tutoring | 31 |
| 5 | Empty | 17 - Tutoring | 17 |

Merged run: 11, 24, 10, 31, 17.

At each step, the smaller front record is selected according to the comparison rules. When the left range becomes empty, the remaining record from the right range is copied into the buffer. This preserves the sorted order because both input ranges are already sorted.

### 2. Explain the tie. Suppose the visitor asks for ordering by location only, and the two Library records arrive as ID 31 followed by ID 10. What would a stable sort guarantee here? Does your chosen algorithm guarantee that behavior with a location-only comparison? Explain why the two-key specification for your submitted program places ID 10 first.

A stable sorting algorithm preserves the original relative order of records with equal comparison keys. If the comparison used only the location name, Library ID 31 would remain before Library ID 10 because ID 31 appeared first in the original input.
My Merge Sort implementation guarantees this behavior when using a location-only comparison that selects the left record first when names are equal.
However, the assignment requires two comparison keys. When the location names are equal, the numeric room ID determines the order. Therefore, ID 10 appears before ID 31.

### 3. Account for the cost. For n records, explain the worst-case number of record comparisons and the extra storage used by your implementation, including any recursive stack. Count a record comparison as one operation. Point to the loops or calls that produce those bounds.

The worst-case number of record comparisons is O(n log n).
The two recursive calls in mergeRange divide the vector into smaller ranges, producing O(log n) recursion levels.
The first while loop compares the front records of the two sorted ranges. Merging a range of m records requires at mostn m - 1 record comparisons.
Each recursion level processes at most n records, giving O(n) comparisons per level and O(n log n) comparisons in the worst case.
The remaining while loops copy records without performing additional record comparisons.
The reusable buffer requires O(n) extra record storage.
The recursive calls require O(log n) stack space.
The total auxiliary space complexity is O(n), measured in record slots and recursion frames.

### 4. Connect to Assignment 6. Why is a lookup by room ID useful at a front desk, while a directory printed in hash-bucket order could be awkward for a visitor browsing by location?

In Assignment 6, the hash table provides a useful way to look up a location when a visitor knows the room ID. However, hash-bucket order depends on the hash function, not the alphabetical order of location names.
This can make browsing the directory difficult for visitors who know the location name but do not know its room ID.
Sorting the directory snapshot by location name makes the printed directory easier to read without changing the original hash table.

## References and Code Attribution

- Instructor's Assignment 7 Merge Sort example.
- L19-C: Sorting Algorithms - Merge Sort.
- L19-A: Sorting Algorithms and Concept.
- Instructor-provided CampusSort.h and public validator.

The Merge Sort example was adapted from numeric values to RoomRecord objects. A comparison helper was added to compare location names and numeric room IDs.
The student test helper was adapted from the instructor's public test structure, with additional test cases to meet the assignment requirements.

## AI Use

I used ChatGPT to help me understand Merge Sort and adapt the instructor's example to room records.

For example, ChatGPT helped me understand how the merge process selects records from two sorted ranges, handles remaining records, and compares room IDs when location names are equal.

I verified the results by running the directory demonstration, six student tests, and eight instructor-provided public tests in GitHub Actions. All tests passed, and the directory output matched the expected order.
