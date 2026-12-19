#include "CampusSort.h"
#include <cstddef>

namespace {

using Rooms = std::vector<RoomRecord>;
using Size = std::size_t;

// Compare location first, then numeric room ID.
bool comesBeforeOrEqual(const RoomRecord& a, const RoomRecord& b) {
    if (a.location != b.location) {
        return a.location < b.location;
    }
    return a.id <= b.id;
}

// Recursively sort and merge two ranges.
void mergeRange(Rooms& rooms, Rooms& buffer, Size first, Size last) {
    if (last - first < 2) {
        return;
    }

    const Size mid = first + (last - first) / 2;

    mergeRange(rooms, buffer, first, mid);
    mergeRange(rooms, buffer, mid, last);

    Size left = first;
    Size right = mid;
    Size out = first;

    while (left < mid && right < last) {
        if (comesBeforeOrEqual(rooms[left], rooms[right])) {
            buffer[out++] = rooms[left++];
        } else {
            buffer[out++] = rooms[right++];
        }
    }

    // Copy remaining records from the left range.
    while (left < mid) {
        buffer[out++] = rooms[left++];
    }

    // Copy remaining records from the right range.
    while (right < last) {
        buffer[out++] = rooms[right++];
    }

    // Copy the merged records back to the original vector.
    for (Size i = first; i < last; ++i) {
        rooms[i] = buffer[i];
    }
}

} // namespace

void sortRooms(std::vector<RoomRecord>& rooms) {
    Rooms buffer(rooms.size());
    mergeRange(rooms, buffer, 0, rooms.size());
}
