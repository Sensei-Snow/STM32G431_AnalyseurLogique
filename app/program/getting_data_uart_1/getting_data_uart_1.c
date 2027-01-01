/**
 *******************************************************************************
 * @file 				getting_data_uart_1.c
 * @author 				Arthur Retaillaud
 * @creation_date 		16/12/2026
 * @update_date			29/12/2026
 * @see					getting_data_uart_1.h
 * @brief				Implémentation des fonctionnalités liées à la machine à états de la page 1 de l'écran d'analyse.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>
#include <stdint.h>

#include "../../utils/state_machine/state_machine.h"
#include "../../utils/logs/logs.h"
#include "../../utils/utils.h"
#include "../../display/screens/analyse_screen/analyse_screen.h"
#include "../../sensors/buttons/buttons.h"
#include "../../actuators/internal_led/internal_led.h"
#include "../../signals/UART/get_uart.h"
#include "getting_data_uart_1.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME         "GETTING_DATA_UART_1"
#define UART_PLOT_EVENT_BUFFER_SIZE 128U
#define UART_PLOT_RX_MASK  0x01U
#define UART_PLOT_TX_MASK  0x02U

/* ************************************************ Private type definition ********************************************** */
/**
 * @brief		Structure pour stocker les informations d'un événement de tracé UART
*/
typedef struct
{
    time_us_t timestamp_us;
    uint8_t channel_mask;
    bool is_high;
} uart_plot_event_t;

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
Execution_State GettingData_UART_Page1_Init(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    return SM_Init(&program->getting_data_uart_1_sm, STATE_GETTING_DATA_UART_1_INIT, now_ms);
}

Execution_State GettingData_UART_Page1_Update(Program_t *program, time_ms_t now_ms)
{
    if (program == NULL)
        return EXECUTION_ERROR;

    bool entered = SM_ConsumeStateChange(&program->getting_data_uart_1_sm);

    static time_ms_t uart_report_last_ms;
	static uint32_t uart_rx_high_count;
	static uint32_t uart_rx_low_count;
	static uint32_t uart_tx_high_count;
	static uint32_t uart_tx_low_count;
	static uint32_t uart_reported_lost_events;
    static uart_plot_event_t uart_plot_events[UART_PLOT_EVENT_BUFFER_SIZE];
    static uint8_t uart_plot_event_head;
    static uint8_t uart_plot_event_count;

    switch (SM_GetState(&program->getting_data_uart_1_sm))
    {
        case STATE_GETTING_DATA_UART_1_INIT:
            if (entered)
            {
                LOGS_info(MODULE_NAME, "Entering STATE_GETTING_DATA_UART_1_INIT");

                if (SM_SetState(&program->getting_data_uart_1_sm, STATE_GETTING_DATA_UART_1_ACTIVE, now_ms) == EXECUTION_ERROR)
                    return EXECUTION_ERROR;
            }

            GET_UART_init();

			draw_analyse_screen_page1_uart();
				
            uart_report_last_ms = now_ms;
            uart_rx_high_count = 0;
            uart_rx_low_count = 0;
            uart_tx_high_count = 0;
            uart_tx_low_count = 0;
            uart_reported_lost_events = 0;
            uart_plot_event_head = 0;
            uart_plot_event_count = 0;

            break;
            
        case STATE_GETTING_DATA_UART_1_ACTIVE:
        {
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
					bool is_high = (uart_event.event == UART_1_EVENT);
                    uint8_t channel_mask = 0;

					if (uart_event.event == UART_1_EVENT || uart_event.event == UART_0_EVENT)
					{
						if (is_rx_channel)
                            channel_mask |= UART_PLOT_RX_MASK;
						if (is_tx_channel)
                            channel_mask |= UART_PLOT_TX_MASK;

                        uart_plot_events[uart_plot_event_head].timestamp_us = uart_event.timestamp_us;
                        uart_plot_events[uart_plot_event_head].channel_mask = channel_mask;
                        uart_plot_events[uart_plot_event_head].is_high = is_high;
                        uart_plot_event_head = (uart_plot_event_head + 1U) % UART_PLOT_EVENT_BUFFER_SIZE;
                        if (uart_plot_event_count < UART_PLOT_EVENT_BUFFER_SIZE)
                            uart_plot_event_count++;
					}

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

                uint8_t first_event = (uart_plot_event_head + UART_PLOT_EVENT_BUFFER_SIZE - uart_plot_event_count) % UART_PLOT_EVENT_BUFFER_SIZE;
                for (uint8_t i = 0; i < uart_plot_event_count; i++)
                {
                    uart_plot_event_t *plot_event = &uart_plot_events[(first_event + i) % UART_PLOT_EVENT_BUFFER_SIZE];

                    if ((plot_event->channel_mask & UART_PLOT_RX_MASK) != 0)
                        draw_analyse_screen_uart_edge(true, plot_event->is_high, plot_event->timestamp_us);
                    if ((plot_event->channel_mask & UART_PLOT_TX_MASK) != 0)
                        draw_analyse_screen_uart_edge(false, plot_event->is_high, plot_event->timestamp_us);
                }
                uart_plot_event_count = 0;

				uart_rx_high_count = 0;
				uart_rx_low_count = 0;
				uart_tx_high_count = 0;
				uart_tx_low_count = 0;
				uart_reported_lost_events = lost_events;
				uart_report_last_ms = now_ms;
			}

			if (BUTTON_startstop_read())
			{
				LOGS_info(MODULE_NAME, "Start/Stop button pressed");
				if (SM_SetState(&program->program_sm, STATE_HOMESCREEN_INITIAL, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Failed to set state to STATE_HOMESCREEN_INITIAL");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
				INTERNAL_LED_set(true);
			}

			if (BUTTON_nextpage_read())
			{
				LOGS_info(MODULE_NAME, "Next page button pressed");
				if (SM_SetState(&program->program_sm, STATE_GETTINGDATA_UART_PAGE2, now_ms) == EXECUTION_ERROR)
				{
					LOGS_error(MODULE_NAME, "Failed to set state to STATE_GETTINGDATA_UART_PAGE2");
					INTERNAL_LED_blink(0, 300);
					return EXECUTION_ERROR;
				}
				INTERNAL_LED_set(true);
			}

            break;
        }

        default:
            LOGS_error(MODULE_NAME, "Unknown initial state");
            return EXECUTION_ERROR;
    }

    return EXECUTION_OK;
}