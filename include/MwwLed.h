#include "Arduino.h"
#include "esp32-hal.h"

#define ColorCount 9

struct Color
{
    byte R;
    byte G;
    byte B;

    Color();
    Color(byte r, byte g, byte b) {
        R = r;
        G = g;
        B = b;
    };
    Color Scale(int percent) {
        byte _r = R * percent / 100;
        byte _g = G * percent / 100;
        byte _b = B * percent / 100;
        return Color(_r, _g, _b);
    }

    Color ScaleTo(Color tCol, int percent) {
        byte _r = R + (tCol.R - R) * percent / 100;
        byte _g = G + (tCol.G - G) * percent / 100;
        byte _b = B + (tCol.B - B) * percent / 100;
        return Color(_r, _g, _b);
    }
};

struct Colors_t
{
    const Color Black = Color(0, 0, 0);
    const Color Red = Color(0xff, 0, 0);
    const Color Green = Color(0, 0xff, 0);
    const Color Blue = Color(0, 0, 0xff);
    const Color Yellow = Color(0xff, 0xff, 0);
    const Color Purple = Color(0xff, 0, 0xff);
    const Color Cyan = Color(0, 0xff, 0xff);
    const Color White = Color(0xff, 0xff, 0xff);
    const Color Orange = Color(0xff, 0x1f, 0);
};

enum ColorEnum {Black, Red, Green, Blue, Yellow, Purple, Cyan, White, Orange};

class MwwLedStrip
{
private:
    int ledNum;
    int writeDelay;
    rmt_data_t* ledData;
    rmt_obj_t* ledStrip = NULL;
public:
    MwwLedStrip();
    MwwLedStrip(int pin, int numOfLeds);
    ~MwwLedStrip();
    void SetPixel(int pixel, Color col);
    void ScrollUp(bool roll, Color col = Color(0,0,0));
    void ScrollDown(bool roll, Color col = Color(0,0,0));
    void Clear(Color col);
    void Fill(Color col, int dela);
    Color HueToColor(int hue);
    void RainbowCycle(int frames, float pixelAdvance, int frameAdvance, int dly);
    void RainbowCycle(int frames, int startPixelHue, float pixelAdvance, int frameAdvance, int dly);
    void VerticalRainbow(int frames, int lineCount, int ledLines[], int startLineHue, float lineAdvance, int frameAdvance, int dly);
    void KnightRider(int width, float spd, float focus, Color col);
    void Marquee(int width, Color col, int dela);
    void FadeIn(Color col);
    void FadeIn(Color col, float fact, int dela);
    void FadeOut(Color col);
    void FadeOut(Color col, float fact, int dela);
    void FadeCrossColors(int actualColor, int nextColor, int dela);
    void FadeCrossColors(Color actualColor, Color nextColor, int dela);
    void AlterFade(Color col, float fact, float min, bool even);
    void Show();
};

extern Colors_t Colors;
extern Color ColorArr[];
