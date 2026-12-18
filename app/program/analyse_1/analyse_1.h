/**
 *******************************************************************************
 * @file 				analyse_1.h
 * @author 				Arthur Retaillaud
 * @creation_date 		16/12/2026
 * @update_date			17/12/2026
 * @see					analyse_1.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à la machine à états de la page 1 de l'écran d'analyse.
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
 * @brief		Énumération de tout les états possibles de la machine à états de la page 1 de l'écran d'analyse
 */
typedef enum
{
    STATE_ANALYSE_1_INIT,
    STATE_ANALYSE_1_ACTIVE

} Analyse_1_State_e;

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialisation de la machine à états du de la page 1 de l'écran d'analyse
 * @param		program : Pointeur vers la structure du programme
 * @param		now_ms : Temps actuel en millisecondes
 * @return		EXECUTION_OK si l'initialisation a réussi, sinon EXECUTION_ERROR
 */
Execution_State Analyse_1_Init(Program_t *program, time_ms_t now_ms);

/**
 * @brief		Actualisation de la machine à états de la page 1 de l'écran d'analyse
 * @param		program : Pointeur vers la structure du programme
 * @param		now_ms : Temps actuel en millisecondes
 * @return		EXECUTION_OK si l'actualisation a réussi, sinon EXECUTION_ERROR
 */
Execution_State Analyse_1_Update(Program_t *program, time_ms_t now_ms);