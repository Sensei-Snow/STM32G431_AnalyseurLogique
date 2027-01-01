/**
 *******************************************************************************
 * @file 				settings_1.h
 * @author 				Arthur Retaillaud
 * @creation_date 		28/11/2026
 * @update_date			17/12/2026
 * @see					settings_1.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées à la machine à états de la page 1 de l'écran de paramètres.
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
 * @brief		Énumération de tout les états possibles de la machine à états de la page 1 de l'écran de paramètres
 */
typedef enum
{
    STATE_SETTINGS_1_INIT,
    STATE_SETTINGS_1_ACTIVE

} Settings_1_State_e;

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Initialisation de la machine à états de la page 1 de l'écran de paramètres
 * @param		program : Pointeur vers la structure du programme
 * @param		now_ms : Temps actuel en millisecondes
 * @return		EXECUTION_OK si l'initialisation a réussi, sinon EXECUTION_ERROR
 */
Execution_State Settings_1_Init(Program_t *program, time_ms_t now_ms);

/**
 * @brief		Actualisation de la machine à états de la page 1 de l'écran de paramètres
 * @param		program : Pointeur vers la structure du programme
 * @param		now_ms : Temps actuel en millisecondes
 * @return		EXECUTION_OK si l'actualisation a réussi, sinon EXECUTION_ERROR
 */
Execution_State Settings_1_Update(Program_t *program, time_ms_t now_ms);