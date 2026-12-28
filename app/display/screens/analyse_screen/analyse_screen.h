/**
 *******************************************************************************
 * @file 				analyse_screen.h
 * @author 				Arthur Retaillaud
 * @creation_date 		15/12/2026
 * @update_date			28/12/2026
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
void draw_analyse_screen_page1(void);

/**
 * @brief		Dessine la page 2 de l'écran d'analyse
*/
void draw_analyse_screen_page2(void);

/**
 * @brief		Trace un front UART sur le chronogramme RX ou TX
 * @param		is_rx_channel : true pour RX, false pour TX
 * @param		is_high : niveau logique apres le front
 * @param		timestamp_us : horodatage du front en microsecondes
*/
void draw_analyse_screen_uart_edge(bool is_rx_channel, bool is_high, time_us_t timestamp_us);