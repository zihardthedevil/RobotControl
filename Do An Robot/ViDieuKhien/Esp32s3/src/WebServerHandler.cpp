#include "WebServerHandler.h"
#include <ArduinoJson.h>

// Thông tin WiFi Access Point
const char* ssid = "Robot_17DOF";
const char* password = "12345678";

// Static instance để có thể reference trong static callback
static WebServerHandler* s_instance = nullptr;

// Khởi tạo server port 80 và WebSocket endpoint
WebServerHandler::WebServerHandler(RobotManager* robot, SafeModeManager* safeMode) : _server(80), _ws("/ws") {
    _robot = robot;
    _safeMode = safeMode;
    s_instance = this;
}

void WebServerHandler::begin() {
    // Thiết lập SoftAP
    WiFi.softAP(ssid, password);
    IPAddress myIP = WiFi.softAPIP();
    Serial.print("Access Point Started! IP address: ");
    Serial.println(myIP);

    // Đăng ký WebSocket event handler
    _ws.onEvent(onWsEventStatic);
    _server.addHandler(&_ws);

    // Serve trang HTML chính
    _server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send_P(200, "text/html", PAGE_MAIN);
    });

    // Bắt đầu server
    _server.begin();
    Serial.println("HTTP server started");
    Serial.println("WebSocket server started on /ws");
}

void WebServerHandler::stop() {
    _ws.closeAll();
    delay(100);  // Cho WebSocket clients kịp disconnect
    
    _server.end();
    
    delay(200);  // Cho socket kịp giải phóng hoàn toàn
    Serial.println("Control WebServer stopped");
}

void WebServerHandler::loop() {
    // AsyncWebServer tự quản lý connections, không cần gọi handleClient() như WebServer
    // Chỉ cần cleanup các clients đã disconnect
    _ws.cleanupClients();
}

// Static wrapper để gọi member function
void WebServerHandler::onWsEventStatic(AsyncWebSocket *server, AsyncWebSocketClient *client,
                                       AwsEventType type, void *arg, uint8_t *data, size_t len) {
    if (s_instance) {
        s_instance->onWsEvent(server, client, type, arg, data, len);
    }
}

// WebSocket event handler chính
void WebServerHandler::onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client,
                                 AwsEventType type, void *arg, uint8_t *data, size_t len) {
    switch(type) {
        case WS_EVT_CONNECT:
            Serial.printf("WebSocket client #%u connected from %s\n", 
                         client->id(), client->remoteIP().toString().c_str());
            // Gửi welcome message
            client->text("{\"status\":\"connected\",\"msg\":\"Robot 17-DOF ready\"}");
            break;
            
        case WS_EVT_DISCONNECT:
            Serial.printf("WebSocket client #%u disconnected\n", client->id());
            break;
            
        case WS_EVT_DATA:
            handleWebSocketMessage(arg, data, len, client);
            break;
            
        case WS_EVT_PONG:
        case WS_EVT_ERROR:
            break;
    }
}

// Xử lý WebSocket message
void WebServerHandler::handleWebSocketMessage(void *arg, uint8_t *data, size_t len, 
                                              AsyncWebSocketClient *client) {
    AwsFrameInfo *info = (AwsFrameInfo*)arg;
    
    // Chỉ xử lý text frame hoàn chỉnh
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
        // Null-terminate data
        data[len] = 0;
        
        // Parse JSON
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, (char*)data);
        
        if (error) {
            Serial.print("JSON parse error: ");
            Serial.println(error.c_str());
            client->text("{\"status\":\"error\",\"msg\":\"Invalid JSON\"}");
            return;
        }
        
        const char* action = doc["action"];
        
        if (action == nullptr) {
            client->text("{\"status\":\"error\",\"msg\":\"Missing action\"}");
            return;
        }
        
        // Xử lý action: move (pose commands)
        if (strcmp(action, "move") == 0) {
            const char* pose = doc["pose"];
            int timeMs = doc["time"] | 1000; // Default 1000ms
            
            if (pose == nullptr) {
                client->text("{\"status\":\"error\",\"msg\":\"Missing pose\"}");
                return;
            }
            
            Serial.print("WebSocket Command Pose: ");
            Serial.println(pose);
            
            // === SAFE MODE: Gọi SafeModeManager (tuần tự) thay vì RobotManager (song song) ===
            if (strcmp(pose, "stand") == 0) _safeMode->poseStandSafe(300);
            else if (strcmp(pose, "squat") == 0) _safeMode->poseSquatSafe(300);
            else if (strcmp(pose, "hello") == 0) _safeMode->poseHelloSafe(500);
            else if (strcmp(pose, "respect") == 0) _safeMode->poseRespectSafe(300);
            else if (strcmp(pose, "relax") == 0) _safeMode->poseRelaxSafe(300);
            else {
                client->text("{\"status\":\"error\",\"msg\":\"Unknown pose\"}");
                return;
            }
            
            client->text("{\"status\":\"ok\",\"action\":\"move\"}");
        }
        // Xử lý action: setAngle (servo control)
        else if (strcmp(action, "setAngle") == 0) {
            if (!doc["id"].is<JsonVariant>() || !doc["value"].is<JsonVariant>()) {
                client->text("{\"status\":\"error\",\"msg\":\"Missing id or value\"}");
                return;
            }
            
            int id = doc["id"];
            int value = doc["value"];
            
            // Validate
            if (id < 0 || id > 16 || value < 0 || value > 180) {
                client->text("{\"status\":\"error\",\"msg\":\"Invalid id or value\"}");
                return;
            }
            
            // Thời gian phản hồi nhanh cho slider (100ms) để di chuyển mượt
            _robot->setServoRaw(id, value, 100);
            
            // Response ngắn gọn để giảm traffic
            client->text("{\"status\":\"ok\"}");
        }
        else {
            client->text("{\"status\":\"error\",\"msg\":\"Unknown action\"}");
        }
    }
}
