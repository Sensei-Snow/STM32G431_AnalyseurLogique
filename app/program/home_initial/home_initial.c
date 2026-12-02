/**
 *******************************************************************************
 * @file 				home_initial.c
 * @author 				Arthur Retaillaud
 * @creation_date 		30/11/2026
 * @update_date			30/11/2026
 * @see					home_initial.c
 * @brief				Implémentation des fonctionnalités liées à la machine à états de l'écran principal.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>
#include <stdint.h>

#include "../../utils/state_machine/state_machine.h"
#include "../../utils/logs/logs.h"
#include "../../utils/utils.h"
#include "../../display/screens/home_screen/home_screen.h"
#include "tft_ili9341/stm32g4_xpt2046.h"
#include "../../sensors/buttons/buttons.h"
#include "../../actuators/internal_led/internal_led.h"
#include "home_initial.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME         "HOME_INITIAL"

/* **************************************************** Private macros *************************************************** */

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
Execution_State HomeInitial_Init(Program_t *program, uint32_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    return SM_Init(&program->initial_sm, STATE_INITIAL_INIT, now_ms);
}

Execution_State HomeInitial_Update(Program_t *program, uint32_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    bool entered = SM_ConsumeStateChange(&program->initial_sm);

    int16_t x, y;

    switch (SM_GetState(&program->initial_sm))
    {
        case STATE_INITIAL_INIT:
            if (entered)
            {
                LOGS_info(MODULE_NAME, "Entering STATE_INITIAL_INIT");

                if (SM_SetState(&program->initial_sm, STATE_INITIAL_ACTIVE, now_ms) == EXECUTION_ERROR)
                    return EXECUTION_ERROR;
            }

            if (program->protocol == NO_PROTOCOL)
				{
					LOGS_info(MODULE_NAME, "No protocol selected");
					draw_home_screen_initial();
				}
				else if (program->channel1 == NO_SIGNAL && program->channel2 == NO_SIGNAL && program->channel3 == NO_SIGNAL && program->channel4 == NO_SIGNAL)
				{
					LOGS_info(MODULE_NAME, "No signals selected");
					draw_home_screen_incomplete_settings();
				}
				else if (program->protocol == UART && (program->RX_used == false || program->TX_used == false))
				{
					LOGS_info(MODULE_NAME, "Incomplete UART settings");
					draw_home_screen_incomplete_settings();
				}
				else if (program->protocol == I2C && (program->SDA_used == false || program->SCL_used == false))
				{
					LOGS_info(MODULE_NAME, "Incomplete I2C settings");
					draw_home_screen_incomplete_settings();
				}
				else if (program->protocol == SPI && (program->SCLK_used == false || program->MISO_used == false || program->MOSI_used == false || program->CS_used == false))
				{
					LOGS_info(MODULE_NAME, "Incomplete SPI settings");
					draw_home_screen_incomplete_settings();
				}
				else
				{
					LOGS_info(MODULE_NAME, "Settings complete");
					draw_home_screen_ok(program);
					if (program->protocol == UART)
						program->uart_settings_ok = true;
					else if (program->protocol == I2C)
						program->i2c_settings_ok = true;
					else if (program->protocol == SPI)
						program->spi_settings_ok = true;
				}

            break;


        case STATE_INITIAL_ACTIVE:
            if (XPT2046_getCoordinates(&x, &y, XPT2046_COORDINATE_RAW))
			{
				if (x > 3375 && x < 3500 && y > 3500 && y < 3800)
				{
					LOGS_info(MODULE_NAME, "Menu button pressed");
					if (SM_SetState(&program->program_sm, STATE_HOMESCREEN_MENU, now_ms) == EXECUTION_ERROR)
					{
						LOGS_error(MODULE_NAME, "Failed to set state to STATE_HOMESCREEN_MENU");
						INTERNAL_LED_blink(0, 300);
						return EXECUTION_ERROR;
					}
					INTERNAL_LED_set(true);
				}
			}

			if (BUTTON_startstop_read())
			{
				if (program->protocol == NO_PROTOCOL)
				{
					LOGS_info(MODULE_NAME, "No protocol selected");
				}
				else if (program->protocol == UART && program->uart_settings_ok)
				{
					LOGS_info(MODULE_NAME, "Starting UART communication");
					if (SM_SetState(&program->program_sm, STATE_GETTINGDATA_UART, now_ms) == EXECUTION_ERROR)
					{
						LOGS_error(MODULE_NAME, "Failed to set state to STATE_GETTINGDATA_UART");
						INTERNAL_LED_blink(0, 300);
						return EXECUTION_ERROR;
					}
				}
				else if (program->protocol == I2C && program->i2c_settings_ok)
				{
					LOGS_info(MODULE_NAME, "Starting I2C communication");
				}
				else if (program->protocol == SPI && program->spi_settings_ok)
				{
					LOGS_info(MODULE_NAME, "Starting SPI communication");
				}
				else
				{
					char buffer_logtext[100];
					snprintf(buffer_logtext, sizeof(buffer_logtext), "Incomplete settings for selected protocol: %d", program->protocol);
					LOGS_info(MODULE_NAME, buffer_logtext);
				}
			}

            break;

        default:
            LOGS_error(MODULE_NAME, "Unknown initial state");
            return EXECUTION_ERROR;
    }

    return EXECUTION_OK;
}