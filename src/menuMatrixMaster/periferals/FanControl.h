#ifndef FanControl_H
#define FanControl_H

#define FANR 10
#define FANL 3

class FanControl{
    private:
        bool runFanL = false;
        bool runFanR = false;
        bool usePrio = false;
        bool prioFanL = false;
        bool prioFanR = false;

    public:
        void updateFanState();

        void setR(bool);
        void setL(bool);
        void setPrioR(bool);
        void setPrioL(bool);
        void activatePrio(bool);

        bool getR();
        bool getL();

};

extern FanControl* fanControl;
#endif