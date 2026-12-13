#include "ReadyQueue.h"

#include <iostream>
#include <string>

using namespace std;

// Creates an empty queue with space for two process pointers.
ReadyQueue::ReadyQueue()
{
  queueName = "Ready Queue";
  items = new Process *[2];
  count = 0;
  capacity = 2;
}

// Creates a named empty queue with space for two process pointers.
ReadyQueue::ReadyQueue(string name)
{
  queueName = name;
  items = new Process *[2];
  count = 0;
  capacity = 2;
}

// Copies the queue storage and keeps the same process pointers.
ReadyQueue::ReadyQueue(const ReadyQueue &otherQueue)
{
  queueName = otherQueue.queueName;
  items = new Process *[otherQueue.capacity];
  count = otherQueue.count;
  capacity = otherQueue.capacity;
  for (int i = 0; i < count; i++)
  {
    items[i] = otherQueue.items[i];
  }
}

// Replaces this queue's storage with a copy of another queue.
ReadyQueue &ReadyQueue::operator=(const ReadyQueue &otherQueue)
{
  if (this == &otherQueue)
  {
    return *this;
  }
  else
  {
    delete[] items;

    queueName = otherQueue.queueName;
    count = otherQueue.count;
    capacity = otherQueue.capacity;
    items = new Process *[otherQueue.capacity];
    for (int i = 0; i < count; ++i)
    {
      items[i] = otherQueue.items[i];
    }
    return *this;
  }
}

// Frees the pointer array without deleting the processes.
ReadyQueue::~ReadyQueue() { delete[] items; }

// Removes all process references from the queue.
void ReadyQueue::clearQueue()
{
  for (int i = 0; i < count; i++)
  {
    items[i] = nullptr;
  }
  count = 0;
}

// Returns the queue name.
string ReadyQueue::getQueueName() const { return queueName; }

// Changes the queue's name.
void ReadyQueue::setQueueName(string name) { queueName = name; }

// Adds a process and grows the pointer array when it is full.
bool ReadyQueue::addProcess(Process *processToAdd)
{
  if (processToAdd == nullptr || contains(processToAdd))
  {
    return false;
  }
  if (count == capacity)
  {
    int newCapacity = capacity * 2;
    Process **newItems = new Process *[newCapacity];
    for (int i = 0; i < count; ++i)
    {
      newItems[i] = items[i];
    }
    delete[] items;
    items = newItems;
    capacity = newCapacity;
  }
  items[count] = processToAdd;
  count++;
  return true;
}

// Removes a process pointer and closes the gap in the array.
bool ReadyQueue::removeProcess(Process *processToRemove)
{
  if (processToRemove == nullptr)
  {
    return false;
  }
  for (int i = 0; i < count; i++)
  {
    if (items[i] == processToRemove)
    {
      for (int j = i; j < (count - 1); j++)
      {
        items[j] = items[j + 1];
      }
      items[count - 1] = nullptr;
      count--;
      return true;
    }
  }
  return false;
}

// Adds a process using the queue addition operator.
ReadyQueue &ReadyQueue::operator+=(Process *processToAdd)
{
  addProcess(processToAdd);
  return *this;
}

// Removes a process using the queue subtraction operator.
ReadyQueue &ReadyQueue::operator-=(Process *processToRemove)
{
  removeProcess(processToRemove);
  return *this;
}

// Checks whether the queue contains this exact process pointer.
bool ReadyQueue::contains(const Process *processContainedCheck) const
{
  if (processContainedCheck == nullptr)
  {
    return false;
  }
  for (int i = 0; i < count; i++)
  {
    if (items[i] == processContainedCheck)
    {
      return true;
    }
  }
  return false;
}

// Reports whether the queue has no processes.
bool ReadyQueue::isEmpty() const
{
  if (count == 0)
  {
    return true;
  }
  else
  {
    return false;
  }
}

// Returns the number of process pointers in the queue.
int ReadyQueue::getCount() const { return count; }

// Returns a process pointer, or null when the index is outside the queue.
Process *ReadyQueue::at(int index) const
{
  if (index < 0 || index >= count)
  {
    return nullptr;
  }
  else
  {
    return items[index];
  }
}

// Prints the queue name and the processes it currently contains.
ostream &operator<<(ostream &out, const ReadyQueue &queue)
{
  out << "\nQueue info:" << endl;
  out << "Name: " << queue.queueName;
  for (int i = 0; i < queue.count; i++)
  {
    if (queue.items[i] != nullptr)
    {
      out << "Process " << i << " : " << endl;
      queue.items[i]->displayProcess();
    }
  }
  return out;
}
