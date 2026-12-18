/**
 *******************************************************************************
 * @file 				utils.h
 * @author 				Arthur Retaillaud
 * @creation_date 		11/11/2026
 * @update_date			17/12/2026
 * @brief				Fichier d'en-tête pour l'implémentation de fonctionnalités utiles et fort sympathiques.
 *******************************************************************************
*/

#pragma once

/* ******************************************************* Includes ****************************************************** */
#include <stdint.h>

/* ***************************************************** Public macros *************************************************** */
#define PROTOCOL_NUMBER			3
#define CHANNEL_NUMBER			4

/* ************************************************** Public types definition ******************************************** */
/**
 * @brief		Type pour les temps en millisecondes
*/
typedef uint32_t time_ms_t;

/**
 * @brief		Type pour les temps en microsecondes
*/
typedef uint32_t time_us_t;

/**
 * @brief		Type pour les états d'une machine à états
*/
typedef uint32_t state_t;

/**
 * @brief		Type pour les couleurs
*/
typedef uint16_t color_t;

/**
 * @brief		Type pour les coordonnées en abscisse
*/
typedef uint16_t x_t;

/**
 * @brief		Type pour les coordonnées en ordonnée
*/
typedef uint16_t y_t;

/**
 * @brief		Type pour les dimensions en largeur
*/
typedef uint16_t width_t;

/**
 * @brief		Type pour les dimensions en hauteur
*/
typedef uint16_t height_t;

/**
 * @brief		Type pour les identifiants de canaux
*/
typedef uint8_t channel_id_t;

/**
 * @brief		Type pour les identifiants de signaux
*/
typedef uint8_t signal_id_t;

/**
 * @brief		Type pour les identifiants de pins
*/
typedef uint8_t pin_id_t;

/**
 * @brief		Énumération des états d'exécution possibles d'une fonction
*/
typedef enum {
	EXECUTION_OK,
	EXECUTION_PROGRESS,
	EXECUTION_WARNING,
	EXECUTION_ERROR

}Execution_State;

/**
 * @brief		Énumération des protocoles disponibles
*/
typedef enum {
	NO_PROTOCOL,
	UART,
	I2C,
	SPI

}Protocol;

/**
 * @brief		Énumération de tout les signaux physiques de tout les protocoles disponibles
*/
typedef enum {
	NO_SIGNAL,
	NOT_USED,
	RX,
	TX,
	SDA,
	SCL,
	SCLK,
	MISO,
	MOSI,
	CS

}All_Signal;

/**
 * @brief		Énumération des canaux disponibles
*/
typedef enum {
	NO_CHANNEL,
	CHANNEL_1,
	CHANNEL_2,
	CHANNEL_3,
	CHANNEL_4

}Channels;

/* *********************************************** Public functions declarations ***************************************** */
