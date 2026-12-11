#ifndef ENUMS_H
#define ENUMS_H

#include <string>

// Describes the current stage of a process.
enum class ProcessState { NEW, READY, RUNNING, TERMINATED };

// Groups processes by their general type.
enum class ProcessClass { INTERACTIVE, BATCH, SYSTEM };

// Lists the scheduler types available in MiniOS.
enum class SchedulerType { PRIORITY, AGING_PRIORITY };

// Describes what happened to a timeline entry.
enum class EntryStatus { RUNNING, PREEMPTED, FINISHED };

// Converts a process state to the text shown by the program.
inline std::string processStateToString(ProcessState processState) {
  switch (processState) {
    case ProcessState::NEW:
      return "NEW";
    case ProcessState::READY:
      return "READY";
    case ProcessState::RUNNING:
      return "RUNNING";
    case ProcessState::TERMINATED:
      return "TERMINATED";
  }
  return "UNKNOWN";
}

// Converts text to a state, using NEW when the text is unknown.
inline ProcessState stringToProcessState(const std::string& text) {
  if (text == "NEW") {
    return ProcessState::NEW;
  }
  if (text == "READY") {
    return ProcessState::READY;
  }
  if (text == "RUNNING") {
    return ProcessState::RUNNING;
  }
  if (text == "TERMINATED") {
    return ProcessState::TERMINATED;
  }
  return ProcessState::NEW;
}

// Converts a process class to the text shown by the program.
inline std::string processClassToString(ProcessClass processClass) {
  switch (processClass) {
    case ProcessClass::INTERACTIVE:
      return "INTERACTIVE";
    case ProcessClass::BATCH:
      return "BATCH";
    case ProcessClass::SYSTEM:
      return "SYSTEM";
  }
  return "UNKNOWN";
}

// Converts text to a process class, defaulting to INTERACTIVE.
inline ProcessClass stringToProcessClass(const std::string& text) {
  if (text == "INTERACTIVE") {
    return ProcessClass::INTERACTIVE;
  }
  if (text == "BATCH") {
    return ProcessClass::BATCH;
  }
  if (text == "SYSTEM") {
    return ProcessClass::SYSTEM;
  }
  return ProcessClass::INTERACTIVE;
}

// Converts a scheduler type to its text name.
inline std::string schedulerTypeToString(SchedulerType schedulerType) {
  switch (schedulerType) {
    case SchedulerType::PRIORITY:
      return "PRIORITY";
    case SchedulerType::AGING_PRIORITY:
      return "AGING_PRIORITY";
  }
  return "UNKNOWN";
}

// Converts text to a scheduler type, defaulting to PRIORITY.
inline SchedulerType stringToSchedulerType(const std::string& text) {
  if (text == "PRIORITY") {
    return SchedulerType::PRIORITY;
  }
  if (text == "AGING_PRIORITY") {
    return SchedulerType::AGING_PRIORITY;
  }
  return SchedulerType::PRIORITY;
}

// Converts an entry status to the text shown by the program.
inline std::string entryStatusToString(EntryStatus entryStatus) {
  switch (entryStatus) {
    case EntryStatus::RUNNING:
      return "RUNNING";
    case EntryStatus::PREEMPTED:
      return "PREEMPTED";
    case EntryStatus::FINISHED:
      return "FINISHED";
  }
  return "UNKNOWN";
}

// Converts text to an entry status, defaulting to RUNNING.
inline EntryStatus stringToEntryStatus(const std::string& text) {
  if (text == "RUNNING") {
    return EntryStatus::RUNNING;
  }
  if (text == "PREEMPTED") {
    return EntryStatus::PREEMPTED;
  }
  if (text == "FINISHED") {
    return EntryStatus::FINISHED;
  }
  return EntryStatus::RUNNING;
}

#endif  // ENUMS_H