#include <Arduino.h>

#define LEDNUM 200
#define PIN 18
#define WifiWaitForConnection 40

void putLog(String s, bool lf = true);
void putLog(String s, bool lf );
void WifiStaConnect();
void OTASetup();
void Task1code(void * param);
void FadeIn(Color col);