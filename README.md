# CIS277-Assignment7-Jara
Assignment 7: Campus Directory Sorting — Merge Sort or Heapsort

# Assignment 7: Campus Directory Sorting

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
