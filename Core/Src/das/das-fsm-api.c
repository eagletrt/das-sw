#include "das-fsm-api.h"
#include "eagletrt-api.h"
#include "eagletrt-fsm-api.h"
#include "feedback-api.h"
#include "potentiometer-api.h"

/*!
 * \brief Data given to every state function
 */
struct DasFsmData {
    const struct CanCommunicationNetworkConfig *can_configs; /*!< One configuration for each CAN network */
};

static struct FSMHandler das_fsm_handler;
static struct DasFsmData das_fsm_data;

static void das_fsm_do_init(void *data);
static void das_fsm_do_idle(void *data);
static void das_fsm_do_error(void *data);
static void das_fsm_do_flash(void *data);

static const struct Transition das_fsm_init_transitions[] = {
    { .to = DAS_FSM_STATE_IDLE,  .function = NULL },
    { .to = DAS_FSM_STATE_ERROR, .function = NULL },
};

static const struct Transition das_fsm_idle_transitions[] = {
    { .to = DAS_FSM_STATE_FLASH, .function = NULL },
    { .to = DAS_FSM_STATE_ERROR, .function = NULL },
};

static const struct Transition das_fsm_flash_transitions[] = {
    { .to = DAS_FSM_STATE_IDLE,  .function = NULL },
    { .to = DAS_FSM_STATE_ERROR, .function = NULL },
};

static const struct State das_fsm_states[DAS_FSM_STATE_COUNT] = {
    [DAS_FSM_STATE_INIT] = {
                            .id = DAS_FSM_STATE_INIT,
                            .function = das_fsm_do_init,
                            .next_default = DAS_FSM_STATE_IDLE,
                            .transitions = das_fsm_init_transitions,
                            .num_transitions = EAGLETRT_FSM_TRANSITION_LEN(das_fsm_init_transitions),
                            },
    [DAS_FSM_STATE_IDLE] = {
                            .id = DAS_FSM_STATE_IDLE,
                            .function = das_fsm_do_idle,
                            .next_default = DAS_FSM_STATE_IDLE,
                            .transitions = das_fsm_idle_transitions,
                            .num_transitions = EAGLETRT_FSM_TRANSITION_LEN(das_fsm_idle_transitions),
                            },
    // ERROR has no transitions: the FSM stays there until reset
    [DAS_FSM_STATE_ERROR] = {
                            .id = DAS_FSM_STATE_ERROR,
                            .function = das_fsm_do_error,
                            .next_default = DAS_FSM_STATE_ERROR,
                            .transitions = NULL,
                            .num_transitions = 0,
                            },
    [DAS_FSM_STATE_FLASH] = {
                            .id = DAS_FSM_STATE_FLASH,
                            .function = das_fsm_do_flash,
                            .next_default = DAS_FSM_STATE_FLASH,
                            .transitions = das_fsm_flash_transitions,
                            .num_transitions = EAGLETRT_FSM_TRANSITION_LEN(das_fsm_flash_transitions),
                            },
};

enum DasFsmReturnCode das_fsm_api_init(const struct CanCommunicationNetworkConfig *can_configs) {
    if (can_configs == NULL) {
        return DAS_FSM_RC_ERROR;
    }
    das_fsm_data.can_configs = can_configs;
    if (fsm_api_init(&das_fsm_handler, das_fsm_states, DAS_FSM_STATE_COUNT, DAS_FSM_STATE_INIT) != FSM_RC_OK) {
        return DAS_FSM_RC_ERROR;
    }
    return DAS_FSM_RC_OK;
}

enum DasFsmReturnCode das_fsm_api_run(void) {
    if (fsm_api_run_state(&das_fsm_handler, &das_fsm_data) != FSM_RC_OK) {
        return DAS_FSM_RC_ERROR;
    }
    return DAS_FSM_RC_OK;
}

enum DasFsmReturnCode das_fsm_api_request(enum DasFsmState state) {
    if (fsm_api_transition_to(&das_fsm_handler, state) != FSM_RC_OK) {
        return DAS_FSM_RC_ERROR;
    }
    return DAS_FSM_RC_OK;
}

enum DasFsmState das_fsm_api_get_state(void) {
    return (enum DasFsmState)fsm_api_get_state(&das_fsm_handler);
}

static void das_fsm_do_init(void *data) {
    // The CAN configuration in data is not used yet: CAN start-up is TODO #3
    EAGLETRT_API_UNUSED(data);
    if (feedback_api_init() != FEEDBACK_RC_OK || potentiometer_api_init() != POTENTIOMETER_RC_OK) {
        (void)das_fsm_api_request(DAS_FSM_STATE_ERROR);
    }
}

static void das_fsm_do_idle(void *data) {
    EAGLETRT_API_UNUSED(data);
}

static void das_fsm_do_error(void *data) {
    EAGLETRT_API_UNUSED(data);
}

static void das_fsm_do_flash(void *data) {
    EAGLETRT_API_UNUSED(data);
}
