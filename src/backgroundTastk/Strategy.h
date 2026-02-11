#ifndef STRATEGY_H
#define STRATEGY_H

#include "../menuMatrixMaster/periferals/FanControl.h"

class Strategy{
    public:
        virtual void process()=0;
        virtual void restart()=0;
};

#endif