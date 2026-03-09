#ifndef CALIBRATION_SERVER_H
#define CALIBRATION_SERVER_H

#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include "SystemMode.h"
#include "ServoDriver.h"

// ==========================================
// CALIBRATION SERVER
// ==========================================
// Web server riêng cho calibration mode.
// Tách biệt hoàn toàn với control mode web server.

class CalibrationServer {
public:
    CalibrationServer();
    
    // Khởi động server (chỉ gọi khi vào calibration mode)
    void begin();
    
    // Dừng server (khi thoát calibration mode)
    void stop();
    
    // Xử lý trong loop
    void loop();

private:
    AsyncWebServer _server;
    AsyncWebSocket _ws;
    bool _running;
    
    // WebSocket event handlers
    static void onWsEventStatic(AsyncWebSocket* server, AsyncWebSocketClient* client,
                                AwsEventType type, void* arg, uint8_t* data, size_t len);
    void onWsEvent(AsyncWebSocket* server, AsyncWebSocketClient* client,
                   AwsEventType type, void* arg, uint8_t* data, size_t len);
    void handleWebSocketMessage(void* arg, uint8_t* data, size_t len, 
                                AsyncWebSocketClient* client);
    
    // Gửi trạng thái hiện tại đến client
    void sendStatus(AsyncWebSocketClient* client);
    void broadcastStatus();
};

#endif
