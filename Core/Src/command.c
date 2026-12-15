#include "command.h"

#define COMMAND_MIN_LENGTH 4

#define BUFFER_SIZE 128
uint8_t buffer[BUFFER_SIZE];
uint8_t readIndex = 0;
uint8_t writeIndex = 0;

void Command_AddReadIndex(uint8_t length) {
    readIndex += length;
    readIndex %= BUFFER_SIZE;
}

uint8_t Command_Read(uint8_t i) {
    uint8_t index = i % BUFFER_SIZE;
    return buffer[index];
}

uint8_t Command_GetLength() {
    if (readIndex == writeIndex) {
        return 0;
    } else if (writeIndex + 1 == readIndex || (writeIndex == BUFFER_SIZE - 1 && readIndex == 0)) {
        return BUFFER_SIZE;
    } else if (writeIndex > readIndex) {
        return writeIndex - readIndex;
    } else {
        return BUFFER_SIZE - readIndex + writeIndex;
    }

    // return (writeIndex + BUFFER_SIZE - readIndex) % BUFFER_SIZE;
}

uint8_t Command_GetRemain() {
    return BUFFER_SIZE - Command_GetLength();
}

uint8_t Command_Write(uint8_t *data, uint8_t length) {
    if (length > Command_GetRemain()) {
        return 0;
    }

    if (writeIndex + length < BUFFER_SIZE) {
        memcpy(&buffer[writeIndex], data, length);
        writeIndex += length;
    } else {
        uint8_t firstLength = BUFFER_SIZE - writeIndex;
        memcpy(&buffer[writeIndex], data, firstLength);
        memcpy(buffer, &data[firstLength], length - firstLength);
        writeIndex = length - firstLength;
    }
    return length;
}

uint8_t Command_GetCommand(uint8_t *command) {
    while(1) {
        if (Command_GetLength() < COMMAND_MIN_LENGTH) {
            return 0;
        }

        if (Command_Read(readIndex) != 0xAA) {
            Command_AddReadIndex(1);
            continue;
        }

        uint8_t length = Command_Read(readIndex + 1);
        if (Command_GetLength() < length) {
            return 0;
        }

        uint8_t sum = 0;
        for (uint8_t i = 0; i < length - 1; i++) {
            sum += Command_Read(readIndex + i);
        }
        if (sum != Command_Read(readIndex + length - 1)) {
            Command_AddReadIndex(1);
            continue;
        }

        for (uint8_t i = 0; i < length; i++) {
            command[i] = Command_Read(readIndex + i);
        }
        Command_AddReadIndex(length);
        return length;
    }
}