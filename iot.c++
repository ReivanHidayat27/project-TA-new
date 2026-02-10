#define S2 2        /Define S2 Pin Number of ESP32/ 
#define S3 15       /Define S3 Pin Number of ESP32/
#define sensorOut 4 /Define Sensor Output Pin Number of ESP32/
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EEPROM.h>       
#include <WiFiManager.h> 

#define SCREEN_WIDTH 128  
#define SCREEN_HEIGHT 64  

#define OLED_RESET -1        
#define SCREEN_ADDRESS 0x3C 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define EEPROM_SIZE 512  
#define RESET_BUTTON 5   

#define BOT_TOKEN ""

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

/* Variables */
int Red = 0;
int Green = 0;
int Blue = 0;
int Frequency = 0;
bool statusUang = 0;
bool msg = 0;
int Uang = 0;
int lastUang = -1;   
String chatID = "";  


#include <HTTPClient.h>

void sendDataToServer(int red, int green, int blue, int freq, bool statusUang, int uang) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin("http://YOUR_SERVER_IP:5000/update_data");  
        http.addHeader("Content-Type", "application/json");
        
        String jsonData = "{";
        jsonData += "\"red\":" + String(red) + ",";
        jsonData += "\"green\":" + String(green) + ",";
        jsonData += "\"blue\":" + String(blue) + ",";
        jsonData += "\"frequency\":" + String(freq) + ",";
        jsonData += "\"status_uang\":" + String(statusUang ? 1 : 0) + ",";
        jsonData += "\"uang\":" + String(uang);
        jsonData += "}";
        
        int httpResponseCode = http.POST(jsonData);
        if (httpResponseCode > 0) {
            Serial.println("Data sent successfully");
        } else {
            Serial.println("Error sending data");
        }
        http.end();
    }
}

sendDataToServer(Red, Green, Blue, Frequency, statusUang, Uang);