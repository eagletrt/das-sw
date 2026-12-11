#include "unity.h"

#include "das-fsm-api.h"

#include <stdio.h>

extern struct DasFsmData das_fsm_data;

static struct CanCommunicationNetworkConfig can_configs[CAN_COMMUNICATION_NETWORK_COUNT];

static const char *const das_fsm_state_names[DAS_FSM_STATE_COUNT] = {
    [DAS_FSM_STATE_INIT] = "INIT",
    [DAS_FSM_STATE_IDLE] = "IDLE",
    [DAS_FSM_STATE_ERROR] = "ERROR",
    [DAS_FSM_STATE_FLASH] = "FLASH",
};

static char message[64];

void setUp(void) {
    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_RC_OK, das_fsm_api_init(can_configs));
}

void tearDown(void) {
}

static void das_fsm_set_message(enum DasFsmState from, enum DasFsmState to) {
    (void)snprintf(message, sizeof(message), "%s -> %s", das_fsm_state_names[from], das_fsm_state_names[to]);
}

// Runs INIT once, so the FSM is in IDLE
static void das_fsm_go_to_idle(void) {
    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_RC_OK, das_fsm_api_run());
    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_STATE_IDLE, das_fsm_api_get_state());
}

// Starts from a new FSM and moves it to state through allowed transitions only
static void das_fsm_go_to(enum DasFsmState state) {
    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_RC_OK, das_fsm_api_init(can_configs));
    if (state == DAS_FSM_STATE_INIT) {
        return;
    }
    das_fsm_go_to_idle();
    if (state != DAS_FSM_STATE_IDLE) {
        TEST_ASSERT_EQUAL_UINT8(DAS_FSM_RC_OK, das_fsm_api_request(state));
        TEST_ASSERT_EQUAL_UINT8(DAS_FSM_RC_OK, das_fsm_api_run());
    }
    TEST_ASSERT_EQUAL_UINT8(state, das_fsm_api_get_state());
}

// B5: the CAN configuration built in main.c must reach the FSM
void test_das_fsm_api_init_should_start_in_init_and_keep_config(void) {
    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_STATE_INIT, das_fsm_api_get_state());
    TEST_ASSERT_EQUAL_PTR_MESSAGE(can_configs, das_fsm_data.can_configs, "The FSM should keep the CAN configuration");
}

// B4: main.c requests ERROR from IDLE when an ADC DMA start fails
void test_das_fsm_api_request_error_in_idle_should_go_to_error_on_next_run(void) {
    das_fsm_go_to_idle();

    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_RC_OK, das_fsm_api_request(DAS_FSM_STATE_ERROR));
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(
        DAS_FSM_STATE_IDLE, das_fsm_api_get_state(), "A request should wait for the next das_fsm_api_run()");

    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_RC_OK, das_fsm_api_run());
    TEST_ASSERT_EQUAL_UINT8(DAS_FSM_STATE_ERROR, das_fsm_api_get_state());
}

// Safety rule: once in ERROR, the FSM stays there until reset
void test_das_fsm_api_error_should_refuse_every_other_state(void) {
    for (enum DasFsmState to = DAS_FSM_STATE_INIT; to < DAS_FSM_STATE_COUNT; to++) {
        if (to == DAS_FSM_STATE_ERROR) {
            continue;
        }
        das_fsm_set_message(DAS_FSM_STATE_ERROR, to);
        das_fsm_go_to(DAS_FSM_STATE_ERROR);

        TEST_ASSERT_EQUAL_UINT8_MESSAGE(DAS_FSM_RC_ERROR, das_fsm_api_request(to), message);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(DAS_FSM_RC_OK, das_fsm_api_run(), message);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(DAS_FSM_STATE_ERROR, das_fsm_api_get_state(), message);
    }
}

// Safety rule: every state can go to ERROR
void test_das_fsm_api_every_state_should_reach_error(void) {
    for (enum DasFsmState from = DAS_FSM_STATE_INIT; from < DAS_FSM_STATE_COUNT; from++) {
        das_fsm_set_message(from, DAS_FSM_STATE_ERROR);
        das_fsm_go_to(from);

        TEST_ASSERT_EQUAL_UINT8_MESSAGE(DAS_FSM_RC_OK, das_fsm_api_request(DAS_FSM_STATE_ERROR), message);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(DAS_FSM_RC_OK, das_fsm_api_run(), message);
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(DAS_FSM_STATE_ERROR, das_fsm_api_get_state(), message);
    }
}

int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_das_fsm_api_init_should_start_in_init_and_keep_config);
    RUN_TEST(test_das_fsm_api_request_error_in_idle_should_go_to_error_on_next_run);
    RUN_TEST(test_das_fsm_api_error_should_refuse_every_other_state);
    RUN_TEST(test_das_fsm_api_every_state_should_reach_error);

    return UNITY_END();
}
