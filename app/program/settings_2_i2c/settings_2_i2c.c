/**
 *******************************************************************************
 * @file 				settings_2_i2c.c
 * @author 				Arthur Retaillaud
 * @creation_date 		29/11/2026
 * @update_date			17/12/2026
 * @see					settings_2_i2c.h
 * @brief				Implémentation des fonctionnalités liées à la machine à états de la page 2 de l'écran de paramètres pour le protocole I2C.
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
#include "settings_2_i2c.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME         "SETTINGS_2_I2C"

/* **************************************************** Private macros *************************************************** */

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
Execution_State Settings_2_I2C_Init(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    return SM_Init(&program->settings_i2c_sm, STATE_SETTINGS_2_I2C_INIT, now_ms);
}

Execution_State Settings_2_I2C_Update(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    //-- Definition of variables -----------------------------------
    bool entered = SM_ConsumeStateChange(&program->settings_i2c_sm);

    int16_t x, y;

    //-- State machine -----------------------------------
    switch (SM_GetState(&program->settings_i2c_sm))
    {
        case STATE_SETTINGS_2_I2C_INIT:
            if (entered)
            {
                LOGS_info(MODULE_NAME, "Entering STATE_SETTINGS_2_I2C_INIT");

                draw_settings_screen_page2_i2c();

				switch (program->SDA_channel)
				{
					case CHANNEL_1:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 1 SDA");
						settings_screen_page2_set_sda_visual(1);
						break;
					case CHANNEL_2:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 2 SDA");
						settings_screen_page2_set_sda_visual(2);
						break;
					case CHANNEL_3:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 3 SDA");
						settings_screen_page2_set_sda_visual(3);
						break;
					case CHANNEL_4:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 4 SDA");
						settings_screen_page2_set_sda_visual(4);
						break;
					case NO_CHANNEL:
						LOGS_error(MODULE_NAME, "No saved settings for SDA channel");
						break;
				}

				switch (program->SCL_channel)
				{
					case CHANNEL_1:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 1 SCL");
						settings_screen_page2_set_scl_visual(1);
						break;
					case CHANNEL_2:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 2 SCL");
						settings_screen_page2_set_scl_visual(2);
						break;
					case CHANNEL_3:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 3 SCL");
						settings_screen_page2_set_scl_visual(3);
						break;
					case CHANNEL_4:
						LOGS_info(MODULE_NAME, "Put saved settings for channel 4 SCL");
						settings_screen_page2_set_scl_visual(4);
						break;
					case NO_CHANNEL:
						LOGS_error(MODULE_NAME, "No saved settings for SCL channel");
						break;
				}

                if (SM_SetState(&program->settings_i2c_sm, STATE_SETTINGS_2_I2C_ACTIVE, now_ms) == EXECUTION_ERROR)
                    return EXECUTION_ERROR;
            }

            break;

        case STATE_SETTINGS_2_I2C_ACTIVE:
            if (XPT2046_getCoordinates(&x, &y, XPT2046_COORDINATE_RAW))
			{
				if (x > 3375 && x < 3500 && y > 3500 && y < 3800)
				{
					LOGS_info(MODULE_NAME, "Cross button pressed");
					if (SM_SetState(&program->program_sm, STATE_HOMESCREEN_INITIAL, now_ms) == EXECUTION_ERROR)
					{
						LOGS_error(MODULE_NAME, "Failed to set state to STATE_HOMESCREEN_INITIAL");
						INTERNAL_LED_blink(0, 300);
						return EXECUTION_ERROR;
					}
					INTERNAL_LED_set(true);
				}
				else if (x > 2250 && x < 2530 && y > 2100 && y < 2850)
				{
					LOGS_info(MODULE_NAME, "Channel 1 SDA button pressed");
					if(program->channel1 != SDA)
					{
						LOGS_info(MODULE_NAME, "Setting channel 1 to SDA");
						set_channel_uart_i2c(program, 1, SDA);
						settings_screen_page2_set_sda_visual(1);
					}
				}
				else if (x > 2250 && x < 2530 && y > 950 && y < 1650)
				{
					LOGS_info(MODULE_NAME, "Channel 1 SCL button pressed");
					if(program->channel1 != SDA)
					{
						LOGS_info(MODULE_NAME, "Setting channel 1 to SCL");
						set_channel_uart_i2c(program, 1, SCL);	
						settings_screen_page2_set_scl_visual(1);
					}
				}
				else if (x > 1700 && x < 1950 && y > 2100 && y < 2850)
				{
					LOGS_info(MODULE_NAME, "Channel 2 SDA button pressed");
					if(program->channel2 != SCL)
					{
						LOGS_info(MODULE_NAME, "Setting channel 2 to SDA");
						set_channel_uart_i2c(program, 2, SDA);
						settings_screen_page2_set_sda_visual(2);
					}
				}
				else if (x > 1700 && x < 1950 && y > 950 && y < 1650)
				{
					LOGS_info(MODULE_NAME, "Channel 2 SCL button pressed");
					if(program->channel2 != SDA)
					{
						LOGS_info(MODULE_NAME, "Setting channel 2 to SCL");
						set_channel_uart_i2c(program, 2, SCL);	
						settings_screen_page2_set_scl_visual(2);
					}
				}
				else if (x > 1180 && x < 1350 && y > 2100 && y < 2850)
				{
					LOGS_info(MODULE_NAME, "Channel 3 SDA button pressed");
					if(program->channel3 != SCL)
					{
						LOGS_info(MODULE_NAME, "Setting channel 3 to SDA");
						set_channel_uart_i2c(program, 3, SDA);	
						settings_screen_page2_set_sda_visual(3);
					}
				}
				else if (x > 1180 && x < 1350 && y > 950 && y < 1650)
				{
					LOGS_info(MODULE_NAME, "Channel 3 SCL button pressed");
					if(program->channel3 != SDA)
					{
						LOGS_info(MODULE_NAME, "Setting channel 3 to SCL");
						set_channel_uart_i2c(program, 3, SCL);	
						settings_screen_page2_set_scl_visual(3);
					}
				}
				else if (x > 600 && x < 900 && y > 2100 && y < 2850)
				{
					LOGS_info(MODULE_NAME, "Channel 4 SDA button pressed");
					if(program->channel4 != SCL)
					{
						LOGS_info(MODULE_NAME, "Setting channel 4 to SDA");
						set_channel_uart_i2c(program, 4, SDA);	
						settings_screen_page2_set_sda_visual(4);
					}
				}
				else if (x > 600 && x < 900 && y > 950 && y < 1650)
				{
					LOGS_info(MODULE_NAME, "Channel 4 SCL button pressed");
					if(program->channel4 != SDA)
					{
						LOGS_info(MODULE_NAME, "Setting channel 4 to SCL");
						set_channel_uart_i2c(program, 4, SCL);
						settings_screen_page2_set_scl_visual(4);
					}
				}
				else if (x > 1500 && x < 2000 && y > 3500 && y < 3800)
				{
					LOGS_info(MODULE_NAME, "Left arrow button pressed");
					if (SM_SetState(&program->program_sm, STATE_SETTINGSSCREEN_PAGE1, now_ms) == EXECUTION_ERROR)
					{
						LOGS_error(MODULE_NAME, "Failed to set state to STATE_SETTINGSSCREEN_PAGE1");
						INTERNAL_LED_blink(0, 300);
						return EXECUTION_ERROR;
					}
					INTERNAL_LED_set(true);
				}
			}

            break;

        default:
            LOGS_error(MODULE_NAME, "Unknown settings state");
            return EXECUTION_ERROR;
    }

    return EXECUTION_OK;
}