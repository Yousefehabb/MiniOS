#include "GanttEntry.h"

#include <iostream>
#include <string>

#include "Enums.h"
#include "Process.h"
#include "Scheduler.h"
#include "TimeSlice.h"

using namespace std;

int GanttEntry::totalEntries = 0;

// Creates a timeline entry with no process or scheduler attached.
GanttEntry::GanttEntry()
    : entryId(0),
      process(nullptr),
      scheduler(nullptr),
      slice(0, 0),
      status(EntryStatus::RUNNING) {
  totalEntries++;
}

// Creates an entry for a process's time on a scheduler.
GanttEntry::GanttEntry(int entryId, Process* process, Scheduler* scheduler,
                       TimeSlice slice, EntryStatus status)
    : entryId(entryId),
      process(process),
      scheduler(scheduler),
      slice(slice),
      status(status) {
  totalEntries++;
}

// Updates the count when this entry is removed.
GanttEntry::~GanttEntry() { totalEntries--; }

// Returns this entry's ID.
int GanttEntry::getEntryId() const { return entryId; }

// Returns the process linked to this entry.
Process* GanttEntry::getProcess() const { return process; }

// Returns the scheduler linked to this entry.
Scheduler* GanttEntry::getScheduler() const { return scheduler; }

// Returns a copy of this entry's time interval.
TimeSlice GanttEntry::getSlice() const { return slice; }

// Returns the current entry status.
EntryStatus GanttEntry::getStatus() const { return status; }

// Returns the number of entries currently counted.
int GanttEntry::getTotalEntries() { return totalEntries; }

// Changes this entry's ID.
void GanttEntry::setEntryId(int id) { entryId = id; }

// Changes the process linked to this entry.
void GanttEntry::setProcess(Process* process) { this->process = process; }

// Changes the scheduler linked to this entry.
void GanttEntry::setScheduler(Scheduler* scheduler) {
  this->scheduler = scheduler;
}

// Replaces the time interval.
void GanttEntry::setSlice(TimeSlice slice) { this->slice = slice; }

// Changes the entry status.
void GanttEntry::setStatus(EntryStatus status) { this->status = status; }

// Returns the length of this entry's time interval.
int GanttEntry::calculateDuration() const { return slice.getDuration(); }

// Extends this entry to the given end tick.
void GanttEntry::extendTo(int endTick) { slice.setEndTick(endTick); }

// Marks the entry as finished.
void GanttEntry::markFinished() { status = EntryStatus::FINISHED; }

// Marks the entry as preempted.
void GanttEntry::markPreempted() { status = EntryStatus::PREEMPTED; }

// Matches entries that refer to the same process and time interval.
bool GanttEntry::operator==(const GanttEntry& otherEntry) const {
  if (process == otherEntry.process && slice == otherEntry.slice) {
    return true;
  } else {
    return false;
  }
}

// Checks whether this entry lasted longer than another entry.
bool GanttEntry::operator>(const GanttEntry& otherEntry) const {
  if (calculateDuration() > otherEntry.calculateDuration()) {
    return true;
  } else {
    return false;
  }
}

// Prints the process, interval, status, and scheduler for an entry.
ostream& operator<<(ostream& out, const GanttEntry& entry) {
  string processName = "NONE";
  string schedulerName = "UNKNOWN";
  if (entry.process != nullptr) {
    processName = entry.process->getProcessName();
  }
  if (entry.scheduler != nullptr) {
    schedulerName = entry.scheduler->getSchedulerName();
  }
  out << "\nEntry Info: " << endl;
  out << "Process Name: " << processName << endl;
  out << "Process TimeSlice: " << entry.slice.toString() << endl;
  out << "Process Status: " << entryStatusToString(entry.status) << endl;
  out << "Scheduler Name: " << schedulerName << endl;
  return out;
}