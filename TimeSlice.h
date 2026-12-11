#ifndef TIMESLICE_H
#define TIMESLICE_H

#include <iostream>
#include <string>

// Stores the start and end ticks for one part of the timeline.
class TimeSlice {
 private:
  int startTick;
  int endTick;

 public:
  TimeSlice();
  TimeSlice(int startTick, int endTick);
  int getDuration() const;
  bool isValid() const;
  bool operator==(const TimeSlice& otherTime) const;
  std::string toString() const;
  void setStartTick(int startTick);
  void setEndTick(int endTick);
  int getStartTick() const;
  int getEndTick() const;
};

#endif  // TIMESLICE_H