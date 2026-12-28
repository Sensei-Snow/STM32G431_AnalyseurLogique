/**
 *******************************************************************************
 * @file 				program.h
 * @author 				Arthur Retaillaud
 * @creation_date 		15/11/2026
 * @update_date			18/12/2026
 * @update_date			28/12/2026
 * @see					program.c
 * @brief				Fichier d'en-tête pour l'implémentation des fonctionnalités liées au programme principal.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>

#include "../utils/state_machine/state_machine.h"
#include "../utils/utils.h"

/* ***************************************************** Public macros *************************************************** */

/* ************************************************** Public types definition ******************************************** */
/**
 * @brief		Énumération de tout les états possibles de la machine à états du programme principale
 */
typedef enum
{
    // Initialisation
    STATE_INIT,
    // Démarrage
    STATE_STARTSCREEN,
    // Écran d'accueil
    STATE_HOMESCREEN_INITIAL,
    STATE_HOMESCREEN_MENU,
    // Écran d'informations
	STATE_INFOSCREEN,                   // /!\ La logique de cet état est déportée vers une sous-machine à états dédiée
    // Écrans de paramètres
	STATE_SETTINGSSCREEN_PAGE1,         // /!\ La logique de cet état est déportée vers une sous-machine à états dédiée
	STATE_SETTINGSSCREEN_PAGE2_UART,    // /!\ La logique de cet état est déportée vers une sous-machine à états dédiée
	STATE_SETTINGSSCREEN_PAGE2_I2C,     // /!\ La logique de cet état est déportée vers une sous-machine à états dédiée
	STATE_SETTINGSSCREEN_PAGE2_SPI,
    // Obtention des données du protocole sélectionné
    STATE_GETTINGDATA_UART,             // /!\ La logique de cet état est déportée vers une sous-machine à états dédiée
    STATE_GETTINGDATA_UART_PAGE1,       // /!\ La logique de cet état est déportée vers une sous-machine à états dédiée
    STATE_GETTINGDATA_I2C,
    STATE_GETTINGDATA_SPI,
    // Fin
	STATE_DONE,
	STATE_WARNING,
    STATE_ERROR

} ProgramState_e;

/**
 * @brief		Structure contenant les variables nécéssaires par la machine à états du programme principal
 */
typedef struct
{
    // Machines à états du programme principal
    StateMachine_t program_sm;
    StateMachine_t menu_sm;
    StateMachine_t settings_1_sm;
    StateMachine_t settings_uart_sm;
    StateMachine_t settings_i2c_sm;
    StateMachine_t initial_sm;
    StateMachine_t analyse_1_sm;
    StateMachine_t getting_data_uart_1_sm;

    // Variables pour le protocole et les voies
    Protocol protocol;
    All_Signal channel1;
    All_Signal channel2;
    All_Signal channel3;
    All_Signal channel4;
    Channels RX_channel;
    Channels TX_channel;
    Channels SDA_channel;
    Channels SCL_channel;
    Channels SCLK_channel;
    Channels MISO_channel;
    Channels MOSI_channel;
    Channels CS_channel;

    // Variables pour l'usage des signaux
    bool RX_used;
    bool TX_used;
    bool SDA_used;
    bool SCL_used;
    bool SCLK_used;
    bool MISO_used;
    bool MOSI_used;
    bool CS_used;

    // Variables pour les paramètres ok
    bool uart_settings_ok;
    bool i2c_settings_ok;
    bool spi_settings_ok;

} Program_t;

/* *********************************************** Public functions declarations ***************************************** */
/**
 * @brief		Réinitialisation de la structure du programme pour les voies et l'usage des sigaux
 * @param		program : Pointeur vers la structure du programme
 */
void reset_program_channels(Program_t *program);

/**
 * @brief		Définis le signal d'une voie et supprime ce signal des autres voies pour le protocole UART et I2C
 * @param		program : Pointeur vers la structure du programme
 * @param		channel : Numéro de la voie (1 à 4)
 * @param		signal : Signal à affecter à la voie (RX, TX, SDA, SCL)
 */
void set_channel_uart_i2c(Program_t *program, channel_id_t channel, signal_id_t signal);

/**
 * @brief		Initialisation de la machine à états du programme principal
 * @param		program : Pointeur vers lastructure avec toutes les variables nécéssaires par la machine à états du programme principal
 * @param		now_ms : Temps en milisecondes
 * @return		EXECUTION_OK si la machine à états du programme principal s'est initialisée et EXECUTION_ERROR si la machine à états du programme principal n'a pas été créée
 */
Execution_State Program_Init(Program_t *program, time_ms_t now_ms);

/**
 * @brief		Mise à jour de la machine à états du programme principal
 * @param		program : Pointeur vers lastructure avec toutes les variables nécéssaires par la machine à états du programme principal
 * @param		now_ms : Temps en milisecondes
 * @return		EXECUTION_OK si le prochain état peut être changé ou EXECUTION_ERROR si la machine à états du programme principal n'a pas été créée ou le prochain état est le même que celui actuel
 */
Execution_State Program_Update(Program_t *program, time_ms_t now_ms);
