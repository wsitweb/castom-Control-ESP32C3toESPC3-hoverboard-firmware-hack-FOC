// #ifndef BLUETOOTH_CONTROLLER_H
// #define BLUETOOTH_CONTROLLER_H

// #include <NimBLEDevice.h>

// extern int32_t targetSpeed;
// extern volatile uint8_t pendingButton;
// extern bool isConnectedGlobal;
// extern NimBLEClient* pClient;

// void notifyCB(NimBLERemoteCharacteristic* pChr, uint8_t* pData, size_t len, bool isNotify) {
//     if (len < 1) return;

//     // ЛОГ (як ти просив, нічого не чистимо)
//     Serial.print("BLE Data [len:"); Serial.print(len); Serial.print("]: ");
//     for(int i=0; i<len; i++) { Serial.printf("%02X ", pData[i]); }
//     Serial.println();

//     uint8_t cmd = pData[0];

//     // ГАЗ ТА РЕВЕРС (01 та 08)
//     if (cmd == 0x01 && len == 4) {
//         targetSpeed = 500; 
//     } 
//     else if (cmd == 0x08 && len == 4) {
//         targetSpeed = -500;
//     } 
//     // ЗМІНА ШВИДКОСТІ ТА СВІТЛО (якщо пакет короткий)
//     else if (cmd == 0x01 && len == 1) {
//         pendingButton = 10; // D
//     }
//     else if (cmd == 0x02) {
//         pendingButton = 20; // C
//     }
//     // СТОП (Тільки якщо прийшов чистий нуль довжиною 4)
//     else if (cmd == 0x00 && len == 4) {
//         targetSpeed = 0;
//     }
// }

// bool connectToMyDevice() {
//     NimBLEScan* pScan = NimBLEDevice::getScan();
//     pScan->start(2, false);
//     NimBLEScanResults results = pScan->getResults();
//     for (int i = 0; i < results.getCount(); i++) {
//         NimBLEAdvertisedDevice device = results.getDevice(i);
//         if (device.haveName() && device.getName().find("VR") != std::string::npos) {
//             if(pClient) NimBLEDevice::deleteClient(pClient);
//             pClient = NimBLEDevice::createClient();
//             if (pClient->connect(device.getAddress())) {
//                 NimBLERemoteService* pSvc = pClient->getService("1812");
//                 if (pSvc) {
//                     auto pChars = pSvc->getCharacteristics(true);
//                     for(auto &pChr : *pChars) {
//                         if(pChr->canNotify()) pChr->subscribe(true, notifyCB);
//                     }
//                 }
//                 isConnectedGlobal = true; return true;
//             }
//         }
//     }
//     return false;
// }
// #endif