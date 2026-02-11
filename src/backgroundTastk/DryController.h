#ifndef DRYCONTROLER_H
#define DRYCONTROLER_H

#include "Strategy.h"
#include "strategy/DryAndStop.h"

class DryControl{
    private:
        Strategy* strategy;
        bool active = false;
        unsigned long startTime;

    public:
        DryControl(Strategy* strategy);

        void process();
        void start();
        void stop();
        bool isRunning();

        void setStrategy(Strategy* strategy);

};
extern DryControl dryControl;
#endif