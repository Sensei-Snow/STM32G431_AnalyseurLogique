/**
 *******************************************************************************
 * @file 				state_machine.c
 * @author 				Arthur Retaillaud
 * @creation_date 		15/11/2026
 * @update_date			28/12/2026
 * @see					state_machine.h
 * @brief				Implémentation des fonctionnalités liées à la gestion de machines à états.
 *******************************************************************************
*/

/* ******************************************************* Includes ****************************************************** */
#include <stdio.h>

#include "state_machine.h"
#include "../logs/logs.h"
#include "../utils.h"

/* **************************************************** Private macros *************************************************** */
#define MODULE_NAME		"STATE MACHINE"

/* ************************************************ Private type definition ********************************************** */

/* ********************************************* Private functions declarations ****************************************** */

/* ************************************************** Private variables ************************************************** */

/* ********************************************** Private functions definitions ****************************************** */

/* ********************************************** Public functions definitions ******************************************* */
Execution_State SM_Init(StateMachine_t *sm, state_t initial_state, time_ms_t now_ms)
{
    if (sm == NULL)
    {
    	LOGS_error(MODULE_NAME, "Nonexistent state machine");
        return EXECUTION_ERROR;
    }

    LOGS_info(MODULE_NAME, "Set structure's settings of state machine");
    sm->state = initial_state;
    sm->previous_state = initial_state;
    sm->state_timestamp = now_ms;

    sm->state_changed = true;

    return EXECUTION_OK;
}

Execution_State SM_SetState(StateMachine_t *sm, state_t new_state, time_ms_t now_ms)
{
    if (sm == NULL)
    {
    	LOGS_error(MODULE_NAME, "Nonexistent state machine");
        return EXECUTION_ERROR;
    }

    if (sm->state == new_state)
    {
    	LOGS_error(MODULE_NAME, "Next state is the same as the actual state");
        return EXECUTION_ERROR;
    }

    sm->previous_state = sm->state;
    sm->state = new_state;

    sm->state_timestamp = now_ms;
    sm->state_changed = true;

    return EXECUTION_OK;
}

bool SM_IsState(const StateMachine_t *sm, state_t state)
{
    if (sm == NULL)
    {
    	LOGS_error(MODULE_NAME, "Nonexistent state machine");
        return false;
    }

    return (sm->state == state);
}

state_t SM_GetState(const StateMachine_t *sm)
{
    if (sm == NULL)
    {
    	LOGS_error(MODULE_NAME, "Nonexistent state machine");
        return 0;
    }

    return sm->state;
}

state_t SM_GetPreviousState(const StateMachine_t *sm)
{
    if (sm == NULL)
    {
    	LOGS_error(MODULE_NAME, "Nonexistent state machine");
        return 0;
    }

    return sm->previous_state;
}

time_ms_t SM_GetStateDuration(const StateMachine_t *sm, time_ms_t now_ms)
{
    if (sm == NULL)
    {
    	LOGS_error(MODULE_NAME, "Nonexistent state machine");
        return 0;
    }

    return now_ms - sm->state_timestamp;
}

bool SM_HasTimedOut(const StateMachine_t *sm, time_ms_t timeout_ms, time_ms_t now_ms)
{
    return SM_GetStateDuration(sm, now_ms) >= timeout_ms;
}

bool SM_ConsumeStateChange(StateMachine_t *sm)
{
    if (sm == NULL)
    {
    	LOGS_error(MODULE_NAME, "Nonexistent state machine");
        return false;
    }

    bool changed = sm->state_changed;

    sm->state_changed = false;

    return changed;
}
