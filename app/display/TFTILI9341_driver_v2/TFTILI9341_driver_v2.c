/**
 *******************************************************************************
 * @file 				TFTILI9341_driver_v2.c
 * @author 				Arthur Retaillaud
 * @creation_date 		11/11/2026
 * @update_date			22/11/2026
 * @see					TFTILI9341_driver_v2.h
 * @brief				Version 2 du driver fourni par l'ESEO pour l'écran TFTILI9341 car il est pété (oui oui le driver).
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>
#include <stdio.h>

#include "tft_ili9341/stm32g4_ili9341.h"
#include "TFTILI9341_driver_v2.h"
#include "../../utils/utils.h"
#include "../../utils/logs/logs.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME		"TFTILI9341"

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
x_t ILI9341_PutCentered(x_t center_x, y_t y, char *text, FontDef_t *font, color_t text_color, color_t color)
{
	char buffer_textlog_center[150];
	snprintf(buffer_textlog_center, sizeof(buffer_textlog_center), "Putting centered text on screen : center_x = %u, y = %u, text = %s, text_color = %u, color = %u", (unsigned int)center_x, (unsigned int)y, text, (unsigned int)text_color, (unsigned int)color);
	LOGS_info(MODULE_NAME, buffer_textlog_center);

    width_t width;
    height_t height;
    ILI9341_GetStringSize(text, font, &width, &height);
    x_t x = center_x - width / 2;
    ILI9341_Puts(x, y, text, font, text_color, color);
    return x;
}

void ILI9341_DrawRoundFilledRectangle(x_t x0, y_t y0, x_t x1, y_t y1, uint16_t radius, color_t color)
{
	char buffer_textlog_rectangle[150];
	snprintf(buffer_textlog_rectangle, sizeof(buffer_textlog_rectangle), "Drawing round filled rectangle image on screen : x0 = %u, y0 = %u, x1 = %u, y1 = %u, radius = %u, color = %u", (unsigned int)x0, (unsigned int)y0, (unsigned int)x1, (unsigned int)y1, (unsigned int)radius, (unsigned int)color);
	LOGS_info(MODULE_NAME, buffer_textlog_rectangle);

    ILI9341_DrawFilledRectangle(x0 + radius, y0, x1 - radius, y1, color);
    ILI9341_DrawFilledRectangle(x0, y0 + radius, x0 + radius - 1, y1 - radius, color);
    ILI9341_DrawFilledRectangle(x1 - radius + 1, y0 + radius, x1, y1 - radius, color);
    ILI9341_DrawFilledCircle(x0 + radius, y0 + radius, radius, color);
    ILI9341_DrawFilledCircle(x1 - radius, y0 + radius, radius, color);
    ILI9341_DrawFilledCircle(x0 + radius, y1 - radius, radius, color);
    ILI9341_DrawFilledCircle(x1 - radius, y1 - radius, radius, color);
}

void ILI9341_putImage_monochrome_v2(x_t x0, y_t y0, width_t width, height_t height, const uint8_t *bmp, color_t color)
{
	char buffer_textlog_image[150];
	snprintf(buffer_textlog_image, sizeof(buffer_textlog_image), "Putting monochrome image on screen : x0 = %u, y0 = %u, width = %u, height = %u, color = %u", (unsigned int)x0, (unsigned int)y0, (unsigned int)width, (unsigned int)height, (unsigned int)color);
	LOGS_info(MODULE_NAME, buffer_textlog_image);

	uint32_t byteWidth = ((uint32_t)width + 7U) / 8U;
    for (uint32_t j = 0; j < height; j++) {
        uint32_t i = 0;
        while (i < width) {
            if (bmp[j * byteWidth + i / 8] & (0x80 >> (i & 7)))
            {
                uint32_t start = i;
                while (i < width && (bmp[j * byteWidth + i / 8] & (0x80 >> (i & 7))))
                    i++;
                ILI9341_DrawFilledRectangle(x0 + start, y0 + j, x0 + i - 1, y0 + j, color);
            }
            else
            {
                i++;
            }
        }
    }
}
