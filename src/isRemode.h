#ifdef IS_REMOTE

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define POT_PIN 2       // курок (АЦП)
#define SDA_PIN 5       // I2C SDA
#define SCL_PIN 6       // I2C SCL

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int potCenter = 2048;
float smoothSpd = 0;
uint32_t packetsCount = 0;

// --- вспомогательные иконки ---
void drawSignal(int x, int y, bool conn) {
    if (!conn) {
        display.drawLine(x, y, x + 6, y + 6, WHITE);
        display.drawLine(x + 6, y, x, y + 6, WHITE);
    } else {
        display.fillRect(x, y + 1, 8, 1, WHITE);
        display.fillRect(x, y + 3, 8, 1, WHITE);
        display.fillRect(x, y + 5, 8, 1, WHITE);
    }
}

// --- обновление дисплея ---
void updateDisplay(float speed, int battery, int load, bool conn) {
    display.clearDisplay();
    display.setTextColor(WHITE);

    // --- верхняя панель ---
    drawSignal(5, 1, conn);
    display.drawLine(0, 9, 128, 9, WHITE);

    // --- скорость крупно ---
    display.setTextSize(2);
    display.setCursor(20, 15);
    display.printf("%d", (int)speed);
    display.setTextSize(1);
    display.print(" km/h");

    // --- батарея ---
    display.setCursor(0, 40); display.print("BAT");
    display.drawRect(25, 40, 100, 7, WHITE);
    int batWidth = map(constrain(battery, 0, 100), 0, 100, 0, 96);
    display.fillRect(27, 42, batWidth, 3, WHITE);

    // --- ток / нагрузка ---
    display.setCursor(0, 52); display.print("CUR");
    display.drawRect(25, 52, 100, 7, WHITE);
    int loadWidth = map(constrain(load, 0, 100), 0, 100, 0, 96);
    display.fillRect(27, 54, loadWidth, 3, WHITE);

    display.display();
}

// --- SETUP ---
void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED INIT FAIL");
        while(true);
    }

    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setCursor(10,20);
    display.setTextSize(1);
    display.print("CALIBRATING...");
    display.display();

    // --- калибровка курка ---
    long sum = 0;
    for(int i=0;i<50;i++){
        sum += analogRead(POT_PIN);
        delay(15);
    }
    potCenter = sum / 50;

    // --- ESP-NOW ---
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    if(esp_now_init() != ESP_OK){
        Serial.println("ESP-NOW INIT FAIL");
        while(true);
    }

    esp_now_register_recv_cb(OnDataRecv);

    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, boardMac, 6);
    peer.channel = 0;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;

    if (esp_now_add_peer(&peer) != ESP_OK) Serial.println("Peer add fail");
}

// --- LOOP ---
void loop() {
    int raw = analogRead(POT_PIN);
    int target = 0;

    // --- мертвая зона ---
    if(abs(raw - potCenter) > 150){
        if(raw > potCenter) target = map(raw, potCenter, 4095, 0, 800);
        else target = map(raw, 0, potCenter, -800, 0);
    }

    // --- плавное управление ---
    smoothSpd = smoothSpd * 0.9 + target * 0.1;
    ctrl.spd = (int16_t)smoothSpd;
    ctrl.cs = ctrl.st ^ ctrl.str ^ ctrl.spd;

    // --- отправка команд ---
    static uint32_t ts=0;
    if(millis()-ts > 40){
        esp_now_send(boardMac, (uint8_t*)&ctrl, sizeof(ctrl));
        ts = millis();
        packetsCount++;
    }

    // --- обновление дисплея ---
    bool connected = (millis() - lastRecv < 1000);
    float speed = (fb.speedL + fb.speedR) / 2.0;
    int battery = fb.batV / 100;
    int load = abs(fb.cmd1) / 10;  // приблизительно ток
    updateDisplay(speed, battery, load, connected);
}

#endif