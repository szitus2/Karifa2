#include "Arduino.h"
#include "esp32-hal.h"
#include "MwwLed.h"

#define LedTimeMulti 1.2
#define LongDuration 8
#define ShortDuration 4

Colors_t Colors;

Color ColorArr[] {Colors.Black, Colors.Red, Colors.Green, Colors.Blue, Colors.Yellow, Colors.Purple, Colors.Cyan, Colors.White, Colors.Orange};

MwwLedStrip::MwwLedStrip(int pin, int NumOfLeds)
{
    Serial.println("Strip Init: Leds: " + String(NumOfLeds));
    ledNum = NumOfLeds;
    writeDelay = LedTimeMulti * ledNum * 24 + 50
    ;
    ledData = new rmt_data_t[ledNum * 24];
    if ((ledStrip = rmtInit(pin, true, RMT_MEM_64)) == NULL)
    {
        Serial.println("Initialization of Led Strip has failed\n");
    }
    float realTick = rmtSetTick(ledStrip, 100);
    Serial.printf("Strip real tick set to: %fns\n", realTick);
    Serial.println("Strip delay for write: " + String(writeDelay));
}

MwwLedStrip::MwwLedStrip() {
   
}

MwwLedStrip::~MwwLedStrip()
{
}

void MwwLedStrip::SetPixel(int pixel, Color col) {
    int i = pixel * 24;
    for (int f = 0; f < 3; f++) {
        int subp;
        switch (f)
        {
        case 0:
            subp = col.R;
            break;
        case 1:
            subp = col.G;
            break;
        case 2:
            subp = col.B;
            break;
        } 
        for (byte bit = 0; bit < 8; bit++) {
            if (subp & (1<<(7 - bit))) {
                //If subpixel's bit is 1, set values for 1
                ledData[i].level0 = 1;
                ledData[i].duration0 = LongDuration;
                ledData[i].level1 = 0;
                ledData[i].duration1 = ShortDuration;
            }
            else {
                //If subpixel's bit is 0, set values for 0
                ledData[i].level0 = 1;
                ledData[i].duration0 = ShortDuration;
                ledData[i].level1 = 0;
                ledData[i].duration1 = LongDuration;
            }
            i++;
        }
    }
}

void MwwLedStrip::ScrollUp(bool roll, Color col) {
    rmt_data_t tmpLedData[24];
    for (int f = 0; f < 24; ++f) {
        tmpLedData[f] = ledData[(ledNum - 1) * 24 + f];
    } 
    for (int f = ledNum - 1; f > 0; --f) {
        for (int g = 0; g < 24; ++g) {
            ledData[f * 24 + g] = ledData[(f-1) * 24 + g]; 
        }
    }
    if (roll) {
        for (int f = 0; f < 24; ++f) {
        ledData[f] = tmpLedData[f];
    } 
    }
    else {
        SetPixel(0, col);
    }
}

void MwwLedStrip::ScrollDown(bool roll, Color col) {
    rmt_data_t tmpLedData[24];
    for (int f = 0; f < 24; ++f) {
        tmpLedData[f] = ledData[f];
    } 
    for (int f = 0; f < ledNum - 1; ++f) {
        for (int g = 0; g < 24; ++g) {
            ledData[(f) * 24 + g] = ledData[(f+1) * 24 + g]; 
        }
    }
    if (roll) {
        for (int f = 0; f < 24; ++f) {        
        ledData[(ledNum - 1) * 24 + f] = tmpLedData[f];
    } 
    }
    else {
        SetPixel(ledNum-1, col);
    }
}

void MwwLedStrip::Clear(Color col) {
    for (int f = 0; f < ledNum; ++f) {
        SetPixel(f, col);
    }
}

void MwwLedStrip::Fill(Color col, int dela) {
    for (int f = 0; f < ledNum; ++f) {
        SetPixel(f, col);
        Show();
        delay(dela);
    }
}

void MwwLedStrip::RainbowCycle(int frames, float pixelAdvance, int frameAdvance, int dly) {
    MwwLedStrip::RainbowCycle(frames, 0, pixelAdvance, frameAdvance, dly);
}

Color MwwLedStrip::HueToColor(int hue) {
    byte phase = hue >> 8;
    byte val = hue & 0xff;
    switch (phase)
    {
        case 0:
            return Color(~val, val, 0);
        case 1:
            return Color(0, ~val, val);
        case 2:
            return Color(val, 0, ~val);
    }
    return Color(val, 0, ~val);
}

void MwwLedStrip::RainbowCycle(int frames, int startPixelHue, float pixelAdvance, int frameAdvance, int dly) {
    float fhue = 0;
    int hue;
    int firstPixelHue = startPixelHue;
    for (int frame = 0; frame < frames; ++frame) {
        hue = firstPixelHue;
        fhue = hue;
        for (int pixel = 0; pixel < ledNum; ++pixel) {
            //byte phase = hue >> 8;
            //byte val = hue & 0xff;
            //Serial.println("Phase: " + String(phase) + "; Value: " + String(val));
            /*
            switch (phase)
            {
                case 0:
                    SetPixel(pixel, Color(~val, val, 0));
                    break;
                case 1:
                    SetPixel(pixel, Color(0, ~val, val));
                    break;
                case 2:
                    SetPixel(pixel, Color(val, 0, ~val));
                    break;
            }
            */

            SetPixel(pixel, HueToColor(hue));
            fhue += pixelAdvance;
            if (fhue >= 768) fhue -= 768;
            hue = fhue;
        }   
        Show();
        delay(dly);
        firstPixelHue += frameAdvance;
        if (firstPixelHue >= 768) firstPixelHue -= 768;
    }    
}

void MwwLedStrip::VerticalRainbow(int frames, int lineCount, int ledLines[], int startLineHue, float lineAdvance, int frameAdvance, int dly) {
    float fhue;
    int hue;
    int firstLineHue = startLineHue;
    int lines = lineCount;        
    for (int frame = 0; frame < frames; ++frame) {
        hue = firstLineHue;
        fhue = hue;
        int pixel = 0;
        for (int al = 0; al < lines; al++) {
            for(int f = 0; f < ledLines[al]; f++) {
                SetPixel(pixel, HueToColor(hue));
                pixel ++;
            }
            fhue += lineAdvance;
            if (fhue >= 768) fhue -= 768;
            hue = fhue;
        }
        Show();
        delay(dly);
        firstLineHue += frameAdvance;
        if (firstLineHue >= 768) firstLineHue -= 768;
    }
}

void MwwLedStrip::KnightRider(int width, float spd, float focus, Color col) {
    for (float poz = 0; poz <= width; poz += spd) {
        for (int pixel = 0; pixel < ledNum; ++pixel) {
            int pixpoz = pixel % width;            
            SetPixel(pixel, col.Scale(100 / exp(abs(poz - pixpoz) * focus)));
        }
        Show();
        //delay(1);
    }
    for (float poz = width; poz >= 0; poz -= spd) {
        for (int pixel = 0; pixel < ledNum; ++pixel) {
            int pixpoz = pixel % width;            
            SetPixel(pixel, col.Scale(100 / exp(abs(poz - pixpoz) * focus)));
        }
        Show();
        //delay(1);
    }
}

void MwwLedStrip::Marquee(int width, Color col, int dela) {
    for (int i = 0; i < width; ++i) {
        for (int pixel = 0; pixel < ledNum; ++pixel) {
            if (pixel % width == i) {
                SetPixel(pixel, col);
            }
            else {
                SetPixel(pixel, Colors.Black);
            }
        }
        Show();
        delay(dela);
    }
}

void MwwLedStrip::FadeIn(Color col) {
    FadeIn(col, 1.03, 0);
}

void MwwLedStrip::FadeIn(Color col, float fact, int dela) {
    float scf = 10;
    while (scf < 100 ) {
        int sc = scf;
        for (int pixel = 0; pixel < ledNum; pixel++) {
            SetPixel(pixel, col.Scale(sc));
        }
        Show();
        scf *= fact;
        delay(dela);
    }
    for (int pixel = 0; pixel < ledNum; pixel++) {
      SetPixel(pixel, col);
    }
    Show();
    delay(dela);
}

void MwwLedStrip::FadeOut(Color col) {
    FadeOut(col, 1.03, 0);
}

void MwwLedStrip::FadeOut(Color col, float fact, int dela) {
    float scf = 100;
    while (scf > 10 ) {
        int sc = scf;
        for (int pixel = 0; pixel < ledNum; pixel++) {
            SetPixel(pixel, col.Scale(sc));
        }
        Show();
        scf /= fact;
        delay(dela);
    }
    /*
    for (int pixel = 0; pixel < ledNum; pixel++) {
      SetPixel(pixel, Colors.Black);
    }
    Show();
    */
    delay(dela);
}

void MwwLedStrip::FadeCrossColors(int actualColor, int nextColor, int dela) {
    for (int i = 0; i <= 100; i++) {
      Color col = ColorArr[actualColor].ScaleTo(ColorArr[nextColor], i);
      Clear(col);
      delay(dela);
      Show();
    } 
}

void MwwLedStrip::FadeCrossColors(Color actualColor, Color nextColor, int dela) {
    for (int i = 0; i <= 100; i++) {
      Color col = actualColor.ScaleTo(nextColor, i);
      Clear(col);
      delay(dela);
      Show();
    } 
}

void MwwLedStrip::AlterFade(Color col, float fact, float min, bool even) {
    float scf = min;
    while (scf < 100 ) {
        int sc = scf;
        for (int pixel = 0; pixel < ledNum; pixel++) {
            if (even) {
                sc = pixel % 2 == 0 ? scf : 100 + min - scf;
            }
            else {
                sc = pixel % 2 == 1 ? scf : 100 + min - scf;
            }
            SetPixel(pixel, col.Scale(sc));
        }
        Show();
        scf *= fact;
    }
    Color c = Colors.Black;
    for (int pixel = 0; pixel < ledNum; pixel++) {
      if (even) {
        c = pixel % 2 == 0 ? col : Colors.Black;
      }
      else {
        c = pixel % 2 == 1 ? col : Colors.Black;
      }
      SetPixel(pixel, c);
    }
    Show();
}

void MwwLedStrip::Show() {
    rmtWrite(ledStrip, ledData, 24*ledNum);
    delayMicroseconds(writeDelay);
}