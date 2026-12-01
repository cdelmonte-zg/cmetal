// tagged2_test.c - Tests for tagged2.c

#include "cmetal_exercise.h"

TEST(test_ping_returns_one) {
    Message m = {.type = MSG_PING};
    ASSERT_EQ(handle_message(&m), 1);
}

TEST(test_data_reports_length) {
    const uint8_t payload[5] = {0};
    Message m = {.type = MSG_DATA, .as.data = {payload, 5}};
    ASSERT_EQ(handle_message(&m), 5);
}

TEST(test_close_reports_negative_code) {
    Message m = {.type = MSG_CLOSE, .as.close = {7}};
    ASSERT_EQ(handle_message(&m), -7);
}

TEST(test_every_type_has_a_name) {
    ASSERT_STR_EQ(message_type_name(MSG_PING), "ping");
    ASSERT_STR_EQ(message_type_name(MSG_DATA), "data");
    ASSERT_STR_EQ(message_type_name(MSG_CLOSE), "close");
}

int main(void) {
    RUN_TEST(test_ping_returns_one);
    RUN_TEST(test_data_reports_length);
    RUN_TEST(test_close_reports_negative_code);
    RUN_TEST(test_every_type_has_a_name);
    TEST_REPORT();
}
