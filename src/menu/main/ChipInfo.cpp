#include "ChipInfo.h"
#include <Arduino.h>
#include <String.h>
#include <WiFi.h>

ChipInfo::ChipInfo():Menu("Chip Info"){
    this->addEntry(MenuEntry{"Chip: " + String(temperatureRead(), 1), 1, 0});
    this->addEntry(MenuEntry{ WiFi.macAddress(), 1, 1});
    this->addEntry(MenuEntry{"Free Heap: " + String(ESP.getFreeHeap()), 1, 2});
    this->addEntry(MenuEntry{"Flash: " + String(ESP.getFlashChipSize()), 1, 3});
    this->addEntry(MenuEntry{"Revision: " + String(ESP.getChipRevision()), 1, 4});
    this->addEntry(MenuEntry{"CPU: " + String(ESP.getCpuFreqMHz()) + "MHz", 1, 5});
    this->addEntry(MenuEntry{"Model: " + String(ESP.getChipModel()), 1, 6});
}

String ChipInfo::updateEntry(byte id){
    switch (id)
    {
    case 1:
        return WiFi.macAddress();
        break;
    case 2:
        return "Free Heap: " + String(ESP.getFreeHeap());
        break;
    case 3:
        return "Flash: " + String(ESP.getFlashChipSize());
        break;
    case 4:
        return "Revision: " + String(ESP.getChipRevision());
        break;
    case 5:
        return "CPU: " + String(ESP.getCpuFreqMHz()) + "MHz";
        break;
    case 6:
        return "Model: " + String(ESP.getChipModel());
        break;    
    default:
        return "Chip: " + String(temperatureRead(), 1);
        break;
    }
}