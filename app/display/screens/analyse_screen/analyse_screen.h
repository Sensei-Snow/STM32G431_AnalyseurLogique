/**
 *******************************************************************************
 * @file 				analyse_screen.h
 * @author 				Arthur Retaillaud
 * @creation_date 		15/12/2026
 * @update_date			29/12/2026
 * @see					analyse_screen.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à l'écran d'analyse.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdbool.h>

#include "../../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Dessine la page 1 de l'écran d'analyse
*/
void draw_analyse_screen_page1_uart(void);

/**
 * @brief		Trace un front UART sur le chronogramme RX ou TX
 * @param		is_rx_channel : true pour RX, false pour TX
 * @param		is_high : niveau logique apres le front
 * @param		timestamp_us : horodatage du front en microsecondes
*/
void draw_analyse_screen_uart_edge(bool is_rx_channel, bool is_high, time_us_t timestamp_us);

/**
 * @brief		Dessine la page 2 de l'écran d'analyse
*/
void draw_analyse_screen_page2_uart(void);

/**
 * @brief		Met à jour la page 2 de l'écran d'analyse
 * @param		uart_rx_high_count : nombre de fronts haut sur le canal RX
 * @param		uart_rx_low_count : nombre de fronts bas sur le canal RX
 * @param		uart_tx_high_count : nombre de fronts haut sur le canal TX
 * @param		uart_tx_low_count : nombre de fronts bas sur le canal TX
 * @param		uart_lost_events : nombre d'événements perdus
*/
void update_analyse_screen_page2_uart(uint32_t uart_rx_high_count, uint32_t uart_rx_low_count, uint32_t uart_tx_high_count, uint32_t uart_tx_low_count, uint32_t uart_lost_events);