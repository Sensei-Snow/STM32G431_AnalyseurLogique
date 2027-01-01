/**
 *******************************************************************************
 * @file 				analyse_screen.c
 * @author 				Arthur Retaillaud
 * @creation_date 		15/12/2026
 * @update_date			29/12/2026
 * @see					analyse_screen.h
 * @brief				Implémentation des fonctionnalités liées à l'écran d'analyse.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>

#include "tft_ili9341/stm32g4_ili9341.h"
#include "../../TFTILI9341_driver_v2/TFTILI9341_driver_v2.h"
#include "analyse_screen.h"
#include "../../../utils/logs/logs.h"
#include "../../../program/program.h"
#include "../../../utils/utils.h"
#ifndef PROGMEM
#define PROGMEM
#endif
#include "../images/image_frame_analysescreen_page1.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME				"ANALYSE_SCREEN"

#define PLOT_X_MIN				51U
#define PLOT_X_MAX				299U
#define PLOT_US_PER_PIXEL		50U
#define PLOT_MAX_EDGES			250U
#define RX_PLOT_HIGH_Y			32U
#define RX_PLOT_LOW_Y			93U
#define TX_PLOT_HIGH_Y			152U
#define TX_PLOT_LOW_Y			213U

/* ************************************************ Private type definition ********************************************** */
/**
 * @brief		Structure pour stocker l'état du tracé UART
*/
typedef struct
{
	x_t x_offset;
	bool is_high;
} uart_plot_edge_t;

/**
 * @brief		Structure pour stocker l'état du tracé UART
*/
typedef struct
{
	x_t last_x;
	y_t last_y;
	uint16_t edge_count;
	bool has_level;
	bool is_high;
	bool initial_high;
	bool drawing_enabled;
	uart_plot_edge_t edges[PLOT_MAX_EDGES];
} uart_plot_state_t;

/* ********************************************* Private functions declarations ****************************************** */
/**
 * @brief		Efface le chronogramme UART en utilisant l'état du tracé et les coordonnées verticales des niveaux haut et bas
 * @param		plot_state : état du tracé UART
 * @param		high_y : coordonnée verticale du niveau haut
 * @param		low_y : coordonnée verticale du niveau bas
*/
static void erase_uart_plot(const uart_plot_state_t *plot_state, y_t high_y, y_t low_y);

/* ************************************************** Private variables ************************************************** */
static time_us_t plot_window_start_us;
static bool plot_window_started;
static uart_plot_state_t rx_plot_state;
static uart_plot_state_t tx_plot_state;

/* ********************************************** Private functions definitions ****************************************** */
static void erase_uart_plot(const uart_plot_state_t *plot_state, y_t high_y, y_t low_y)
{
	x_t last_x = PLOT_X_MIN;
	y_t last_y = plot_state->initial_high ? high_y : low_y;

	ILI9341_DrawPixel(PLOT_X_MIN, last_y, ILI9341_COLOR_WHITE);

	for (uint16_t i = 0; i < plot_state->edge_count; i++)
	{
		x_t x = PLOT_X_MIN + plot_state->edges[i].x_offset;
		y_t y = plot_state->edges[i].is_high ? high_y : low_y;

		if (x > last_x)
			ILI9341_DrawLine(last_x, last_y, x, last_y, ILI9341_COLOR_WHITE);

		if (last_y != y)
			ILI9341_DrawLine(x, last_y, x, y, ILI9341_COLOR_WHITE);

		last_x = x;
		last_y = y;
	}
}

/* ********************************************** Public functions definitions ******************************************* */
void draw_analyse_screen_page1_uart(void)
{
	LOGS_info(MODULE_NAME, "Drawing analyse_screen_page1");

	plot_window_started = false;
	rx_plot_state = (uart_plot_state_t){0};
	tx_plot_state = (uart_plot_state_t){0};
	rx_plot_state.drawing_enabled = true;
	tx_plot_state.drawing_enabled = true;

	// Fond blanc
	ILI9341_Fill(ILI9341_COLOR_WHITE);

	// Cadres verticaux des voies RX / TX (17x60)
	ILI9341_putImage_monochrome_v2(10, 30, 17, 60, image_frame_analysescreen_page1, ILI9341_COLOR_BLACK);
	ILI9341_putImage_monochrome_v2(9, 150, 17, 60, image_frame_analysescreen_page1, ILI9341_COLOR_BLACK);

	// Séparateur entre les deux chronogrammes
	ILI9341_DrawLine(10, 120, 310, 120, ILI9341_COLOR_BLACK);

	// Libellés verticaux, centrés dans leurs cadres (centres en x = 18 et x = 17)
	ILI9341_PutCentered(18, 50, "R", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	ILI9341_PutCentered(18, 60, "X", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	ILI9341_PutCentered(17, 170, "T", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	ILI9341_PutCentered(17, 180, "X", &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);

	// Graduations : chiffres (dessinés avant les traits, voir remarque) puis traits
	static const uint16_t tick_y[4]     = { 32, 93, 152, 213 };
	static const char     tick_digit[4] = { '1', '0', '1', '0' };

	for (uint16_t i = 0; i < 4; i++) {
		char s[2] = { tick_digit[i], '\0' };
		ILI9341_PutCentered(40, tick_y[i] - 4, s, &Font_7x10, ILI9341_COLOR_BLACK, ILI9341_COLOR_WHITE);
	}
	for (uint16_t i = 0; i < 4; i++) {
		ILI9341_DrawLine(44, tick_y[i], 50, tick_y[i], ILI9341_COLOR_BLACK);
	}

	// Axes du chronogramme du haut (RX) : horizontal en y = 100, vertical en x = 47
	ILI9341_DrawLine(47, 100, 300, 100, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(47, 100, 47, 20, ILI9341_COLOR_BLACK);

	// Axes du chronogramme du bas (TX) : horizontal en y = 220, vertical en x = 47
	ILI9341_DrawLine(47, 220, 300, 220, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(47, 220, 47, 140, ILI9341_COLOR_BLACK);

	// Pointes de flèche des axes verticaux (vers le haut)
	ILI9341_DrawLine(43, 25, 46, 20, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(48, 20, 51, 25, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(43, 145, 46, 140, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(48, 140, 51, 145, ILI9341_COLOR_BLACK);

	// Pointes de flèche des axes horizontaux (vers la droite)
	ILI9341_DrawLine(300, 99, 295, 96, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(300, 101, 295, 104, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(300, 219, 295, 216, ILI9341_COLOR_BLACK);
	ILI9341_DrawLine(300, 221, 295, 224, ILI9341_COLOR_BLACK);
}

void draw_analyse_screen_uart_edge(bool is_rx_channel, bool is_high, time_us_t timestamp_us)
{
	uart_plot_state_t *plot_state = is_rx_channel ? &rx_plot_state : &tx_plot_state;
	y_t high_y = is_rx_channel ? RX_PLOT_HIGH_Y : TX_PLOT_HIGH_Y;
	y_t low_y = is_rx_channel ? RX_PLOT_LOW_Y : TX_PLOT_LOW_Y;
	color_t color = is_rx_channel ? ILI9341_COLOR_RED : ILI9341_COLOR_BLUE;
	time_us_t elapsed_us;
	x_t x;
	y_t y = is_high ? high_y : low_y;

	if (!plot_window_started)
	{
		plot_window_start_us = timestamp_us;
		plot_window_started = true;
	}

	elapsed_us = timestamp_us - plot_window_start_us;
	if (elapsed_us >= (PLOT_X_MAX - PLOT_X_MIN) * PLOT_US_PER_PIXEL)
	{
		erase_uart_plot(&rx_plot_state, RX_PLOT_HIGH_Y, RX_PLOT_LOW_Y);
		erase_uart_plot(&tx_plot_state, TX_PLOT_HIGH_Y, TX_PLOT_LOW_Y);

		if (rx_plot_state.has_level)
		{
			rx_plot_state.last_x = PLOT_X_MIN;
			rx_plot_state.last_y = rx_plot_state.is_high ? RX_PLOT_HIGH_Y : RX_PLOT_LOW_Y;
			ILI9341_DrawPixel(PLOT_X_MIN, rx_plot_state.last_y, ILI9341_COLOR_RED);
			rx_plot_state.initial_high = rx_plot_state.is_high;
			rx_plot_state.edge_count = 0;
			rx_plot_state.drawing_enabled = true;
		}
		if (tx_plot_state.has_level)
		{
			tx_plot_state.last_x = PLOT_X_MIN;
			tx_plot_state.last_y = tx_plot_state.is_high ? TX_PLOT_HIGH_Y : TX_PLOT_LOW_Y;
			ILI9341_DrawPixel(PLOT_X_MIN, tx_plot_state.last_y, ILI9341_COLOR_BLUE);
			tx_plot_state.initial_high = tx_plot_state.is_high;
			tx_plot_state.edge_count = 0;
			tx_plot_state.drawing_enabled = true;
		}
		if (!rx_plot_state.has_level)
		{
			rx_plot_state.edge_count = 0;
			rx_plot_state.drawing_enabled = true;
		}
		if (!tx_plot_state.has_level)
		{
			tx_plot_state.edge_count = 0;
			tx_plot_state.drawing_enabled = true;
		}

		plot_window_start_us = timestamp_us;
		elapsed_us = 0;
	}

	x = PLOT_X_MIN + (uint16_t)(elapsed_us / PLOT_US_PER_PIXEL);

	if (!plot_state->has_level)
	{
		plot_state->has_level = true;
		plot_state->is_high = !is_high;
		plot_state->initial_high = !is_high;
		plot_state->last_x = PLOT_X_MIN;
		plot_state->last_y = plot_state->is_high ? high_y : low_y;
	}

	if (plot_state->drawing_enabled)
	{
		if (plot_state->edge_count == PLOT_MAX_EDGES)
		{
			plot_state->drawing_enabled = false;
		}
		else
		{
			if (x > plot_state->last_x)
				ILI9341_DrawLine(plot_state->last_x, plot_state->last_y, x, plot_state->last_y, color);

			if (plot_state->last_y != y)
				ILI9341_DrawLine(x, plot_state->last_y, x, y, color);

			plot_state->edges[plot_state->edge_count].x_offset = x - PLOT_X_MIN;
			plot_state->edges[plot_state->edge_count].is_high = is_high;
			plot_state->edge_count++;
		}
	}

	plot_state->last_x = x;
	plot_state->last_y = y;
	plot_state->is_high = is_high;
}

void draw_analyse_screen_page2_uart(void)
{
	LOGS_info(MODULE_NAME, "Drawing analyse_screen_page2");

	// Fond blanc
	ILI9341_Fill(ILI9341_COLOR_WHITE);

	// Panel de fond gris
	ILI9341_DrawRoundFilledRectangle(22, 14, 298, 225, 20, COLOR_PANEL);

	// Séparateur entre les blocs RX et TX
	ILI9341_DrawLine(32, 120, 288, 120, ILI9341_COLOR_BLACK);

	static char * const rxtx[2][2] = { { "R", "X" }, { "T", "X" } };

	for (uint16_t i = 0; i < 2; i++) {
		uint16_t dy = 110 * i;   // bloc RX : 0, bloc TX : 110

		// Cadre vertical + libellé empilé, centré dans le cadre (centre en x = 40)
		ILI9341_putImage_monochrome_v2(32, 35 + dy, 17, 60, image_frame_analysescreen_page1, ILI9341_COLOR_BLACK);
		ILI9341_PutCentered(40, 55 + dy, rxtx[i][0], &Font_7x10, ILI9341_COLOR_BLACK, COLOR_PANEL);
		ILI9341_PutCentered(40, 65 + dy, rxtx[i][1], &Font_7x10, ILI9341_COLOR_BLACK, COLOR_PANEL);

		// Compteurs (colonne de gauche alignée à gauche, colonne de droite centrée)
		ILI9341_Puts(64, 39 + dy, "UP :", &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);
		ILI9341_Puts(64, 76 + dy, "DOWN :", &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);
		ILI9341_PutCentered(230, 57 + dy, "LOST :", &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);
	}
}

void update_analyse_screen_page2_uart(uint32_t uart_rx_high_count, uint32_t uart_rx_low_count, uint32_t uart_tx_high_count, uint32_t uart_tx_low_count, uint32_t uart_lost_events)
{
	ILI9341_DrawFilledRectangle(64, 39, 295, 91, COLOR_PANEL);
	ILI9341_DrawFilledRectangle(64, 149, 295, 201, COLOR_PANEL);

	char text_uart_rx_high_count[16];
	char text_uart_rx_low_count[16];
	char text_uart_rx_lost_events[16];
	char text_uart_tx_high_count[16];
	char text_uart_tx_low_count[16];
	char text_uart_tx_lost_events[16];

	snprintf(text_uart_rx_high_count, sizeof(text_uart_rx_high_count), "UP : %lu", (unsigned long)uart_rx_high_count);
	ILI9341_Puts(64, 39, text_uart_rx_high_count, &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);

	snprintf(text_uart_rx_low_count, sizeof(text_uart_rx_low_count), "DOWN : %lu", (unsigned long)uart_rx_low_count);
	ILI9341_Puts(64, 76, text_uart_rx_low_count, &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);

	snprintf(text_uart_rx_lost_events, sizeof(text_uart_rx_lost_events), "LOST : %lu", (unsigned long)uart_lost_events);
	ILI9341_PutCentered(230, 57 + 110 * 1, text_uart_rx_lost_events, &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);

	snprintf(text_uart_tx_high_count, sizeof(text_uart_tx_high_count), "UP : %lu", (unsigned long)uart_tx_high_count);
	ILI9341_Puts(64, 149, text_uart_tx_high_count, &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);

	snprintf(text_uart_tx_low_count, sizeof(text_uart_tx_low_count), "DOWN : %lu", (unsigned long)uart_tx_low_count);
	ILI9341_Puts(64, 186, text_uart_tx_low_count, &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);

	snprintf(text_uart_tx_lost_events, sizeof(text_uart_tx_lost_events), "LOST : %lu", (unsigned long)uart_lost_events);
	ILI9341_PutCentered(230, 57 + 110 * 0, text_uart_tx_lost_events, &Font_11x18, ILI9341_COLOR_BLACK, COLOR_PANEL);
}