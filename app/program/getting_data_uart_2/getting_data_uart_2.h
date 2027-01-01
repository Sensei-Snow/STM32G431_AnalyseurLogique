/**
 *******************************************************************************
 * @file 				getting_data_uart_2.h
 * @author 				Arthur Retaillaud
 * @creation_date 		28/12/2026
 * @update_date			28/12/2026
 * @see					getting_data_uart_2.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à la machine à états de la page 2 de l'écran d'analyse.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>

#include "../program.h"
#include "../../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */
/**
 * @brief		Énumération de tout les états possibles de la machine à états de la page 2 de l'écran d'analyse
 */
typedef enum
{
    STATE_GETTING_DATA_UART_2_INIT,
    STATE_GETTING_DATA_UART_2_ACTIVE

} GettingData_UART_Page2_State_e;

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialisation de la machine à états du de la page 2 de l'écran d'analyse
 * @param		program : Pointeur vers la structure du programme
 * @param		now_ms : Temps actuel en millisecondes
 * @return		EXECUTION_OK si l'initialisation a réussi, sinon EXECUTION_ERROR
 */
Execution_State GettingData_UART_Page2_Init(Program_t *program, time_ms_t now_ms);

/**
 * @brief		Actualisation de la machine à états de la page 2 de l'écran d'analyse
 * @param		program : Pointeur vers la structure du programme
 * @param		now_ms : Temps actuel en millisecondes
 * @return		EXECUTION_OK si l'actualisation a réussi, sinon EXECUTION_ERROR
 */
Execution_State GettingData_UART_Page2_Update(Program_t *program, time_ms_t now_ms);