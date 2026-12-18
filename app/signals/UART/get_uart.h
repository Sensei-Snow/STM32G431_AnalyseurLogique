/**
 *******************************************************************************
 * @file 				get_uart.h
 * @author 				Arthur Retaillaud
 * @creation_date 		02/12/2026
 * @update_date			17/12/2026
 * @see					get_uart.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à l'obtention des signaux UART bruts.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>
#include <stdbool.h>

#include "../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */
/**
 * @brief		Énumération des événements UART
*/
typedef enum
{
	UART_NO_EVENT,
	UART_1_EVENT,
	UART_0_EVENT

}get_uart_e;

/**
 * @brief		Structure représentant un événement UART
*/
typedef struct
{
    channel_id_t channel;
    get_uart_e event;
	time_ms_t timestamp_ms;

} get_uart_event_t;

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialise le module UART
*/
void GET_UART_init(void);

/**
 * @brief		Obtient un événement UART depuis le buffer circulant
 * @param       event : Pointeur vers la structure de l'événement UART
 * @return      EXECUTION_OK si un événement a été obtenu, EXECUTION_WARNING si le buffer est vide et EXECUTION_ERROR si le pointeur vers l'événement est NULL
*/
Execution_State GET_UART_get_event(get_uart_event_t *event);

/**
 * @brief		Obtient le nombre d'événements perdus depuis le dernier appel
 * @return      Nombre d'événements perdus
*/
uint32_t GET_UART_get_lost_events(void);