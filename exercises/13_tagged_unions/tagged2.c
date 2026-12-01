// tagged2.c - Switch statements on a tag
//
// Message is a tagged union with three types of message.
// handle_message returns a value that depends on the type:
//   MSG_PING   The function returns 1.
//   MSG_DATA   The function returns the length of the data.
//   MSG_CLOSE  The function returns the close code, negated.
// message_type_name returns the name of a type: "ping",
// "data" or "close".
//
// Both functions must also meet one requirement. When
// someone adds a new type to MessageType, the compiler must
// report every switch statement that does not handle the
// new type. No test can check this requirement.
//
// Event loops, protocol decoders and state machines use
// switch statements of this kind.
//
// The file does not compile.
//
// TODO: fix handle_message and message_type_name.

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

typedef enum {
    MSG_PING,
    MSG_DATA,
    MSG_CLOSE,
} MessageType;

typedef struct {
    MessageType type;
    union {
        struct {
            const uint8_t *bytes;
            size_t len;
        } data; /* MSG_DATA */
        struct {
            int code;
        } close; /* MSG_CLOSE */
    } as;
} Message;

// The contract of handle_message is at the top of the file.
int handle_message(const Message *m) {
    int result = 0;
    switch (m->type) {
    case MSG_PING:
        result = 1;
    case MSG_DATA:
        result = (int)m->as.data.len;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

// message_type_name returns the name of the type t.
const char *message_type_name(MessageType t) {
    switch (t) {
    case MSG_PING:
        return "ping";
    case MSG_DATA:
        return "data";
    default:
        return "unknown";
    }
}

int main(void) {
    const uint8_t payload[3] = {1, 2, 3};
    Message ping = {.type = MSG_PING};
    Message data = {.type = MSG_DATA,
                    .as.data = {payload, sizeof(payload)}};
    Message close_msg = {.type = MSG_CLOSE, .as.close = {7}};

    printf("%s  -> %d\n", message_type_name(ping.type),
           handle_message(&ping));
    printf("%s  -> %d\n", message_type_name(data.type),
           handle_message(&data));
    printf("%s -> %d\n", message_type_name(close_msg.type),
           handle_message(&close_msg));
    return 0;
}
