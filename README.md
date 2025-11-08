# Unit-Test-Gtest
Firmware Unit Testing Framework with Google Test using CMake
A comprehensive, production-ready unit testing framework for embedded firmware using Google Test (GTest) and Google Mock (GMock). This project provides a solid foundation for writing, running, and automating unit tests for C/C++ firmware projects.



Installations: 
# Update package list
sudo apt update

# Install essential build tools
sudo apt install -y build-essential cmake git

# Install Google Test dependencies
sudo apt install -y libgtest-dev

# Optional: Install pkg-config if not already installed
sudo apt install -y pkg-config

#Test Coverage

The project includes comprehensive tests for:

    UART Initialization: Success and failure cases with various baudrates

    Data Transmission: Send operations in connected/disconnected states

    Data Reception: Receive operations with mock responses

    Connection Management: Connection status and disconnection

    Error Handling: Invalid parameters and error conditions

    Configuration: Timeout settings and parameter validation