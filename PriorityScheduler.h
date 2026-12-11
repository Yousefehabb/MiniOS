#ifndef PRIORITYSCHEDULER_H
#define PRIORITYSCHEDULER_H

#include <iostream>
#include <string>

#include "Scheduler.h"

// Extends Scheduler with priority-based process selection.
class PriorityScheduler : public Scheduler {
 private:
  bool preemptive;
  int dispatchCount;

 public:
  PriorityScheduler();
  PriorityScheduler(int id, std::string name, std::string description,
                    bool preemptive);
  void setPreemptive(bool preemptive);
  bool getPreemptive() const;
  int getDispatchCount() const;
  bool isPreemptive() const;
  void displayInfo() const;
  Process* selectNext(const ReadyQueue& queue, int currentTick);
};

#endif  // PRIORITYSCHEDULER_H