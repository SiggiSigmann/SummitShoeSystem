#include "Fan.h"
#include "../../menuMatrixMaster/periferals/display.h"

void Fan::drawFan(int centerX, int centerY, float rotation){
  // Draw the fan circle
  display.fillCircle(centerX, centerY, 10, SSD1306_WHITE);
  display.fillCircle(centerX, centerY, 9, SSD1306_BLACK);

  // Draw the fan hub
  //display.fillCircle(centerX, centerY, 3, SSD1306_WHITE);
  
  // Draw blades
  for (int i = 0; i < BLADES; i++) {
    float bladeAngle = -rotation + (i * 2.0 * PI / BLADES);
    
    int xTip = centerX + cos(bladeAngle) * RADIUS;
    int yTip = centerY + sin(bladeAngle) * RADIUS;
    int xSide1 = centerX + cos(bladeAngle + BLADEWIDTH) * (3+RADIUS/2);
    int ySide1 = centerY + sin(bladeAngle + BLADEWIDTH) * (3+RADIUS/2);
    int xSide2 = centerX + cos(bladeAngle - BLADEWIDTH) * (3+RADIUS/2);
    int ySide2 = centerY + sin(bladeAngle - BLADEWIDTH) * (3+RADIUS/2);

    display.fillTriangle(centerX, centerY, xSide1, ySide1, xTip, yTip, SSD1306_WHITE);

  }
}
