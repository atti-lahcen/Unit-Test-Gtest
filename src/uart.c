#include "uart.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

// Global mock buffer for testing
static char mock_response_buffer[1024] = {0};
static bool mock_response_set = false;

uart_t* uart_create(void) {
    uart_t* uart = (uart_t*)malloc(sizeof(uart_t));
    if (uart) {
        uart->connected = false;
        uart->current_port = NULL;
        uart->current_baudrate = 0;
        uart->timeout_ms = 1000;
    }
    return uart;
}

void uart_destroy(uart_t* uart) {
    if (uart) {
        if (uart->current_port) {
            free((void*)uart->current_port);
        }
        free(uart);
    }
}

bool uart_initialize(uart_t* uart, const char* port, int baudrate) {
    if (!uart || !port || strlen(port) == 0) {
        printf("UART Error: Invalid parameters\n");
        return false;
    }
    
    if (baudrate <= 0) {
        printf("UART Error: Invalid baudrate: %d\n", baudrate);
        return false;
    }
    
    // Store port (make a copy)
    if (uart->current_port) {
        free((void*)uart->current_port);
    }
    uart->current_port = strdup(port);
    uart->current_baudrate = baudrate;
    uart->connected = true;
    
    printf("UART: Successfully initialized %s at %d baud\n", port, baudrate);
    return true;
}

bool uart_send_data(uart_t* uart, const char* data) {
    if (!uart || !uart->connected) {
        printf("UART Error: Not connected. Cannot send data.\n");
        return false;
    }
    
    if (!data || strlen(data) == 0) {
        printf("UART Warning: Attempting to send empty data\n");
        return true;
    }
    
    printf("UART: Sending data -> %s\n", data);
    usleep(10000);
    return true;
}

const char* uart_receive_data(uart_t* uart) {
    if (!uart || !uart->connected) {
        return "ERROR: UART not connected";
    }
    
    usleep(5000);
    
    if (mock_response_set) {
        mock_response_set = false;
        return mock_response_buffer;
    }
    
    return "UART_RESPONSE: DATA_RECEIVED";
}

bool uart_is_connected(const uart_t* uart) {
    return uart && uart->connected;
}

void uart_disconnect(uart_t* uart) {
    if (uart && uart->connected) {
        printf("UART: Disconnecting from %s\n", uart->current_port);
        uart->connected = false;
        if (uart->current_port) {
            free((void*)uart->current_port);
            uart->current_port = NULL;
        }
        uart->current_baudrate = 0;
    }
}

void uart_set_timeout(uart_t* uart, int milliseconds) {
    if (uart && milliseconds >= 0) {
        uart->timeout_ms = milliseconds;
        printf("UART: Timeout set to %d ms\n", milliseconds);
    }
}

int uart_get_timeout(const uart_t* uart) {
    return uart ? uart->timeout_ms : -1;
}

void uart_set_mock_response(const char* response) {
    if (response) {
        strncpy(mock_response_buffer, response, sizeof(mock_response_buffer) - 1);
        mock_response_buffer[sizeof(mock_response_buffer) - 1] = '\0';
        mock_response_set = true;
    }
}

void uart_clear_mock_buffer(void) {
    mock_response_buffer[0] = '\0';
    mock_response_set = false;
}
