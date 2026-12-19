#include "CampusSort.h"
#include <iostream>

using Rooms = std::vector<RoomRecord>;

bool check(const char* label, Rooms input, const Rooms& expected) {
    sortRooms(input);

    if (input.size() != expected.size()) {
        std::cout << "FAIL: " << label << " - incorrect size\n";
        return false;
    }

    for (std::size_t i = 0; i < expected.size(); ++i) {
        if (input[i].id != expected[i].id ||
            input[i].location != expected[i].location) {
            std::cout << "FAIL: " << label
                      << " - incorrect record at index " << i << '\n';
            return false;
        }
    }

    std::cout << "PASS: " << label << '\n';
    return true;
}

int main() {
    int failed = 0;

    // Test 1: Campus directory example.
    failed += !check(
        "Campus directory example",
        {{24, "Computer Lab"}, {31, "Library"},
         {17, "Tutoring"}, {10, "Library"}, {11, "Cafeteria"}},
        {{11, "Cafeteria"}, {24, "Computer Lab"},
         {10, "Library"}, {31, "Library"}, {17, "Tutoring"}}
    );

    // Test 2: Empty vector.
    failed += !check("Empty vector", {}, {});

    // Test 3: One room.
    failed += !check(
        "One room",
        {{15, "Gym"}},
        {{15, "Gym"}}
    );

    // Test 4: Already sorted.
    failed += !check(
        "Already sorted",
        {{5, "Advising"}, {8, "Library"}, {20, "Tutoring"}},
        {{5, "Advising"}, {8, "Library"}, {20, "Tutoring"}}
    );

    // Test 5: Reverse-sorted input.
    failed += !check(
        "Reverse sorted",
        {{20, "Tutoring"}, {8, "Library"}, {5, "Advising"}},
        {{5, "Advising"}, {8, "Library"}, {20, "Tutoring"}}
    );

    // Test 6: Empty location, ID zero, and repeated names.
    failed += !check(
        "Empty name and ID zero",
        {{12, "Science Lab"}, {7, ""},
         {0, "Admissions"}, {3, "Science Lab"}},
        {{7, ""}, {0, "Admissions"},
         {3, "Science Lab"}, {12, "Science Lab"}}
    );

    if (failed == 0) {
        std::cout << "\nAll student tests passed.\n";
    } else {
        std::cout << "\n" << failed << " test(s) failed.\n";
    }

    return failed == 0 ? 0 : 1;
}
