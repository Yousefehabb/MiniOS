#ifndef READYQUEUE_H
#define READYQUEUE_H

#include <iostream>
#include <string>

#include "Process.h"

// Holds ready process pointers in a dynamically sized array.
class ReadyQueue {
 private:
  std::string queueName;
  Process** items;  // Stores pointers; the queue does not own the processes.
  int count;
  int capacity;

 public:
  ReadyQueue();
  ReadyQueue(std::string name);
  // Copies the array while keeping the same process pointers.
  ReadyQueue(const ReadyQueue& otherQueue);
  // Copies another queue and its pointer array.
  ReadyQueue& operator=(const ReadyQueue& otherQueue);
  ~ReadyQueue();
  void clearQueue();
  std::string getQueueName() const;
  void setQueueName(std::string name);
  bool addProcess(Process* processToAdd);
  bool removeProcess(Process* processToRemove);
  ReadyQueue& operator+=(Process* processToAdd);
  ReadyQueue& operator-=(Process* processToRemove);
  bool contains(const Process* processContainedCheck) const;
  bool isEmpty() const;
  int getCount() const;
  Process* at(int index) const;
  friend std::ostream& operator<<(std::ostream& out, const ReadyQueue& queue);
};

#endif  // READYQUEUE_H