/**
 *******************************************************************************
 * @file 				analyse_screen.c
 * @author 				Arthur Retaillaud
 * @creation_date 		15/12/2026
 * @update_date			16/12/2026
 * @see					analyse_screen.h
 * @brief				Implémentation des fonctionnalités liées à l'écran d'analyse.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>

#include "tft_ili9341/stm32g4_ili9341.h"
#include "../../TFTILI9341_driver_v2/TFTILI9341_driver_v2.h"
#include "analyse_screen.h"
#include "../../../utils/logs/logs.h"
#include "../../../program/program.h"
#ifndef PROGMEM
#define PROGMEM
#endif
#include "../images/image_frame_analysescreen_page1.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME				"ANALYSE_SCREEN"

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
void draw_analyse_screen_page1(void)
{
	LOGS_info(MODULE_NAME, "Drawing analyse_screen_page1");

	// Fond blanc
	ILI9341_Fill(ILI9341_COLOR_WHITE);

	// Cadres verticaux des voies RX / TX (17x60)
	ILI9341_putImage_monochrome_v2(10, 30, 17, 60, image_frame_analysescreen_page1, ILI9341_COLOR_BLACK);
	ILI9341_putImage_monochrome_v2(9, 150, 17, 60, image_frame_analysescreen_page1, ILI9341_COLOR_BLACK);

	// Séparateur entre les deux chronogrammes
	ILI9341_DrawLine(10, 120, 310, 120, ILI9341_COLOR_BLACK);

	// Libellés verticaux, centrés dans leurs cadres (centres en x = 18 et x = 17)
	ILI9341_PutCentered(18, 50, "R", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	ILI9341_PutCentered(18, 60, "X", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	ILI9341_PutCentered(17, 170, "T", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	ILI9341_PutCentered(17, 180, "X", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);

	// Graduations : chiffres (dessinés avant les traits, voir remarque) puis traits
	static const uint16_t tick_y[4]     = { 32, 93, 152, 213 };
	static const char     tick_digit[4] = { '1', '0', '1', '0' };

	for (uint16_t i = 0; i < 4; i++) {
		char s[2] = { tick_digit[i], '\0' };
		ILI9341_PutCentered(40, tick_y[i] - 4, s, &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	}
	for (uint16_t i = 0; i < 4; i++) {
		ILI9341_DrawLine(44, tick_y[i], 50, tick_y[i], ILI9341_COLOR_BLACK);
	}

	// Axes du chronogramme du haut (RX) : horizontal en y = 100, vertical en x = 47
	ILI9341_DrawLine(47, 100, 300, 100, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(47, 100, 47, 20, ILI9341_COLOR_BLACK);

	// Axes du chronogramme du bas (TX) : horizontal en y = 220, vertical en x = 47
	ILI9341_DrawLine(47, 220, 300, 220, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(47, 220, 47, 140, ILI9341_COLOR_BLACK);

	// Pointes de flèche des axes verticaux (vers le haut)
	ILI9341_DrawLine(43, 25, 46, 20, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(48, 20, 51, 25, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(43, 145, 46, 140, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(48, 140, 51, 145, ILI9341_COLOR_BLACK);

	// Pointes de flèche des axes horizontaux (vers la droite)
	ILI9341_DrawLine(300, 99, 295, 96, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(300, 101, 295, 104, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(300, 219, 295, 216, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(300, 221, 295, 224, ILI9341_COLOR_BLACK);
}