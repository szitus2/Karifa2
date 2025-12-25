#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <array>

#include "MwwLed.h"
#include "ledmain.h"

MwwLedStrip strip;
int ind;
int width;

int WifiRetryCounter;
int WifiRetryDelayCounter;
bool WifiConnected = false;

String WifiSSID;
String WifiPasswd;
bool DEBUG = true;
int actualColor;

TaskHandle_t Task1;

void setup() {
  Serial.begin(115200);
  Serial.println("Program Start..-");


  strip = MwwLedStrip(PIN, LEDNUM);
  strip.Clear(Colors.Black);
  strip.Show();

  WifiSSID = "LNW24";
  WifiPasswd = "KeltikeMamuska087";

  WifiStaConnect( );

  OTASetup();

  
  // put your setup code here, to run once:
  
  ind = 0;
  width = 10;

  /*
  delay(1000);
  strip.FadeIn(Colors.Green);  

  delay(2000);
  for (int f = 0; f <= 640; ++f) {
    strip.RainbowCycle(1, 256, 1.0 * f / LEDNUM, 1, 5);
  }
  delay(1000);
  */

  actualColor = 4;

  randomSeed(analogRead(0));

}
  

void loop() {


  //Only warm white alternating odd/even fade in / fade out for 2025
  const Color ww = Color(255, 100, 10);
  strip.AlterFade(ww, 1.005, 2, false);
  delay(1000);
  strip.AlterFade(ww, 1.005, 2, true);
  delay(1000);
  return;

  // Rainbow color movement
  strip.RainbowCycle(768 * 10, 256, 640.00 / LEDNUM, 1, 10);
  for (int f = 0; f <= 640; ++f) {
    strip.RainbowCycle(1, (256 + f ) % 768,  (640.0 - f) / LEDNUM, 1, 5);
  }

  //FadeCrossColors
  strip.Fill(Colors.Black, 10);
  strip.FadeIn(ColorArr[actualColor]);
  for (int i = 0; i < 10; i++) {
    int nextColor = random(8) + 1;
    strip.FadeCrossColors(actualColor, nextColor, 3);
    actualColor = nextColor;
    delay(10000);
  }
  strip.FadeOut(ColorArr[actualColor]);

  //Rainbow colors veertically
  int leds[] = {50,40,35,30,25,10,6,4};
  strip.VerticalRainbow(10000, sizeof(leds) / sizeof(leds[0]), leds, 256, 64, 1, 10 );
  
  //scroll colors by 5
  //strip.Clear(ColorArr[actualColor]);
  for (int i = 0; i < 40; i++) {
    actualColor = random(8) + 1;
    for (int j = 0; j < 5; j++) {
      strip.ScrollUp(false, ColorArr[actualColor]);
      strip.Show();
      delay(20);
    }
    
  }

  for (int i = 0; i < 10; i++) {
    actualColor = random(8) + 1;
    for (int j = 0; j < 5; j++) {
      strip.ScrollUp(false, ColorArr[actualColor]);
      strip.Show();
      delay(100);
    }
    delay(4000);
  }

  
}

void putLog(String s, bool lf ) {
  if (DEBUG) {
    if (lf) {
      Serial.println(s);
    }
    else {
      Serial.print(s);
    }
  }
}

void WifiStaConnect() {
  WifiRetryCounter++;
  WifiRetryDelayCounter = 0;
  putLog("Trying to connect to Wifi: " + WifiSSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WifiSSID.c_str(), WifiPasswd.c_str());
  // Wait for connection  
  int f = 0;
  while ((WiFi.status() != WL_CONNECTED) && (f < WifiWaitForConnection)) {
    delay(500);
    putLog(".", false);
    ++f;
  }
  putLog(String(""));
  WifiConnected = (f < WifiWaitForConnection);
  if (WifiConnected) {
    putLog("Connected to " + WifiSSID);
    putLog("IP address: ",false); 
    putLog(WiFi.localIP().toString());
  }
  else {
    putLog("Connecting to SSID: \"" + WifiSSID + "\" has failed. Will try to connect later.");
  }
}

void OTASetup() {
  // Port defaults to 3232
   ArduinoOTA.setPort(3232);

  // Hostname defaults to esp3232-[MAC]
  ArduinoOTA.setHostname("KarifaOTA");

  // No authentication by default
  // ArduinoOTA.setPassword("admin");

  // Password can be set with it's md5 value as well
  // JakuzziOTA#1972
  // 14504dc2767664b03e6660552a888f52

  // KarifaOTA1972
  // fa20dc5dc86d9fe411729325d4c9ff22 
  ArduinoOTA.setPasswordHash("fa20dc5dc86d9fe411729325d4c9ff22");

  ArduinoOTA
    .onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH)
        type = "sketch";
      else // U_SPIFFS
        type = "filesystem";

      // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
      Serial.println("Start updating " + type);
    })
    .onEnd([]() {
      Serial.println("\nEnd");
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
    })
    .onError([](ota_error_t error) {
      Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
      else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
      else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
      else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
      else if (error == OTA_END_ERROR) Serial.println("End Failed");
    });

  ArduinoOTA.begin();

  delay(100);

  xTaskCreatePinnedToCore(
                    Task1code,   /* Task function. */
                    "Task1",     /* name of task. */
                    10000,       /* Stack size of task */
                    NULL,        /* parameter of the task */
                    1,           /* priority of the task */
                    &Task1,      /* Task handle to keep track of created task */
                    0);          /* pin task to core 0 */                  
  delay(500); 
}

void Task1code(void * param) {
  Serial.print("OTA Task running on core ");
  Serial.println(xPortGetCoreID());

  for(;;){
    //Handle OTA
    if (WifiConnected) {
      ArduinoOTA.handle();
    }
    delay(1000);
  } 
}


/*
void FadeIn(Color col) {
  float scf = 1;
  while (scf < 100 ) {
    int sc = scf;
    //Color c1 = col.Scale(sc);
    //Serial.println("Scale: " + String(sc) + "; R: " + String(c1.R) + "; G: " + String(c1.G) + "; B: " + String(c1.B));
    for (int pixel = 0; pixel < LEDNUM; pixel++) {
      strip.SetPixel(pixel, col.Scale(sc));
    }
    strip.Show();
    scf *= 1.03;
  }

  for (int pixel = 0; pixel < LEDNUM; pixel++) {
      strip.SetPixel(pixel, col);
    }
}

*/