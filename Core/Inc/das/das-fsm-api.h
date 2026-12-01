#ifndef DAS_FSM_API_H
#define DAS_FSM_API_H

#include "das-fsm.h"
#include "can-communication.h"

/*!
 * \brief Checks the state table and puts the FSM in DAS_FSM_STATE_INIT
 *
 * \param can_configs One configuration for each CAN network. The FSM keeps the
 *        pointer, so the array must stay valid while the FSM runs
 *
 * \retval DAS_FSM_RC_OK if successful
 * \retval DAS_FSM_RC_ERROR if \p can_configs is NULL or the state table is not valid
 */
enum DasFsmReturnCode das_fsm_api_init(const struct CanCommunicationNetworkConfig *can_configs);

/*!
 * \brief Runs the function of the current state, then does the requested transition
 *
 * \retval DAS_FSM_RC_OK if successful
 * \retval DAS_FSM_RC_ERROR if the FSM is not initialized or the transition is not valid
 */
enum DasFsmReturnCode das_fsm_api_run(void);

/*!
 * \brief Requests a transition, done at the end of the next das_fsm_api_run()
 *
 * \param state The state to go to
 *
 * \retval DAS_FSM_RC_OK if successful
 * \retval DAS_FSM_RC_ERROR if the current state has no transition to \p state
 */
enum DasFsmReturnCode das_fsm_api_request(enum DasFsmState state);

/*!
 * \brief Gets the current state
 *
 * \retval enum DasFsmState the current state
 */
enum DasFsmState das_fsm_api_get_state(void);

#endif // DAS_FSM_API_H
