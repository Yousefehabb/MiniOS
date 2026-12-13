#include "PriorityScheduler.h"

#include <iostream>
#include <string>

#include "Process.h"
#include "ReadyQueue.h"
#include "Scheduler.h"

using namespace std;

// Creates a scheduler that runs the highest-priority process without interrupting it.
PriorityScheduler::PriorityScheduler()
    : Scheduler(), preemptive(false), dispatchCount(0) {};

// Creates a priority scheduler with the selected preemption setting.
PriorityScheduler::PriorityScheduler(int id, string name, string description,
                                     bool preemptive)
    : Scheduler(id, name, description),
      preemptive(preemptive),
      dispatchCount(0) {}

// Changes whether this scheduler can preempt a running process.
void PriorityScheduler::setPreemptive(bool preemptive)
{
  this->preemptive = preemptive;
}

// Returns the preemption setting.
bool PriorityScheduler::getPreemptive() const { return preemptive; }

// Returns the number of successful process selections.
int PriorityScheduler::getDispatchCount() const { return dispatchCount; }

// Reports whether this scheduler uses preemption.
bool PriorityScheduler::isPreemptive() const { return preemptive; }

// Prints the priority scheduler's details.
void PriorityScheduler::displayInfo() const
{
  cout << "\nScheduler Info: " << endl;
  cout << "Name: " << name << endl;
  cout << "ID: " << schedulerId << endl;
  cout << "Dispatch Count: " << dispatchCount << endl;
  cout << "Is Preemptive: ";
  if (preemptive == true)
  {
    cout << "Yes" << endl;
  }
  else
  {
    cout << "No" << endl;
  }
  cout << "Description: " << description << endl;
}

// Selects the best ready process by priority, arrival time, then ID.
Process *PriorityScheduler::selectNext(const ReadyQueue &queue,
                                       int currentTick)
{
  (void)currentTick;

  if (queue.isEmpty())
  {
    return nullptr;
  }

  Process *topPriority = nullptr;
  for (int i = 0; i < queue.getCount(); i++)
  {
    Process *otherPriority = queue.at(i);

    if (otherPriority == nullptr)
    {
      continue;
    }

    if (topPriority == nullptr)
    {
      topPriority = otherPriority;
      continue;
    }

    if (otherPriority->getPriority() < topPriority->getPriority())
    {
      topPriority = otherPriority;
    }

    else if (otherPriority->getPriority() == topPriority->getPriority())
    {
      if (otherPriority->getArrivalTime() < topPriority->getArrivalTime())
      {
        topPriority = otherPriority;
      }
      else if (otherPriority->getArrivalTime() ==
               topPriority->getArrivalTime())
      {
        if (otherPriority->getProcessId() < topPriority->getProcessId())
        {
          topPriority = otherPriority;
        }
      }
    }
  }
  if (topPriority != nullptr)
  {
    dispatchCount++;
  }
  return topPriority;
}
