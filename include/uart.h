#ifndef UART_H
#define UART_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// UART structure
typedef struct {
    bool connected;
    const char* current_port;
    int current_baudrate;
    int timeout_ms;
} uart_t;

// Function prototypes
uart_t* uart_create(void);
void uart_destroy(uart_t* uart);

bool uart_initialize(uart_t* uart, const char* port, int baudrate);
bool uart_send_data(uart_t* uart, const char* data);
const char* uart_receive_data(uart_t* uart);
bool uart_is_connected(const uart_t* uart);
void uart_disconnect(uart_t* uart);
void uart_set_timeout(uart_t* uart, int milliseconds);
int uart_get_timeout(const uart_t* uart);

// Mock functions for testing
void uart_set_mock_response(const char* response);
void uart_clear_mock_buffer(void);

#ifdef __cplusplus
}
#endif

#endif // UART_H
