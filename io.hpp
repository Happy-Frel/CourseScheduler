#pragma once

#include <string>
#include <vector>
#include "model.hpp"

bool readInput(const std::string& folder,
               std::vector<Course>& courses,
               std::vector<Teacher>& teachers,
               std::vector<Class>& classes,
               std::vector<Room>& rooms,
               std::vector<std::string>& slotIds);

void writeOutput(const std::string& path, std::vector<Schedule> schedules);
