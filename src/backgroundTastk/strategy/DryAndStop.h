#ifndef DRYANDSTOP_H
#define DRYANDSTOP_H

#include "../Strategy.h"

class DryAndStop : public Strategy{
    public:
        void process();
        void restart();
};

#endif