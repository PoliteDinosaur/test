#include "OLED.h"
#include "oled_value_5x7.h"

#define VALUE_X      62
#define VALUE_WIDTH  66
#define VALUE_TOP     2
#define VALUE_ROW_H  10
#define VALUE_HEIGHT  7

static const uint8_t *OLED_value_glyph(char c)
{
    if (c >= 'a' && c <= 'z')
    {
        c -= ('a' - 'A');
    }
    if (c < ' ' || c > 'Z')
    {
        c = ' ';
    }
    return font5x7[(uint8_t)c - 32];
}

static void OLED_clear_value(uint8_t row)
{
    uint8_t x;
    uint8_t y;
    uint8_t y0;

    if (row > 5)
    {
        return;
    }

    y0 = VALUE_TOP + row * VALUE_ROW_H;

    for (x = VALUE_X; x < VALUE_X + VALUE_WIDTH; x++)
    {
        for (y = 0; y < VALUE_HEIGHT; y++)
        {
            OLED_draw_point(x, y0 + y, PEN_CLEAR);
        }
    }
}

/**
  * @brief  Draw one value after the colon, using the same 5x7 font as the label bitmap.
  * @param  row: 0..5 (BREATH, SERVO, CTRL, ACTUATOR, CYCLE, COMM)
  * @param  text: ASCII text, uppercase or lowercase
  * @retval none
  * @note   This function only updates OLED_GRAM. Call OLED_refresh_gram() afterwards.
  */
void OLED_show_value(uint8_t row, const char *text)
{
    uint8_t x;
    uint8_t y0;
    uint8_t col;
    uint8_t bit;
    const uint8_t *glyph;

    if (row > 5 || text == 0)
    {
        return;
    }

    y0 = VALUE_TOP + row * VALUE_ROW_H;
    OLED_clear_value(row);

    x = VALUE_X;
    while (*text != '\0' && (x + 4) < 128)
    {
        glyph = OLED_value_glyph(*text++);

        for (col = 0; col < 5; col++)
        {
            uint8_t bits = glyph[col];
            for (bit = 0; bit < 7; bit++)
            {
                if (bits & (1u << bit))
                {
                    OLED_draw_point(x + col, y0 + bit, PEN_WRITE);
                }
            }
        }

        x += 6;
    }
}
#include <stdio.h>

void OLED_show_value_u32(uint8_t row, uint32_t value)
{
    char buf[12];

    snprintf(buf, sizeof(buf), "%lu", (unsigned long)value);
    OLED_show_value(row, buf);
}
