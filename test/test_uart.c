#include <gtest/gtest.h>
#include "uart.h"
#include <string.h>

// Test fixture for UART Tests
typedef struct {
    uart_t* uart;
} UARTTest;

static UARTTest test_context;

static void UARTTest_SetUp(void) {
    test_context.uart = uart_create();
}

static void UARTTest_TearDown(void) {
    if (test_context.uart) {
        uart_destroy(test_context.uart);
        test_context.uart = NULL;
    }
    uart_clear_mock_buffer();
}

TEST(UARTTest, CreateAndDestroy) {
    uart_t* uart = uart_create();
    EXPECT_NE(uart, nullptr);
    EXPECT_FALSE(uart_is_connected(uart));
    uart_destroy(uart);
}

TEST(UARTTest, InitializationSuccess) {
    UARTTest_SetUp();
    EXPECT_TRUE(uart_initialize(test_context.uart, "/dev/ttyUSB0", 9600));
    EXPECT_TRUE(uart_is_connected(test_context.uart));
    UARTTest_TearDown();
}

TEST(UARTTest, InitializationFailureInvalidPort) {
    UARTTest_SetUp();
    EXPECT_FALSE(uart_initialize(test_context.uart, "", 9600));
    EXPECT_FALSE(uart_is_connected(test_context.uart));
    UARTTest_TearDown();
}

TEST(UARTTest, InitializationFailureInvalidBaudrate) {
    UARTTest_SetUp();
    EXPECT_FALSE(uart_initialize(test_context.uart, "/dev/ttyUSB0", 0));
    EXPECT_FALSE(uart_is_connected(test_context.uart));
    UARTTest_TearDown();
}

TEST(UARTTest, SendDataWhenConnected) {
    UARTTest_SetUp();
    uart_initialize(test_context.uart, "/dev/ttyUSB0", 115200);
    EXPECT_TRUE(uart_send_data(test_context.uart, "AT+COMMAND"));
    UARTTest_TearDown();
}

TEST(UARTTest, SendDataWhenDisconnected) {
    UARTTest_SetUp();
    EXPECT_FALSE(uart_send_data(test_context.uart, "TEST_DATA"));
    UARTTest_TearDown();
}

TEST(UARTTest, ReceiveDataWhenConnected) {
    UARTTest_SetUp();
    uart_initialize(test_context.uart, "/dev/ttyUSB0", 9600);
    const char* response = uart_receive_data(test_context.uart);
    EXPECT_STREQ(response, "UART_RESPONSE: DATA_RECEIVED");
    UARTTest_TearDown();
}

TEST(UARTTest, ReceiveDataWhenDisconnected) {
    UARTTest_SetUp();
    const char* response = uart_receive_data(test_context.uart);
    EXPECT_STREQ(response, "ERROR: UART not connected");
    UARTTest_TearDown();
}

TEST(UARTTest, ReceiveMockData) {
    UARTTest_SetUp();
    uart_initialize(test_context.uart, "/dev/ttyACM0", 57600);
    
    uart_set_mock_response("MOCK_RESPONSE:OK");
    const char* response = uart_receive_data(test_context.uart);
    EXPECT_STREQ(response, "MOCK_RESPONSE:OK");
    
    UARTTest_TearDown();
}

TEST(UARTTest, ConnectionStatus) {
    UARTTest_SetUp();
    
    EXPECT_FALSE(uart_is_connected(test_context.uart));
    uart_initialize(test_context.uart, "/dev/ttyACM0", 57600);
    EXPECT_TRUE(uart_is_connected(test_context.uart));
    uart_disconnect(test_context.uart);
    EXPECT_FALSE(uart_is_connected(test_context.uart));
    
    UARTTest_TearDown();
}

TEST(UARTTest, TimeoutConfiguration) {
    UARTTest_SetUp();
    
    EXPECT_EQ(uart_get_timeout(test_context.uart), 1000);
    uart_set_timeout(test_context.uart, 5000);
    EXPECT_EQ(uart_get_timeout(test_context.uart), 5000);
    
    UARTTest_TearDown();
}
