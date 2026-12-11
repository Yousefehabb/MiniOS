#ifndef OPERATINGSYSTEM_H
#define OPERATINGSYSTEM_H

#include <iostream>
#include <string>

#include "Enums.h"
#include "ReadyQueue.h"

class GanttEntry;
class AgingPriorityScheduler;
class PriorityScheduler;
class Process;
class ReadyQueue;
class Scheduler;

// Controls the processes, schedulers, and simulation timeline.
class OperatingSystem {
 private:
  Scheduler** schedulers;  // Owns the scheduler objects in this array.
  Process** processes;  // Owns the process objects in this array.
  GanttEntry** timeline;  // Owns the timeline entries in this array.
  ReadyQueue readyQueue;  // The ready queue is part of this operating system.
  Scheduler* activeScheduler;  // Refers to one scheduler in the owned array.
  int currentTick;
  int totalMemoryKB;
  int schedulerCount;
  int processCount;
  int timelineCount;
  int nextSchedulerId;
  int nextProcessId;
  int nextEntryId;

 public:
  OperatingSystem();
  ~OperatingSystem();
  Scheduler* findScheduler(int id) const;
  Process* findProcess(int id) const;
  int getUsedMemory() const;
  void createScheduler();
  void addProcess();
  void selectScheduler();
  void resetSimulation();
  void viewProcesses() const;
  void viewReadyQueue() const;
  void viewTimeLine() const;
  void displayAllSchedulers() const;
  void runSimulation(int ticks);
  void compareSchedulers();
};

#endif  // OPERATINGSYSTEM_H