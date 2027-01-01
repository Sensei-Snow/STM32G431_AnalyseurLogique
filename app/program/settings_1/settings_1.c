/**
 *******************************************************************************
 * @file 				settings_1.c
 * @author 				Arthur Retaillaud
 * @creation_date 		28/11/2026
 * @update_date			17/12/2026
 * @see					settings_1.h
 * @brief				Implémentation des fonctionnalités liées à la machine à états de la page 1 de l'écran de paramètres.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>
#include <stdint.h>

#include "../../utils/state_machine/state_machine.h"
#include "../../utils/logs/logs.h"
#include "../../utils/utils.h"
#include "../../display/screens/settings_screen/settings_screen.h"
#include "tft_ili9341/stm32g4_xpt2046.h"
#include "../../actuators/internal_led/internal_led.h"
#include "settings_1.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME         "SETTINGS_1"

/* **************************************************** Private macros *************************************************** */

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
Execution_State Settings_1_Init(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    return SM_Init(&program->settings_1_sm, STATE_SETTINGS_1_INIT, now_ms);
}

Execution_State Settings_1_Update(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    //-- Definition of variables -----------------------------------
    bool entered = SM_ConsumeStateChange(&program->settings_1_sm);

    int16_t x, y;

    //-- State machine -----------------------------------
    switch (SM_GetState(&program->settings_1_sm))
    {
        case STATE_SETTINGS_1_INIT:
            if (entered)
            {
                LOGS_info(MODULE_NAME, "Entering STATE_SETTINGS_1_INIT");

                draw_settings_screen_page1();

                if (program->protocol == UART)
				{
					LOGS_info(MODULE_NAME, "Put saved settings for UART");
					settings_screen_page1_set_uart_visual();
				}
				else if (program->protocol == I2C)
				{
					LOGS_info(MODULE_NAME, "Put saved settings for I2C");
					settings_screen_page1_set_i2c_visual();
				}
				else if (program->protocol == SPI)
				{
					LOGS_info(MODULE_NAME, "Put saved settings for SPI");
					settings_screen_page1_set_spi_visual();
				}

                if (SM_SetState(&program->settings_1_sm, STATE_SETTINGS_1_ACTIVE, now_ms) == EXECUTION_ERROR)
                    return EXECUTION_ERROR;
            }

            break;

        case STATE_SETTINGS_1_ACTIVE:
            if (XPT2046_getCoordinates(&x, &y, XPT2046_COORDINATE_RAW))
			{
				if (x > 3375 && x < 3500 && y > 3500 && y < 3800)
				{
					LOGS_info(MODULE_NAME, "Cross button pressed");
                    INTERNAL_LED_set(true);
					return SM_SetState(&program->program_sm, STATE_HOMESCREEN_INITIAL, now_ms);
				}
				else if (x > 2200 && x < 2600 && y > 1350 && y < 2800)
				{
					LOGS_info(MODULE_NAME, "UART button pressed");
					program->protocol = UART;
					reset_program_channels(program);
					settings_screen_page1_set_uart_visual();
				}
				// else if (x > 1450 && x < 1900 && y > 1350 && y < 2800)
				// {
				// 	LOGS_info(MODULE_NAME, "I2C button pressed");
				// 	program->protocol = I2C;
				// 	reset_program_channels(program);
				// 	settings_screen_page1_set_i2c_visual();
				// }
				// else if (x > 750 && x < 1150 && y > 1350 && y < 2800)
				// {
				// 	LOGS_info(MODULE_NAME, "SPI button pressed");
				// 	program->protocol = SPI;
				// 	reset_program_channels(program);
				// 	settings_screen_page1_set_spi_visual();
				// }
				else if (x > 1500 && x < 2000 && y > 300 && y < 600)
				{
					LOGS_info(MODULE_NAME, "Right arrow button pressed");
					if (program->protocol == UART)
					{
						LOGS_info(MODULE_NAME, "Navigating to UART settings page 2");
                        INTERNAL_LED_set(true);
						return SM_SetState(&program->program_sm, STATE_SETTINGSSCREEN_PAGE2_UART, now_ms);
					}
					if (program->protocol == I2C)
					{
						LOGS_info(MODULE_NAME, "Navigating to I2C settings page 2");
                        INTERNAL_LED_set(true);
						return SM_SetState(&program->program_sm, STATE_SETTINGSSCREEN_PAGE2_I2C, now_ms);
					}
					if (program->protocol == SPI)
					{
						LOGS_info(MODULE_NAME, "Navigating to SPI settings page 2");
                        INTERNAL_LED_set(true);
						return SM_SetState(&program->program_sm, STATE_SETTINGSSCREEN_PAGE2_SPI, now_ms);
					}
				}
            }

            break;

        default:
            LOGS_error(MODULE_NAME, "Unknown settings state");
            return EXECUTION_ERROR;
    }

    return EXECUTION_OK;
}