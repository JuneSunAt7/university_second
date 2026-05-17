// 5.3.3 by uskova

// Параметры дисплея
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define CENTER_X (SCREEN_WIDTH / 2)
#define CENTER_Y (SCREEN_HEIGHT / 2)

#define DRAW_POINT(cx, cy, color) \
    oled.setPixel(CENTER_X + (cx), CENTER_Y - (cy), (color))

#define DRAW_LINE(x1, y1, x2, y2, color) \
    oled.drawLine(CENTER_X + (x1), CENTER_Y - (y1), CENTER_X + (x2), CENTER_Y - (y2), (color))

#define DRAW_RECT(cx, cy, width, height, color) \
    oled.drawRect(CENTER_X + (cx) - (width)/2, CENTER_Y - (cy) - (height)/2, (width), (height), (color))

#define FILL_RECT(cx, cy, width, height, color) \
    oled.fillRect(CENTER_X + (cx) - (width)/2, CENTER_Y - (cy) - (height)/2, (width), (height), (color))

#define DRAW_CIRCLE(cx, cy, radius, color) \
    oled.drawCircle(CENTER_X + (cx), CENTER_Y - (cy), (radius), (color))

#define FILL_CIRCLE(cx, cy, radius, color) \
    oled.fillCircle(CENTER_X + (cx), CENTER_Y - (cy), (radius), (color))

#define DRAW_TEXT(cx, cy, text) \
    do { \
        oled.setCursor(CENTER_X + (cx), CENTER_Y - (cy)); \
        oled.print(F(text)); \
    } while (0)


#define CLEAR_SCREEN() oled.clear()

#define UPDATE_SCREEN() oled.update()


void setup() {
    oled.init();
    Wire.setClock(800000L);


    CLEAR_SCREEN();

    DRAW_POINT(0, 0, 1);

    DRAW_LINE(-40, -20, 40, 20, 1);

    DRAW_RECT(0, 0, 80, 40, 1);

    FILL_RECT(30, 15, 40, 20, 1);

    DRAW_CIRCLE(0, 0, 25, 1);

    FILL_CIRCLE(-25, -15, 10, 1);


    DRAW_TEXT(0, 25, "Centered Text");

    DRAW_LINE(-60, 0, 60, 0, 1);  // X
    DRAW_LINE(0, -30, 0, 30, 1);  // Y

    UPDATE_SCREEN();
}

void loop() {

}