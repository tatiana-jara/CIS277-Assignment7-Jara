#pragma once

#include <string>
#include <vector>

struct RoomRecord
{
    unsigned id;
    std::string location;
};

void sortRooms(std::vector<RoomRecord>& rooms);
