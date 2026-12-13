#ifndef PROCESS_H
#define PROCESS_H

#include <iostream>
#include <string>

#include "Enums.h"

// Stores a process and tracks its progress through the simulation.
class Process
{
private:
        int processId;
        std::string name;
        int arrivalTime;
        int burstTime;
        int remainingTime;
        int priority;
        int originalPriority;
        int memoryKB;
        ProcessClass processClass;
        ProcessState state;
        int finishTime;
        int lastPriorityChangeTick;

public:
        Process();
        Process(int id, std::string name, int arrivalTime, int burstTime,
                int priority, int memory, ProcessClass processClass);

        bool setState(ProcessState nextState);
        void runOneTick();
        void boostPriority(int step, int tick);
        int calculateTurnaround() const;
        int calculateWaiting() const;
        void reset();
        void displayProcess() const;

        void setName(std::string nm);
        void setPriority(int pr);
        void setMemory(int me);
        void setProcessClass(ProcessClass Pc);
        void setFinishTime(int finishTime);

        int getProcessId() const;
        std::string getProcessName() const;
        int getArrivalTime() const;
        int getBurstTime() const;
        int getRemainingTime() const;
        int getPriority() const;
        int getOriginalPriority() const;
        int getMemoryKB() const;
        ProcessClass getProcessClass() const;
        ProcessState getState() const;
        int getFinishTime() const;
        int getLastPriorityChangeTick() const;
};

#endif