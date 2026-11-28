
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClient.h>

// =============================================
// INTERNET CONTROL CENTER
// Created by DIY Elektronics
// AI Development Assistant: OpenAI ChatGPT
// SINGLE ROUTER EDITION
// =============================================

TFT_eSPI tft = TFT_eSPI();

// =============================================
// WIFI SETTINGS
// =============================================

const char* routerSSID = "ROUTER-SSID-NAME";
const char* routerPassword = "ROUTER-PASSWORD";

// =============================================
// NETWORK STATUS
// =============================================

bool internetOnline = false;

int internetLatencyMs = -1;

unsigned long connectedSince = 0;
unsigned long lastInternetTest = 0;
unsigned long lastReconnectAttempt = 0;

bool wasConnected = false;

const unsigned long INTERNET_INTERVAL = 60000;
const unsigned long RECONNECT_INTERVAL = 10000;

// =============================================
// DISPLAY SETTINGS
// =============================================

#define SCREEN_W 320
#define SCREEN_H 240

#define BG_COLOR       0x0841
#define HEADER_COLOR   0x10A2
#define CYAN_COLOR     0x07FF
#define GREEN_COLOR    0x07E0
#define WHITE_COLOR    TFT_WHITE
#define MUTED_COLOR    0x9CF3

// =============================================
// FUNCTION DECLARATIONS
// =============================================

void initializeDisplay();
void drawHeader();
void drawDashboard();
void drawConnectionUptime();
void maintainWiFiConnection();
void testInternet();

// =============================================
// DISPLAY INITIALIZATION
// =============================================

void initializeDisplay() {

    tft.init();
    tft.setRotation(1);
    tft.setSwapBytes(true);

    ledcSetup(0, 5000, 8);
    ledcAttachPin(21, 0);
    ledcWrite(0, 255);

    tft.fillScreen(BG_COLOR);
}

// =============================================
// HEADER
// =============================================

void drawHeader() {

    tft.fillRect(0, 0, SCREEN_W, 48, HEADER_COLOR);

    tft.setTextColor(CYAN_COLOR, HEADER_COLOR);
    tft.drawString("INTERNET CONTROL CENTER", 10, 5, 2);

    tft.setTextColor(WHITE_COLOR, HEADER_COLOR);
    tft.drawString("by DIY Elektronics", 11, 27, 1);
}

// =============================================
// MAIN DASHBOARD
// =============================================

void drawDashboard() {

    tft.fillScreen(BG_COLOR);

    drawHeader();

    // WIFI CONNECTION
    tft.setTextColor(WHITE_COLOR, BG_COLOR);
    tft.drawString("WIFI CONNECTION", 12, 56, 2);

    if (WiFi.status() == WL_CONNECTED) {

        tft.setTextColor(GREEN_COLOR, BG_COLOR);
        tft.drawRightString("CONNECTED", 305, 56, 2);

    } else {

        tft.setTextColor(TFT_RED, BG_COLOR);
        tft.drawRightString("DISCONNECTED", 305, 56, 2);
    }

    tft.drawFastHLine(10, 82, 300, MUTED_COLOR);

    // ROUTER NAME
    tft.setTextColor(WHITE_COLOR, BG_COLOR);
    tft.drawString("ROUTER:", 12, 91, 2);

    tft.setTextColor(CYAN_COLOR, BG_COLOR);
    tft.drawRightString(
        WiFi.status() == WL_CONNECTED ? WiFi.SSID() : routerSSID,
        305, 91, 2
    );

    // WIFI SIGNAL
    tft.setTextColor(WHITE_COLOR, BG_COLOR);
    tft.drawString("WIFI SIGNAL:", 12, 122, 2);

    if (WiFi.status() == WL_CONNECTED) {

        int rssi = WiFi.RSSI();

        tft.setTextColor(GREEN_COLOR, BG_COLOR);

        tft.drawRightString(
            String(rssi) + " dBm",
            305, 122, 2
        );

    } else {

        tft.setTextColor(TFT_RED, BG_COLOR);
        tft.drawRightString("NO SIGNAL", 305, 122, 2);
    }

    tft.drawFastHLine(10, 151, 300, MUTED_COLOR);

    // INTERNET STATUS
    tft.setTextColor(WHITE_COLOR, BG_COLOR);
    tft.drawString("INTERNET:", 12, 160, 2);

    if (internetOnline) {

        tft.setTextColor(GREEN_COLOR, BG_COLOR);
        tft.drawRightString("ONLINE", 305, 160, 2);

    } else {

        tft.setTextColor(TFT_RED, BG_COLOR);
        tft.drawRightString("OFFLINE", 305, 160, 2);
    }

    // INTERNET RESPONSE
    tft.setTextColor(WHITE_COLOR, BG_COLOR);
    tft.drawString("RESPONSE:", 12, 188, 2);

    if (internetLatencyMs >= 0) {

        tft.setTextColor(GREEN_COLOR, BG_COLOR);

        tft.drawRightString(
            String(internetLatencyMs) + " ms",
            305, 188, 2
        );

    } else {

        tft.setTextColor(TFT_RED, BG_COLOR);
        tft.drawRightString("-- ms", 305, 188, 2);
    }

    // UPTIME
    drawConnectionUptime();
}

// =============================================
// CONNECTION UPTIME
// =============================================

void drawConnectionUptime() {

    tft.fillRect(8, 218, 304, 20, BG_COLOR);

    tft.setTextColor(WHITE_COLOR, BG_COLOR);
    tft.drawString("UPTIME:", 12, 221, 1);

    if (WiFi.status() == WL_CONNECTED &&
        connectedSince > 0) {

        unsigned long seconds =
            (millis() - connectedSince) / 1000;

        unsigned long hours = seconds / 3600;

        unsigned long minutes =
            (seconds % 3600) / 60;

        char uptimeText[24];

        snprintf(
            uptimeText,
            sizeof(uptimeText),
            "%02lu h %02lu m",
            hours,
            minutes
        );

        tft.setTextColor(GREEN_COLOR, BG_COLOR);
        tft.drawRightString(uptimeText, 305, 221, 1);

    } else {

        tft.setTextColor(TFT_RED, BG_COLOR);
        tft.drawRightString("WAITING", 305, 221, 1);
    }
}

// =============================================
// INTERNET TEST
// =============================================

void testInternet() {

    if (WiFi.status() != WL_CONNECTED) {

        internetOnline = false;
        internetLatencyMs = -1;

        return;
    }

    WiFiClient client;
    HTTPClient http;

    http.setTimeout(3000);

    if (http.begin(
        client,
        "http://clients3.google.com/generate_204"
    )) {

        unsigned long startTime = millis();

        int httpCode = http.GET();

        unsigned long elapsed = millis() - startTime;

        internetOnline = (httpCode == 204);

        if (internetOnline) {
            internetLatencyMs = elapsed;
        } else {
            internetLatencyMs = -1;
        }

        http.end();

    } else {

        internetOnline = false;
        internetLatencyMs = -1;
    }

    Serial.print("INTERNET: ");
    Serial.println(internetOnline ? "ONLINE" : "OFFLINE");

    if (internetOnline) {

        Serial.print("RESPONSE TIME: ");
        Serial.print(internetLatencyMs);
        Serial.println(" ms");
    }
}

// =============================================
// WIFI RECONNECTION
// =============================================

void maintainWiFiConnection() {

    bool connected = (WiFi.status() == WL_CONNECTED);

    if (connected) {

        if (!wasConnected) {

            connectedSince = millis();
            wasConnected = true;

            Serial.println("WIFI CONNECTION RESTORED");

            Serial.print("IP ADDRESS: ");
            Serial.println(WiFi.localIP());

            testInternet();

            lastInternetTest = millis();

            drawDashboard();
        }

        return;
    }

    if (wasConnected) {

        Serial.println("WIFI CONNECTION LOST");

        wasConnected = false;
        connectedSince = 0;

        internetOnline = false;
        internetLatencyMs = -1;

        drawDashboard();
    }

    if (millis() - lastReconnectAttempt >=
        RECONNECT_INTERVAL) {

        Serial.println("ATTEMPTING WIFI RECONNECTION");

        WiFi.reconnect();

        lastReconnectAttempt = millis();
    }
}

// =============================================
// SETUP
// =============================================

void setup() {

    Serial.begin(115200);

    initializeDisplay();

    Serial.println();
    Serial.println("================================");
    Serial.println("INTERNET CONTROL CENTER");
    Serial.println("DIY Elektronics");
    Serial.println("SINGLE ROUTER EDITION");
    Serial.println("================================");

    WiFi.mode(WIFI_STA);

    WiFi.setAutoReconnect(true);

    WiFi.begin(
        routerSSID,
        routerPassword
    );

    lastInternetTest = millis() - INTERNET_INTERVAL;
    lastReconnectAttempt = millis();

    drawDashboard();
}

// =============================================
// MAIN LOOP
// =============================================

void loop() {

    maintainWiFiConnection();

    if (WiFi.status() == WL_CONNECTED) {

        if (millis() - lastInternetTest >=
            INTERNET_INTERVAL) {

            testInternet();

            lastInternetTest = millis();

            drawDashboard();
        }
    }

    static unsigned long lastDisplayUpdate = 0;

    if (millis() - lastDisplayUpdate >= 1000) {

        drawConnectionUptime();

        lastDisplayUpdate = millis();
    }

    delay(50);
}
