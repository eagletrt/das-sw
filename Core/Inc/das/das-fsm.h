#ifndef DAS_FSM_H
#define DAS_FSM_H

#include "can-communication.h"
#include "eagletrt.h"
#include <stdint.h>

/*!
 * \brief States of the DAS state machine
 *
 * \details The value of each state is its index in the libfsm state table
 */
enum DasFsmState : uint8_t {
    DAS_FSM_STATE_INIT,  /*!< Initializes the modules */
    DAS_FSM_STATE_IDLE,  /*!< Normal operation */
    DAS_FSM_STATE_ERROR, /*!< Fatal error, the FSM does not leave this state */
    DAS_FSM_STATE_FLASH, /*!< Firmware update */
    DAS_FSM_STATE_COUNT  /*!< Total number of states */
};

enum DasFsmReturnCode : uint8_t {
    DAS_FSM_RC_OK,   /*!< Operation completed successfully */
    DAS_FSM_RC_ERROR /*!< The FSM library refused the operation */
};

/*!
 * \brief Data given to every state function
 */
struct DasFsmData {
    const struct CanCommunicationNetworkConfig *can_configs; /*!< One configuration for each CAN network */
};

#endif // DAS_FSM_H
