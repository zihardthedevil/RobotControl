#include "CalibrationServer.h"
#include "CalibrationUI.h"
#include <ArduinoJson.h>

// Static instance cho callback
static CalibrationServer* s_instance = nullptr;

CalibrationServer::CalibrationServer() : _server(80), _ws("/ws_calib"), _running(false) {
    s_instance = this;
}

void CalibrationServer::begin() {
    if (_running) return;
    
    Serial.println("CalibrationServer: Starting...");
    
    // WebSocket event handler
    _ws.onEvent(onWsEventStatic);
    _server.addHandler(&_ws);
    
    // Serve calibration page
    _server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
        request->send_P(200, "text/html", CALIBRATION_PAGE);
    });
    
    // Route để chuyển về control mode
    _server.on("/control", HTTP_GET, [](AsyncWebServerRequest* request) {
        // Sẽ được xử lý bởi main.cpp
        request->send(200, "text/plain", "Switching to control mode...");
    });
    
    _server.begin();
    _running = true;
    
    Serial.println("CalibrationServer: Ready on port 80");
    Serial.println("  → WebSocket: /ws_calib");
}

void CalibrationServer::stop() {
    if (!_running) return;
    
    // Đóng tất cả WebSocket clients trước
    _ws.closeAll();
    delay(100);  // Cho WebSocket clients kịp disconnect
    
    _server.end();
    _running = false;
    
    delay(200);  // Cho socket kịp giải phóng hoàn toàn
    Serial.println("CalibrationServer: Stopped");
}

void CalibrationServer::loop() {
    if (!_running) return;
    _ws.cleanupClients();
}

void CalibrationServer::onWsEventStatic(AsyncWebSocket* server, AsyncWebSocketClient* client,
                                        AwsEventType type, void* arg, uint8_t* data, size_t len) {
    if (s_instance) {
        s_instance->onWsEvent(server, client, type, arg, data, len);
    }
}

void CalibrationServer::onWsEvent(AsyncWebSocket* server, AsyncWebSocketClient* client,
                                  AwsEventType type, void* arg, uint8_t* data, size_t len) {
    switch (type) {
        case WS_EVT_CONNECT:
            Serial.printf("Calibration WS: Client #%u connected\n", client->id());
            sendStatus(client);
            break;
            
        case WS_EVT_DISCONNECT:
            Serial.printf("Calibration WS: Client #%u disconnected\n", client->id());
            break;
            
        case WS_EVT_DATA:
            handleWebSocketMessage(arg, data, len, client);
            break;
            
        default:
            break;
    }
}

void CalibrationServer::handleWebSocketMessage(void* arg, uint8_t* data, size_t len,
                                               AsyncWebSocketClient* client) {
    AwsFrameInfo* info = (AwsFrameInfo*)arg;
    
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
        data[len] = 0;
        
        JsonDocument doc;
        if (deserializeJson(doc, (char*)data)) {
            client->text("{\"error\":\"Invalid JSON\"}");
            return;
        }
        
        const char* action = doc["action"];
        if (!action) {
            client->text("{\"error\":\"Missing action\"}");
            return;
        }
        
        // Action: select servo
        if (strcmp(action, "select") == 0) {
            int servo = doc["servo"] | -1;
            if (servo >= 0 && servo < TOTAL_SERVOS) {
                ServoDriver::enableCalibration(servo);
                broadcastStatus();
            }
        }
        // Action: adjust pulse by delta
        else if (strcmp(action, "adjust") == 0) {
            int delta = doc["delta"] | 0;
            int newPulse = ServoDriver::getCalibrationPulse() + delta;
            ServoDriver::setCalibrationPulse(newPulse);
            broadcastStatus();
        }
        // Action: set pulse directly
        else if (strcmp(action, "set") == 0) {
            int pulse = doc["pulse"] | 1500;
            ServoDriver::setCalibrationPulse(pulse);
            broadcastStatus();
        }
        // Action: exit calibration
        else if (strcmp(action, "exit") == 0) {
            ServoDriver::disableCalibration();
            broadcastStatus();
            // Lưu ý: main.cpp sẽ xử lý việc chuyển mode
        }
    }
}

void CalibrationServer::sendStatus(AsyncWebSocketClient* client) {
    JsonDocument doc;
    doc["servo"] = ServoDriver::getCalibratingServoId();
    doc["pulse"] = ServoDriver::getCalibrationPulse();
    
    char buffer[64];
    serializeJson(doc, buffer);
    client->text(buffer);
}

void CalibrationServer::broadcastStatus() {
    JsonDocument doc;
    doc["servo"] = ServoDriver::getCalibratingServoId();
    doc["pulse"] = ServoDriver::getCalibrationPulse();
    
    char buffer[64];
    serializeJson(doc, buffer);
    _ws.textAll(buffer);
}
