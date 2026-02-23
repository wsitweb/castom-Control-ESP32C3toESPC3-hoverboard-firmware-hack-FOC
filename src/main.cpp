// #include <esp_now.h>
// #include <WiFi.h>

// #define STICK_PIN 2
// uint8_t boardMac[] = {0x08,0x92,0x72,0x6B,0x38,0x94};

// struct ControlData { int16_t steer = 0; int16_t speed = 0; } drive;

// // Настройки калибровки на основе твоих дампов
// const int CENTER_RAW = 1550;
// const int DEADZONE = 50;     // Игнорируем шум около центра
// const int MAX_FWD_RAW = 2300; // Твой реальный стабильный максимум вперед
// const int MAX_REV_RAW = 250;  // Твой реальный стабильный максимум назад
// const int MAX_SPEED = 500;    // Лимит скорости для борда

// float smoothedSpeed = 0;      // Переменная для плавности

// void setup() {
//   Serial.begin(115200);
//   WiFi.mode(WIFI_STA);
//   esp_now_init();

//   esp_now_peer_info_t peerInfo = {};
//   memcpy(peerInfo.peer_addr, boardMac, 6);
//   esp_now_add_peer(&peerInfo);
// }

// void loop() {
//   int raw = analogRead(STICK_PIN);
//   int targetSpeed = 0;

//   // Логика маппинга
//   if (raw > CENTER_RAW + DEADZONE) {
//     // Вперед: используем твои 2300 как крайнюю точку
//     targetSpeed = map(raw, CENTER_RAW + DEADZONE, MAX_FWD_RAW, 0, MAX_SPEED);
//   } 
//   else if (raw < CENTER_RAW - DEADZONE) {
//     // Назад: используем твои 250 как крайнюю точку
//     targetSpeed = map(raw, MAX_REV_RAW, CENTER_RAW - DEADZONE, -MAX_SPEED, 0);
//   }
  
//   targetSpeed = constrain(targetSpeed, -MAX_SPEED, MAX_SPEED);

//   // СГЛАЖИВАНИЕ (Экспоненциальный фильтр)
//   // 0.1 - очень плавно, 0.5 - резче. Поставим 0.2 для комфорта.
//   smoothedSpeed = (smoothedSpeed * 0.8) + (targetSpeed * 0.2);
  
//   drive.speed = (int16_t)smoothedSpeed;

//   // Вывод в консоль для контроля
//   Serial.printf("RAW: %4d | TARGET: %4d | SMOOTHED: %4d\n", raw, targetSpeed, drive.speed);

//   esp_now_send(boardMac, (uint8_t *) &drive, sizeof(drive));
  
//   delay(100); // 10 раз в секунду
// }


// #include <esp_now.h>
// #include <WiFi.h>

// #define UART_RX 4
// #define UART_TX 5
// HardwareSerial HoverSerial(1);

// uint8_t remoteMac[] = {0x08,0x92,0x72,0x7A,0x16,0x90};
// struct ControlData { int16_t steer; int16_t speed; } incoming;

// void setup() {
//   HoverSerial.begin(115200, SERIAL_8N1, UART_RX, UART_TX);
//   WiFi.mode(WIFI_STA);
//   esp_now_init();

//   esp_now_peer_info_t peerInfo = {};
//   memcpy(peerInfo.peer_addr, remoteMac, 6);
//   esp_now_add_peer(&peerInfo);

//   esp_now_register_recv_cb([](const uint8_t *mac, const uint8_t *data, int len) {
//     if (len == sizeof(incoming)) memcpy(&incoming, data, sizeof(incoming));
//   });
// }

// void loop() {
//   // Отправка управления на борд
//   uint16_t start = 0xABCD;
//   uint16_t checksum = start ^ incoming.steer ^ incoming.speed;
//   HoverSerial.write((uint8_t*)&start, 2);
//   HoverSerial.write((uint8_t*)&incoming.steer, 2);
//   HoverSerial.write((uint8_t*)&incoming.speed, 2);
//   HoverSerial.write((uint8_t*)&checksum, 2);

//   // Чтение UART с поиском заголовка 0xABCD
//   static uint8_t buf[18];
//   static int idx = 0;

//   while (HoverSerial.available()) {
//     uint8_t b = HoverSerial.read();
//     buf[idx++] = b;

//     // Проверка заголовка на первых двух байтах
//     if (idx == 1 && buf[0] != 0xCD) idx = 0;
//     else if (idx == 2 && buf[1] != 0xAB) idx = 0;
    
//     // Если пакет собран (18 байт)
//     if (idx == 18) {
//       esp_now_send(remoteMac, buf, 18); // Отправляем только целый пакет
//       idx = 0;
//       break; // Выходим, чтобы не частить с отправкой
//     }
//   }

//   delay(100); // Ограничение цикла 10 Гц
// }

// #include <esp_now.h>
// #include <WiFi.h>

// #define STICK_PIN 2
// uint8_t boardMac[] = {0x08,0x92,0x72,0x6B,0x38,0x94};

// struct ControlData { int16_t steer = 0; int16_t speed = 0; } drive;

// // Константы на основе твоих последних RAW данных
// const int CENTER_RAW = 1550;
// const int DEADZONE = 100;      // Чуть уменьшил мертвую зону для точности
// const int MAX_FWD_RAW = 2250;  // Снизил порог, чтобы 100% газа достигалось легче
// const int MAX_REV_RAW = 300;   // Снизил порог для заднего хода
// const int MAX_SPEED = 1000;     // ВЕРНУЛИ 600 для полной мощности

// float smoothedSpeed = 0;

// void setup() {
//   Serial.begin(115200);
//   WiFi.mode(WIFI_STA);
//   esp_now_init();

//   esp_now_peer_info_t peerInfo = {};
//   memcpy(peerInfo.peer_addr, boardMac, 6);
//   esp_now_add_peer(&peerInfo);
// }

// void loop() {
//   int raw = analogRead(STICK_PIN);
//   int targetSpeed = 0;

//   // Маппинг с новыми границами
//   if (raw > CENTER_RAW + DEADZONE) {
//     targetSpeed = map(raw, CENTER_RAW + DEADZONE, MAX_FWD_RAW, 0, MAX_SPEED);
//   } 
//   else if (raw < CENTER_RAW - DEADZONE) {
//     targetSpeed = map(raw, MAX_REV_RAW, CENTER_RAW - DEADZONE, -MAX_SPEED, 0);
//   }
  
//   targetSpeed = constrain(targetSpeed, -MAX_SPEED, MAX_SPEED);

//   // СГЛАЖИВАНИЕ: 0.7 и 0.3 сделают реакцию быстрее
//   smoothedSpeed = (smoothedSpeed * 0.7) + (targetSpeed * 0.3);
  
//   drive.speed = (int16_t)smoothedSpeed;

//   // Краткий вывод для контроля
//   Serial.printf("RAW: %4d | OUT: %4d\n", raw, drive.speed);

//   esp_now_send(boardMac, (uint8_t *) &drive, sizeof(drive));
  
//   delay(100); 
// }




// #include <esp_now.h>
// #include <WiFi.h>

// #define STICK_PIN 2
// #define BTN_FWD_PIN 4  // Кнопка для езды вперед
// #define BTN_REV_PIN 7  // Кнопка для езды назад

// uint8_t boardMac[] = {0x08,0x92,0x72,0x6B,0x38,0x94};

// struct ControlData { int16_t steer = 0; int16_t speed = 0; } drive;
// struct Feedback { 
//   uint16_t start; int16_t c1; int16_t c2; int16_t sR; int16_t sL; 
//   int16_t batV; int16_t temp; uint16_t led; uint16_t crc; 
// } fb;

// const int CENTER_RAW = 1550;
// const int DEADZONE = 100;     
// const int MAX_FWD_RAW = 2250;  
// const int MAX_REV_RAW = 400;   
// const int MAX_SPEED = 1000;    

// float smoothedSpeed = 0;

// void setup() {
//   Serial.begin(115200);
//   WiFi.mode(WIFI_STA);
//   esp_now_init();

//   pinMode(BTN_FWD_PIN, INPUT_PULLUP);
//   pinMode(BTN_REV_PIN, INPUT_PULLUP);

//   esp_now_register_recv_cb([](const uint8_t *mac, const uint8_t *data, int len) {
//     if (len == sizeof(fb)) {
//       memcpy(&fb, data, sizeof(fb));
//       float speedKmH = abs(-fb.sR + fb.sL) / 2.0 * 0.0503;
//       float voltage = fb.batV / 100.0;
//       Serial.printf("BAT: %.2fV | SPD: %.1f km/h | OUT: %d\n", voltage, speedKmH, drive.speed);
//     }
//   });

//   esp_now_peer_info_t peerInfo = {};
//   memcpy(peerInfo.peer_addr, boardMac, 6);
//   esp_now_add_peer(&peerInfo);
// }

// void loop() {
//   int raw = analogRead(STICK_PIN);
//   bool btnFwd = (digitalRead(BTN_FWD_PIN) == LOW); // Нажата ли 4
//   bool btnRev = (digitalRead(BTN_REV_PIN) == LOW); // Нажата ли 7
  
//   int targetSpeed = 0;

//   // 1. ПРОВЕРКА НА ТОРМОЗ (Обе кнопки нажаты)
//   if (btnFwd && btnRev) {
//     // В прошивках FOC тормоз часто активируется специальной командой, 
//     // но если мы шлем скорость, то 0 принудительно остановит моторы.
//     targetSpeed = 0; 
//     // Если в будущем захочешь именно резкий тормоз, здесь можно слать спец. флаг
//   }
//   // 2. ЕЗДА ВПЕРЕД (Стик вперед + зажата кнопка 4)
//   else if (btnFwd && (raw > CENTER_RAW + DEADZONE)) {
//     targetSpeed = map(raw, CENTER_RAW + DEADZONE, MAX_FWD_RAW, 0, MAX_SPEED);
//   }
//   // 3. ЕЗДА НАЗАД (Стик назад + зажата кнопка 7)
//   else if (btnRev && (raw < CENTER_RAW - DEADZONE)) {
//     targetSpeed = map(raw, MAX_REV_RAW, CENTER_RAW - DEADZONE, -MAX_SPEED, 0);
//   }
//   // 4. ВСЕ ОСТАЛЬНОЕ — КАТИМСЯ (0)
//   else {
//     targetSpeed = 0;
//   }

//   targetSpeed = constrain(targetSpeed, -MAX_SPEED, MAX_SPEED);

//   // Сглаживание оставляем, чтобы не было рывка при нажатии кнопки на уже отклоненном стике
//   smoothedSpeed = (smoothedSpeed * 0.7) + (targetSpeed * 0.3);
  
//   // Принудительный ноль, если сглаживание еще "докатывает" цифры, а кнопки уже отпущены
//   if (targetSpeed == 0 && abs(smoothedSpeed) < 10) smoothedSpeed = 0;

//   drive.speed = (int16_t)smoothedSpeed;

//   esp_now_send(boardMac, (uint8_t *) &drive, sizeof(drive));
  
//   delay(50); 
// }

#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Пины
#define STICK_PIN 2
#define BTN_FWD_PIN 4  
#define BTN_REV_PIN 7  
#define BTN_MODE_PIN 0 
#define BTN_LIGHT_PIN 1 
#define SDA_PIN 5
#define SCL_PIN 6

// Настройки дисплея
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

uint8_t boardMac[] = {0x08,0x92,0x72,0x6B,0x38,0x94};

struct ControlData { int16_t steer = 0; int16_t speed = 0; int16_t light = 0; } drive;
struct Feedback { uint16_t start; int16_t c1; int16_t c2; int16_t sR; int16_t sL; int16_t batV; int16_t temp; uint16_t led; uint16_t crc; } fb;

int dynamicCenter = 1550; 
const int DEADZONE = 100;
const int MAX_FWD_RAW = 2250;  
const int MAX_REV_RAW = 300;   
const int BASE_MAX_SPEED = 1000; 

float smoothedSpeed = 0;
int speedMode = 3; 
bool lastModeState = HIGH;
bool lastLightState = LOW;
float currentKmH = 0;
float currentVolts = 0;

int readStick() {
  long average = 0;
  for(int i = 0; i < 16; i++) average += analogRead(STICK_PIN);
  return average / 16;
}
// Функция для рисования иконки фары
void drawLightIcon(int x, int y) {
  display.drawCircle(x, y, 4, SSD1306_WHITE); // Корпус фары
  display.fillRect(x, y-4, 5, 9, SSD1306_BLACK); // Срезаем заднюю часть круга
  // Лучи света
  display.drawLine(x+2, y-3, x+7, y-5, SSD1306_WHITE);
  display.drawLine(x+3, y,   x+8, y,   SSD1306_WHITE);
  display.drawLine(x+2, y+3, x+7, y+5, SSD1306_WHITE);
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // 1. РЕЖИМ (Слева)
  display.setTextSize(1);
  display.setCursor(0, 28);
  if (speedMode == 1)      display.print("LITE");
  else if (speedMode == 2) display.print("MID");
  else                     display.print("SPORT");

  // 2. СКОРОСТЬ (Центр, размер 4)
  display.setTextSize(4);
  int16_t x1, y1;
  uint16_t w, h;
  String spdStr = String((int)currentKmH);
  display.getTextBounds(spdStr, 0, 0, &x1, &y1, &w, &h);
  
  int cursorX = 64 - (w / 2);
  display.setCursor(cursorX, 15);
  display.print(spdStr);
  
  // km/h чуть правее
  display.setTextSize(1);
  display.setCursor(cursorX + w + 4, 35);
  display.print("km/h");

  // 3. СВЕТ (Справа, иконка вместо текста)
  if (drive.light == 1) {
    drawLightIcon(110, 30);
  }

  // 4. БАТАРЕЯ (Ползунок внизу)
  display.drawRect(10, 56, 108, 6, SSD1306_WHITE);
  float p = (currentVolts - 33.0) / (42.0 - 33.0);
  p = constrain(p, 0, 1.0);
  int barWidth = (int)(104 * p);
  if (barWidth > 0) {
    display.fillRect(12, 58, barWidth, 2, SSD1306_WHITE);
  }

  display.display();
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();

  // Инициализация I2C на твоих пинах
  Wire.begin(SDA_PIN, SCL_PIN);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println("SSD1306 allocation failed");
  }
  display.clearDisplay();
  display.display();

  pinMode(BTN_FWD_PIN, INPUT_PULLUP);
  pinMode(BTN_REV_PIN, INPUT_PULLUP);
  pinMode(BTN_MODE_PIN, INPUT_PULLUP); 
  pinMode(BTN_LIGHT_PIN, INPUT_PULLDOWN);

  // Калибровка
  long sum = 0;
  for(int i = 0; i < 50; i++) { sum += analogRead(STICK_PIN); delay(5); }
  dynamicCenter = sum / 50;

  esp_now_register_recv_cb([](const uint8_t *mac, const uint8_t *data, int len) {
    if (len == sizeof(fb)) {
      memcpy(&fb, data, sizeof(fb));
      currentKmH = abs(-fb.sR + fb.sL) / 2.0 * 0.0503;
      currentVolts = fb.batV / 100.0;
    }
  });

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, boardMac, 6);
  esp_now_add_peer(&peerInfo);
}

void loop() {
  // Логика кнопок и стика (та же, что была раньше)
  bool currentModeState = digitalRead(BTN_MODE_PIN);
  if (currentModeState == LOW && lastModeState == HIGH) {
    speedMode++; if (speedMode > 3) speedMode = 1;
    delay(50);
  }
  lastModeState = currentModeState;

  bool currentLightState = digitalRead(BTN_LIGHT_PIN);
  if (currentLightState == HIGH && lastLightState == LOW) {
    drive.light = !drive.light;
    delay(50);
  }
  lastLightState = currentLightState;

  float multiplier = (speedMode == 1) ? 0.33 : (speedMode == 2 ? 0.66 : 1.0);
  int currentMaxSpeed = BASE_MAX_SPEED * multiplier;

  int raw = readStick();
  bool btnFwd = (digitalRead(BTN_FWD_PIN) == LOW);
  bool btnRev = (digitalRead(BTN_REV_PIN) == LOW);
  int targetSpeed = 0;

  if (btnFwd && btnRev) targetSpeed = 0;
  else if (btnFwd && (raw > dynamicCenter + DEADZONE)) targetSpeed = map(raw, dynamicCenter + DEADZONE, MAX_FWD_RAW, 0, currentMaxSpeed);
  else if (btnRev && (raw < dynamicCenter - DEADZONE)) targetSpeed = map(raw, MAX_REV_RAW, dynamicCenter - DEADZONE, -currentMaxSpeed, 0);
  else {
    targetSpeed = 0;
    if (abs(raw - dynamicCenter) < 100) dynamicCenter = (dynamicCenter * 199 + raw) / 200;
  }

  targetSpeed = constrain(targetSpeed, -currentMaxSpeed, currentMaxSpeed);
  smoothedSpeed = (smoothedSpeed * 0.9) + (targetSpeed * 0.1);
  if (targetSpeed == 0 && abs(smoothedSpeed) < 15) smoothedSpeed = 0;
  drive.speed = (int16_t)smoothedSpeed;

  esp_now_send(boardMac, (uint8_t *) &drive, sizeof(drive));

  // Обновляем дисплей
  updateDisplay();
  
  delay(30); 
}


// #include <esp_now.h>
// #include <WiFi.h>

// #define UART_RX 4
// #define UART_TX 5
// #define LIGHT_RELAY 10 
// HardwareSerial HoverSerial(1);

// uint8_t remoteMac[] = {0x08,0x92,0x72,0x7A,0x16,0x90};

// struct ControlData { 
//   int16_t steer; 
//   int16_t speed; 
//   int16_t light; 
// } incoming;

// // Переменные для защиты (Failsafe)
// unsigned long lastPacketTime = 0;
// const unsigned long FAILSAFE_TIMEOUT = 500; // 0.5 секунды тишины — и стоп

// void setup() {
//   HoverSerial.begin(115200, SERIAL_8N1, UART_RX, UART_TX);
//   pinMode(LIGHT_RELAY, OUTPUT);
//   digitalWrite(LIGHT_RELAY, LOW);

//   WiFi.mode(WIFI_STA);
//   esp_now_init();

//   esp_now_peer_info_t peerInfo = {};
//   memcpy(peerInfo.peer_addr, remoteMac, 6);
//   esp_now_add_peer(&peerInfo);

//   esp_now_register_recv_cb([](const uint8_t *mac, const uint8_t *data, int len) {
//     if (len == sizeof(incoming)) {
//       memcpy(&incoming, data, sizeof(incoming));
//       lastPacketTime = millis(); // Обновляем время при получении пакета
      
//       if (incoming.light == 1) digitalWrite(LIGHT_RELAY, HIGH);
//       else digitalWrite(LIGHT_RELAY, LOW);
//     }
//   });
// }
// void loop() {
//   // ПРОВЕРКА FAILSAFE
//   if (millis() - lastPacketTime > FAILSAFE_TIMEOUT) {
//     incoming.speed = 0;
//     incoming.steer = 0;
//   }

//   uint16_t start = 0xABCD;
  
//   // ВОЗВРАЩАЕМ ОРИГИНАЛЬНЫЙ РАСЧЕТ (без light)
//   // Контроллер гироборда ждет именно такую сумму из 3-х чисел
//   uint16_t checksum = (uint16_t)(start ^ incoming.steer ^ incoming.speed);
  
//   // Шлем только то, что понимает прошивка гироборда
//   HoverSerial.write((uint8_t*)&start, 2);
//   HoverSerial.write((uint8_t*)&incoming.steer, 2);
//   HoverSerial.write((uint8_t*)&incoming.speed, 2);
//   HoverSerial.write((uint8_t*)&checksum, 2);

//   // Чтение фидбека (без изменений)
//   static uint8_t buf[18];
//   static int idx = 0;
//   while (HoverSerial.available()) {
//     uint8_t b = HoverSerial.read();
//     buf[idx++] = b;
//     if (idx == 1 && buf[0] != 0xCD) idx = 0;
//     else if (idx == 2 && buf[1] != 0xAB) idx = 0;
//     if (idx == 18) {
//       esp_now_send(remoteMac, buf, 18);
//       idx = 0;
//       break; 
//     }
//   }

//   delay(50); 
// }