#ifndef AGINGPRIORITYSCHEDULER_H
#define AGINGPRIORITYSCHEDULER_H

#include <iostream>
#include <string>

#include "PriorityScheduler.h"

// Extends priority scheduling by improving priorities as processes wait.
class AgingPriorityScheduler : public PriorityScheduler {
 private:
  int agingInterval;
  int agingStep;

 public:
  AgingPriorityScheduler();
  AgingPriorityScheduler(int id, std::string name, std::string description,
                         bool preemptive, int interval, int step);
  // Converts an existing priority scheduler and adds aging settings.
  AgingPriorityScheduler(const PriorityScheduler& p, int interval, int step);

  void setAgingInterval(int interval);
  void setAgingStep(int step);
  int getAgingInterval() const;
  int getAgingStep() const;

  // Overrides the base display function to include aging settings.
  void displayInfo() const;

  // Overrides selection to age waiting processes before choosing one.
  Process* selectNext(const ReadyQueue& queue, int currentTick);
};

#endif  // AGINGPRIORITYSCHEDULER_H