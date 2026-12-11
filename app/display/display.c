/**
 *******************************************************************************
 * @file 				display.c
 * @author 				Arthur Retaillaud
 * @creation_date 		05/11/2026
 * @update_date			15/11/2026
 * @see					display.h
 * @brief				Implémentation des fonctionnalités liées à l'écran.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include "stm32g4xx_hal.h"
#include "tft_ili9341/stm32g4_ili9341.h"
#include "tft_ili9341/stm32g4_fonts.h"
#include "display.h"
#include "../utils/logs/logs.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME		"DISPLAY"

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
void DISPLAY_init(void)
{
	HAL_Delay(500);
	LOGS_info(MODULE_NAME, "Setting GPIO configuration");
	ILI9341_Init();

	HAL_Delay(500);
	LOGS_info(MODULE_NAME, "Filling in white");
	ILI9341_Fill(ILI9341_COLOR_WHITE);

	HAL_Delay(500);
	LOGS_info(MODULE_NAME, "Setting orientation in Portrait_1");
	ILI9341_Rotate(ILI9341_Orientation_Portrait_1);
}
