/**
 *******************************************************************************
 * @file 				get_uart.h
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			02/12/2026
 * @see					get_uart.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à l'obtention des signaux UART bruts.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */
typedef enum
{
	UART_NO_EVENT,
	UART_1_EVENT,
	UART_0_EVENT

}get_uart_e;

/* *********************************************** Public functions declarations ***************************************** */

void GET_UART_init(void);
void GET_UART_update(get_uart_e *uart_channel_1_event, uint8_t channel_number);