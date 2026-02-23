#ifndef DISPLAY_h
#define DISPLAY_h

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
// #include <Bluepad32.h>

extern Adafruit_SSD1306 display;

// --- ІКОНКИ ВЕРХНЬОЇ ПАНЕЛІ ---

void drawSignal(int x, int y, bool conn) {
    if (!conn) {
        display.drawLine(x, y, x + 6, y + 6, WHITE);
        display.drawLine(x + 6, y, x, y + 6, WHITE);
    } else {
        // 3 плоскі черточки впритул
        display.fillRect(x, y + 1, 8, 1, WHITE);
        display.fillRect(x, y + 3, 8, 1, WHITE);
        display.fillRect(x, y + 5, 8, 1, WHITE);
    }
}

void drawHeadlight(int x, int y, bool active) {
    if (active) {
        display.fillCircle(x, y + 3, 3, WHITE);
        display.drawLine(x + 4, y + 1, x + 7, y - 1, WHITE);
        display.drawLine(x + 5, y + 3, x + 8, y + 3, WHITE);
        display.drawLine(x + 4, y + 5, x + 7, y + 7, WHITE);
    }
}

void drawSpeaker(int x, int y, bool active) {
    if (active) {
        display.fillRect(x, y + 2, 2, 3, WHITE); 
        display.fillTriangle(x + 2, y + 2, x + 5, y, x + 5, y + 7, WHITE);
        display.drawPixel(x + 7, y + 3, WHITE);
        display.drawPixel(x + 9, y + 1, WHITE);
        display.drawPixel(x + 9, y + 5, WHITE);
    }
}

// --- ОСНОВНА ФУНКЦІЯ З ПІДТРИМКОЮ РЕЖИМІВ ---

void updateDisplay(float speed, int battery, int load, bool conn, bool lights, bool horn, int dir, int mode) {
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);

    // ВЕРХНЯ ПАНЕЛЬ
    drawSignal(5, 1, conn);
    drawHeadlight(64, 1, lights);
    drawSpeaker(118, 1, horn);

    display.drawLine(0, 9, 128, 9, WHITE);

    // РЕЖИМ ТА НАПРЯМОК
    display.setCursor(0, 15);
    // Вивід: F E (Forward Eco), R S (Reverse Sport) тощо.
    display.print(dir == 1 ? "F" : (dir == -1 ? "R" : "S")); 
    
    display.setCursor(12, 15);
    if (mode == 0) display.print("E");      // ECO
    else if (mode == 1) display.print("N"); // NORM
    else display.print("S");                // SPORT

    // ШВИДКІСТЬ
    display.setCursor(45, 15);
    display.setTextSize(2);
    display.printf("%.1f", speed); 
    display.setTextSize(1);
    display.print(" km/h");

    // БАТАРЕЯ
    display.setCursor(0, 35); display.print("BAT");
    display.drawRect(25, 35, 100, 7, WHITE);
    int batWidth = map(constrain(battery, 0, 100), 0, 100, 0, 96);
    display.fillRect(27, 37, batWidth, 3, WHITE);

    // НАВАНТАЖЕННЯ (CUR)
    display.setCursor(0, 50); display.print("CUR");
    display.drawRect(25, 50, 100, 7, WHITE);
    int loadWidth = map(constrain(load, 0, 100), 0, 100, 0, 96);
    display.fillRect(27, 52, loadWidth, 3, WHITE);

    display.display();
}

#endif