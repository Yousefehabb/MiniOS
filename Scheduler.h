#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <iostream>
#include <string>

class Process;
class ReadyQueue;

// Defines the common interface used by all scheduling policies.
class Scheduler {
 protected:
  int schedulerId;
  std::string name;
  std::string description;
  static int totalSchedulers;

 public:
  Scheduler();
  Scheduler(int id, std::string name, std::string description);
  virtual ~Scheduler();
  // Derived schedulers provide their own information display.
  virtual void displayInfo() const = 0;
  // Derived schedulers choose a process from the ready queue.
  virtual Process* selectNext(const ReadyQueue& queue, int currentTick) = 0;
  virtual bool isPreemptive() const;
  int getSchedulerId() const;
  std::string getSchedulerName() const;
  std::string getSchedulerDescription() const;
  void setSchedulerId(int id);
  void setSchedulerName(std::string name);
  void setSchedulerDescription(std::string description);
  static int getTotalSchedulers();
};

#endif  // SCHEDULER_H