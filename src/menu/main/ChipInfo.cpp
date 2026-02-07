#include "ChipInfo.h"

#include <WiFi.h>

ChipInfo::ChipInfo():Menu("Chip Info"){
      display.printf("Chip: %.1f\n", temperatureRead());
    display.printf("Mac:%s\n", WiFi.macAddress().c_str());
    display.printf("Free Heap: %d\n", ESP.getFreeHeap());
    display.printf("Flash Chip: %d\n", ESP.getFlashChipSize());
    display.printf("Chip Revision: %d\n", ESP.getChipRevision());
    display.printf("CPU Freq: %dMHz\n", ESP.getCpuFreqMHz());
    display.printf("chip Model: %d\n", ESP.getChipModel());
}