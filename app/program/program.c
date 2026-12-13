/**
 *******************************************************************************
 * @file 				program.c
 * @author 				Arthur Retaillaud
 * @creation_date 		15/11/2026
 * @update_date			13/12/2026
 * @see					program.h
 * @brief				Implémentation des fonctionnalités liées au programme principal.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>

#include "tft_ili9341/stm32g4_ili9341.h"
#include "tft_ili9341/stm32g4_xpt2046.h"
#include "../utils/state_machine/state_machine.h"
#include "../utils/logs/logs.h"
#include "../utils/utils.h"
#include "../display/display.h"
#include "../display/screens/start_screen/start_screen.h"
#include "../display/screens/home_screen/home_screen.h"
#include "../display/screens/infos_screen/infos_screen.h"
#include "../display/screens/settings_screen/settings_screen.h"
#include "../sensors/buttons/buttons.h"
#include "../sensors/get_data_channels/get_data_channels.h"
#include "../signals/UART/get_uart.h"
#include "../actuators/internal_led/internal_led.h"
#include "home_menu/home_menu.h"
#include "home_initial/home_initial.h"
#include "settings_1/settings_1.h"
#include "settings_2_uart/settings_2_uart.h"
#include "settings_2_i2c/settings_2_i2c.h"
#include "program.h"

/* ******************************************************* Includes ****************************************************** */
#define MODULE_NAME		"PROGRAM"

/* **************************************************** Private macros *************************************************** */

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
void reset_program_channels(Program_t *program)
{
	program->channel1 = NO_SIGNAL;
	program->channel2 = NO_SIGNAL;
	program->channel3 = NO_SIGNAL;
	program->channel4 = NO_SIGNAL;

	program->RX_used = false;
	program->TX_used = false;
	program->SDA_used = false;
	program->SCL_used = false;
	program->SCLK_used = false;
	program->MISO_used = false;
	program->MOSI_used = false;
	program->CS_used = false;

	program->RX_channel = NO_CHANNEL;
	program->TX_channel = NO_CHANNEL;
	program->SDA_channel = NO_CHANNEL;
	program->SCL_channel = NO_CHANNEL;
	program->SCLK_channel = NO_CHANNEL;
	program->MISO_channel = NO_CHANNEL;
	program->MOSI_channel = NO_CHANNEL;
	program->CS_channel = NO_CHANNEL;

	program->uart_settings_ok = false;
	program->i2c_settings_ok = false;
	program->spi_settings_ok = false;
}

void set_channel_uart_i2c(Program_t *program, int channel, int signal)
{
    All_Signal *channels[] = {
        &program->channel1,
        &program->channel2,
        &program->channel3,
        &program->channel4
    };

    if (channel < 1 || channel > 4)
    {
        LOGS_error(MODULE_NAME, "Invalid channel");
        return;
    }

    switch (*channels[channel - 1])
    {
        case RX:
            program->RX_used = false;
            program->RX_channel = NO_CHANNEL;
            break;
        case TX:
            program->TX_used = false;
            program->TX_channel = NO_CHANNEL;
            break;
        case SDA:
            program->SDA_used = false;
            program->SDA_channel = NO_CHANNEL;
            break;
        case SCL:
            program->SCL_used = false;
            program->SCL_channel = NO_CHANNEL;
            break;
        default:
            break;
    }

    // Affecte le signal au canal choisi
    *channels[channel - 1] = signal;

    // Supprime ce signal des autres canaux
    for (int i = 0; i < 4; i++)
    {
        if (i != channel - 1 && *channels[i] == signal)
            *channels[i] = NO_SIGNAL;
    }

    // Met à jour le statut correspondant et le numéro de canal pour le signal choisi
    if (signal == RX)
	{
        program->RX_used = true;
		switch (channel)
		{
			case 1:
				program->RX_channel = CHANNEL_1;
				break;
			case 2:
				program->RX_channel = CHANNEL_2;
				break;
			case 3:
				program->RX_channel = CHANNEL_3;
				break;
			case 4:
				program->RX_channel = CHANNEL_4;
				break;
			default:
				LOGS_error(MODULE_NAME, "Invalid RX channel");
				break;
		}
	}
    else if (signal == TX)
	{
        program->TX_used = true;
		switch (channel)
		{
			case 1:
				program->TX_channel = CHANNEL_1;
				break;
			case 2:
				program->TX_channel = CHANNEL_2;
				break;
			case 3:
				program->TX_channel = CHANNEL_3;
				break;
			case 4:
				program->TX_channel = CHANNEL_4;
				break;
			default:
				LOGS_error(MODULE_NAME, "Invalid TX channel");
				break;
		}
	}
	else if (signal == SDA)
	{
		program->SDA_used = true;
		switch (channel)
		{
			case 1:
				program->SDA_channel = CHANNEL_1;
				break;
			case 2:
				program->SDA_channel = CHANNEL_2;
				break;
			case 3:
				program->SDA_channel = CHANNEL_3;
				break;
			case 4:
				program->SDA_channel = CHANNEL_4;
				break;
			default:
				LOGS_error(MODULE_NAME, "Invalid SDA channel");
				break;
		}
	}
	else if (signal == SCL)
	{
		program->SCL_used = true;
		switch (channel)
		{
			case 1:
				program->SCL_channel = CHANNEL_1;
				break;
			case 2:
				program->SCL_channel = CHANNEL_2;
				break;
			case 3:
				program->SCL_channel = CHANNEL_3;
				break;
			case 4:
				program->SCL_channel = CHANNEL_4;
				break;
			default:
				LOGS_error(MODULE_NAME, "Invalid SCL channel");
				break;
		}
	}
}

Execution_State Program_Init(Program_t *program, uint32_t now_ms)
{
    if (program == NULL)
    {
    	LOGS_error(MODULE_NAME, "Program's structure nonexistent");
    	return EXECUTION_ERROR;
    }

    program->protocol = NO_PROTOCOL;
    reset_program_channels(program);

    LOGS_info(MODULE_NAME, "Initialization of program's state machine");
    if (SM_Init(&program->program_sm, STATE_INIT, now_ms) == EXECUTION_OK)
    {
    	LOGS_info(MODULE_NAME, "Program's state machine initialized");
        return EXECUTION_OK;
    }
    else
    {
    	LOGS_error(MODULE_NAME, "State machine not initialized");
        return EXECUTION_ERROR;
    }
}

/**
 * @README
 * Certains des états de cette machine à états ont vu leur logique être déportée vers des sous-machines à états dédiées
 * Voici les états concernés :
 * - STATE_HOMESCREEN_MENU : gestion du menu de l'écran d'accueil
 * - STATE_SETTINGSSCREEN_PAGE1 : Gestion de la page 1 de l'écran de paramètres
 * - STATE_SETTINGSSCREEN_PAGE2_UART : Gestion de la page 2 de l'écran de paramètres pour le protocole UART
 * - STATE_SETTINGSSCREEN_PAGE2_I2C : Gestion de la page 2 de l'écran de paramètres pour le protocole I2C
 */

Execution_State Program_Update(Program_t *program, uint32_t now_ms)
{
    if (program == NULL)
    {
    	LOGS_error(MODULE_NAME, "Program's structure nonexistent");
    	return EXECUTION_ERROR;
    }

    //-- Definition of variables -----------------------------------
    bool entered = SM_ConsumeStateChange(&program->program_sm);

    Execution_State State_Buttons;
    
	int16_t x, y;

	static uint32_t uart_report_last_ms;
	static uint32_t uart_rx_high_count;
	static uint32_t uart_rx_low_count;
	static uint32_t uart_tx_high_count;
	static uint32_t uart_tx_low_count;
	static uint32_t uart_reported_lost_events;

    //-- State machine -----------------------------------
    switch (SM_GetState(&program->program_sm))
    {
        case STATE_INIT:
            if (entered)
            {
                LOGS_info(MODULE_NAME, "First loop in STATE_INIT");

                INTERNAL_LED_set(false);

                DISPLAY_init();
                XPT2046_init();
                State_Buttons = BUTTONS_init();

				get_data_channels_init();
            }

            if (State_Buttons == EXECUTION_OK)
            {
            	if (SM_SetState(&program->program_sm, STATE_STARTSCREEN, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Failed to set state to STATE_STARTSCREEN");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
            	INTERNAL_LED_set(true);
            }
            else
            {
            	if (SM_SetState(&program->program_sm, STATE_WARNING, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Failed to set state to STATE_WARNING");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
            	INTERNAL_LED_set(true);
            }

            break;

        case STATE_STARTSCREEN:
            if (entered)
            {
            	LOGS_info(MODULE_NAME, "First loop in STATE_STARTSCREEN");

            	INTERNAL_LED_set(false);

            	draw_start_screen();

            	// Rouge
            	//ILI9341_DrawFilledRectangle(0, 0, 50, 50, 0xF800);
            	// Vert
            	//ILI9341_DrawFilledRectangle(50, 0, 100, 50, 0x07E0);
            	// Bleu
            	//ILI9341_DrawFilledRectangle(100, 0, 150, 50, 0x001F);
            }

            if (SM_HasTimedOut(&program->program_sm, 5000, now_ms))
            {
            	if (SM_SetState(&program->program_sm, STATE_HOMESCREEN_INITIAL, now_ms) == EXECUTION_ERROR)
            	{
            		LOGS_error(MODULE_NAME, "Failed to set state to STATE_HOMESCREEN_INITIAL");
            		INTERNAL_LED_blink(0, 300);
            		return EXECUTION_ERROR;
            	}
            	INTERNAL_LED_set(true);
            }

            break;

        case STATE_HOMESCREEN_INITIAL:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "First loop in STATE_HOMESCREEN_INITIAL");

				INTERNAL_LED_set(false);

				if (HomeInitial_Init(program, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Failed to initialize home initial");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
			}

			if (HomeInitial_Update(program, now_ms) == EXECUTION_ERROR)
			{
				LOGS_error(MODULE_NAME, "Home initial update failed");
				INTERNAL_LED_blink(0, 300);
				return EXECUTION_ERROR;
			}

			break;

        case STATE_HOMESCREEN_MENU:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "Entering STATE_HOMESCREEN_MENU");

				INTERNAL_LED_set(false);

				if (HomeMenu_Init(program, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Failed to initialize home menu");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
			}

			if (HomeMenu_Update(program, now_ms) == EXECUTION_ERROR)
			{
				LOGS_error(MODULE_NAME, "Home menu update failed");
				INTERNAL_LED_blink(0, 300);
				return EXECUTION_ERROR;
			}

			break;

        case STATE_INFOSCREEN:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "First loop in STATE_INFOSCREEN");

				INTERNAL_LED_set(false);

				draw_infos_screen();
			}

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
			}

			break;

        case STATE_SETTINGSSCREEN_PAGE1:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "First loop in STATE_SETTINGSSCREEN_PAGE1");

				INTERNAL_LED_set(false);

				if (Settings_1_Init(program, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Settings screen page 1 initialization failed");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
			}

			if (Settings_1_Update(program, now_ms) == EXECUTION_ERROR)
			{
				LOGS_error(MODULE_NAME, "Settings screen page 1 update failed");
				INTERNAL_LED_blink(0, 300);
				return EXECUTION_ERROR;
			}

			break;

		case STATE_SETTINGSSCREEN_PAGE2_UART:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "First loop in STATE_SETTINGSSCREEN_PAGE2_UART");

				INTERNAL_LED_set(false);

				if (Settings_2_UART_Init(program, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Settings screen page 2 for UART protocol initialization failed");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
			}

			if (Settings_2_UART_Update(program, now_ms) == EXECUTION_ERROR)
			{
				LOGS_error(MODULE_NAME, "Settings screen page 2 for UART protocol update failed");
				INTERNAL_LED_blink(0, 300);
				return EXECUTION_ERROR;
			}

			break;

		case STATE_SETTINGSSCREEN_PAGE2_I2C:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "First loop in STATE_SETTINGSSCREEN_PAGE2_I2C");

				INTERNAL_LED_set(false);

				if (Settings_2_I2C_Init(program, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Settings screen page 2 for I2C protocol initialization failed");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
			}

			if (Settings_2_I2C_Update(program, now_ms) == EXECUTION_ERROR)
			{
				LOGS_error(MODULE_NAME, "Settings screen page 2 for I2C protocol update failed");
				INTERNAL_LED_blink(0, 300);
				return EXECUTION_ERROR;
			}

			break;

		case STATE_GETTINGDATA_UART:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "First loop in STATE_GETTINGDATA_UART");

				INTERNAL_LED_set(false);
				GET_UART_init();
				
				uart_report_last_ms = now_ms;
				uart_rx_high_count = 0;
				uart_rx_low_count = 0;
				uart_tx_high_count = 0;
				uart_tx_low_count = 0;
				uart_reported_lost_events = 0;
			}

			get_uart_event_t uart_event;

			while (GET_UART_get_event(&uart_event) == EXECUTION_OK)
			{
				bool is_rx_channel = false;
				bool is_tx_channel = false;

				switch (uart_event.channel)
				{
					case 1:
						is_rx_channel = (program->RX_channel == CHANNEL_1);
						is_tx_channel = (program->TX_channel == CHANNEL_1);
						break;

					case 2:
						is_rx_channel = (program->RX_channel == CHANNEL_2);
						is_tx_channel = (program->TX_channel == CHANNEL_2);
						break;

					case 3:
						is_rx_channel = (program->RX_channel == CHANNEL_3);
						is_tx_channel = (program->TX_channel == CHANNEL_3);
						break;

					case 4:
						is_rx_channel = (program->RX_channel == CHANNEL_4);
						is_tx_channel = (program->TX_channel == CHANNEL_4);
						break;

					default:
						break;
				}

				if (is_rx_channel || is_tx_channel)
				{
					switch (uart_event.event)
					{
						case UART_1_EVENT:
							if (is_rx_channel)
								uart_rx_high_count++;
							if (is_tx_channel)
								uart_tx_high_count++;
							break;

						case UART_0_EVENT:
							if (is_rx_channel)
								uart_rx_low_count++;
							if (is_tx_channel)
								uart_tx_low_count++;
							break;

						default:
							break;
					}
				}
			}

			if ((uint32_t)(now_ms - uart_report_last_ms) >= 1000U)
			{
				uint32_t lost_events = GET_UART_get_lost_events();

				if (uart_rx_high_count != 0 || uart_rx_low_count != 0 ||
					uart_tx_high_count != 0 || uart_tx_low_count != 0 ||
					lost_events != uart_reported_lost_events)
				{
					char message[128];

					snprintf(
						message,
						sizeof(message),
						"UART edges/s RX 1=%lu 0=%lu TX 1=%lu 0=%lu lost=%lu",
						(unsigned long)uart_rx_high_count,
						(unsigned long)uart_rx_low_count,
						(unsigned long)uart_tx_high_count,
						(unsigned long)uart_tx_low_count,
						(unsigned long)lost_events
					);
					LOGS_info(MODULE_NAME, message);
				}

				uart_rx_high_count = 0;
				uart_rx_low_count = 0;
				uart_tx_high_count = 0;
				uart_tx_low_count = 0;
				uart_reported_lost_events = lost_events;
				uart_report_last_ms = now_ms;
			}

			break;

        case STATE_DONE:
            if (entered)
            {
            	LOGS_info(MODULE_NAME, "First loop in STATE_DONE");

            	INTERNAL_LED_blink(0, 300);
            }

            // Attente d'une éventuelle réinitialisation

            break;

        case STATE_WARNING:
			if (entered)
			{
				LOGS_info(MODULE_NAME, "First loop in STATE_WARNING");

				INTERNAL_LED_blink(0, 300);
			}

			// Attente d'une éventuelle réinitialisation

			break;

        case STATE_ERROR:
            if (entered)
            {
            	LOGS_info(MODULE_NAME, "First loop in STATE_ERROR");

            	INTERNAL_LED_blink(0, 300);
            }

            // Attente d'une éventuelle réinitialisation

            break;

        default:
            if (SM_SetState(&program->program_sm, STATE_ERROR, now_ms) == EXECUTION_ERROR)
            {
                LOGS_error(MODULE_NAME, "Failed to set state to STATE_ERROR");
				INTERNAL_LED_blink(0, 300);
				return EXECUTION_ERROR;
            }

            break;
    }

    return EXECUTION_OK;
}