#ifndef GANTTENTRY_H
#define GANTTENTRY_H

#include <iostream>
#include <string>

#include "Enums.h"
#include "TimeSlice.h"

class Process;
class Scheduler;

// Stores one process's execution interval and its timeline status.
class GanttEntry {
 private:
  int entryId;
  Process* process;  // Refers to a process managed by the operating system.
  Scheduler* scheduler;  // Refers to the scheduler used for this entry.
  TimeSlice slice;
  EntryStatus status;
  static int totalEntries;

 public:
  GanttEntry();
  GanttEntry(int entryId, Process* process, Scheduler* scheduler,
             TimeSlice slice, EntryStatus status);
  ~GanttEntry();

  int getEntryId() const;
  Process* getProcess() const;
  Scheduler* getScheduler() const;
  TimeSlice getSlice() const;
  EntryStatus getStatus() const;
  static int getTotalEntries();

  void setEntryId(int id);
  void setProcess(Process* process);
  void setScheduler(Scheduler* scheduler);
  void setSlice(TimeSlice slice);
  void setStatus(EntryStatus status);

  int calculateDuration() const;
  void extendTo(int endTick);
  void markFinished();
  void markPreempted();
  bool operator==(const GanttEntry& otherEntry) const;
  bool operator>(const GanttEntry& otherEntry) const;
  friend std::ostream& operator<<(std::ostream& out, const GanttEntry& entry);
};

#endif  // GANTTENTRY_H