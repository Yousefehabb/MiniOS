#include "TimeSlice.h"

#include <iostream>
#include <string>

using namespace std;

// Creates an empty time interval starting at zero.
TimeSlice::TimeSlice() : startTick(0), endTick(0) {}

// Creates a time interval with the given boundaries.
TimeSlice::TimeSlice(int startTick, int endTick)
    : startTick(startTick), endTick(endTick) {}

// Returns the difference between the end and start ticks.
int TimeSlice::getDuration() const { return endTick - startTick; }

// Checks that the interval starts at zero or later and has positive length.
bool TimeSlice::isValid() const {
  if (startTick >= 0 && endTick > startTick) {
    return true;
  } else {
    return false;
  }
}

// Checks whether both time boundaries match another interval.
bool TimeSlice::operator==(const TimeSlice& otherTime) const {
  if (startTick == otherTime.startTick && endTick == otherTime.endTick) {
    return true;
  } else {
    return false;
  }
}

// Formats the interval for display.
string TimeSlice::toString() const {
  return "[" + to_string(startTick) + ", " + to_string(endTick) + ")";
}

// Changes the starting tick.
void TimeSlice::setStartTick(int startTick) { this->startTick = startTick; }

// Changes the ending tick.
void TimeSlice::setEndTick(int endTick) { this->endTick = endTick; }

// Returns the starting tick.
int TimeSlice::getStartTick() const { return startTick; }

// Returns the ending tick.
int TimeSlice::getEndTick() const { return endTick; }