#ifndef WEB_SERVER_HANDLER_H
#define WEB_SERVER_HANDLER_H

#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include "RobotManager.h"
#include "SafeModeManager.h"
#include "WebInterface.h"

class WebServerHandler {
private:
    RobotManager* _robot;
    SafeModeManager* _safeMode;
    AsyncWebServer _server;
    AsyncWebSocket _ws;

    // WebSocket event handlers
    void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, 
                   AwsEventType type, void *arg, uint8_t *data, size_t len);
    void handleWebSocketMessage(void *arg, uint8_t *data, size_t len, AsyncWebSocketClient *client);
    
    // Static wrapper cho event handler
    static void onWsEventStatic(AsyncWebSocket *server, AsyncWebSocketClient *client,
                               AwsEventType type, void *arg, uint8_t *data, size_t len);

public:
    WebServerHandler(RobotManager* robot, SafeModeManager* safeMode);
    void begin();
    void stop();  // Dừng server khi chuyển mode
    void loop();
};

#endif
