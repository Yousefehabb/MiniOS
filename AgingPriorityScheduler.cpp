#include "AgingPriorityScheduler.h"

#include <iostream>
#include <string>

#include "PriorityScheduler.h"
#include "Process.h"
#include "ReadyQueue.h"

using namespace std;

// Creates an aging scheduler with the default interval and step.
AgingPriorityScheduler::AgingPriorityScheduler()
    : PriorityScheduler(), agingInterval(5), agingStep(1) {};

// Creates an aging scheduler with the supplied settings.
AgingPriorityScheduler::AgingPriorityScheduler(int id, string name,
                                               string description,
                                               bool preemptive, int interval,
                                               int step)
    : PriorityScheduler(id, name, description, preemptive),
      agingInterval(interval),
      agingStep(step) {}

// Copies a priority scheduler's settings and adds aging values.
AgingPriorityScheduler::AgingPriorityScheduler(const PriorityScheduler& p,
                                               int interval, int step)
    : PriorityScheduler(p), agingInterval(interval), agingStep(step) {}

// Changes how often waiting processes receive an aging boost.
void AgingPriorityScheduler::setAgingInterval(int interval) {
  agingInterval = interval;
}

// Changes how much each aging boost improves priority.
void AgingPriorityScheduler::setAgingStep(int step) { agingStep = step; }

// Returns the number of ticks between aging checks.
int AgingPriorityScheduler::getAgingInterval() const { return agingInterval; }

// Returns the priority change for each aging boost.
int AgingPriorityScheduler::getAgingStep() const { return agingStep; }

// Prints scheduler details along with its aging settings.
void AgingPriorityScheduler::displayInfo() const {
  cout << "\nScheduler Info: " << endl;
  cout << "Name: " << name << endl;
  cout << "ID: " << schedulerId << endl;
  cout << "Aging Interval: " << agingInterval << endl;
  cout << "Aging Step: " << agingStep << endl;
  cout << "Dispatch Count: " << getDispatchCount() << endl;
  cout << "Is Preemptive: ";
  if (isPreemptive() == true) {
    cout << "Yes" << endl;
  } else {
    cout << "No" << endl;
  }
  cout << "Description: " << description << endl;
}

// Boosts waiting processes before using the normal priority selection.
Process* AgingPriorityScheduler::selectNext(const ReadyQueue& queue,
                                            int currentTick) {
  if (agingInterval > 0) {
    for (int i = 0; i < queue.getCount(); i++) {
      Process* otherPriority = queue.at(i);
      if (otherPriority != nullptr) {
        int waitedTicks =
            currentTick - otherPriority->getLastPriorityChangeTick();
        if (waitedTicks >= agingInterval) {
          otherPriority->boostPriority(agingStep, currentTick);
        }
      }
    }
  }
  return PriorityScheduler::selectNext(queue, currentTick);
}