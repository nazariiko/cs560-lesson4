#include <iostream>

void printBits8(uint8_t v) {
    for (int i = 7; i >= 0; i--) printf("%d", (v >> i) & 1);
}

void printBits32(uint32_t v) {
    for (int i = 31; i >= 0; i--) printf("%d", (v >> i) & 1);
}

uint8_t bitSwap(uint8_t value) {
    uint8_t result = 0;
    for (int i = 0; i < 8; i++) {
        result = (result << 1) | value & 1; // зсуваємо результат вліво і додаємо 1 біт;
        value >>= 1;
    }
    return result;
}

uint32_t byteSwap(uint32_t value) {
    uint32_t result = 0;
    for (int i = 0; i < 4; i++) {
        result = (result << 8) | value & 0xFF;
        value >>= 8;
    }
    return result;
}

uint8_t pack(uint8_t value0, uint8_t value1, uint8_t value2, uint8_t value3, uint8_t value4, uint8_t value5, uint8_t value6, uint8_t value7) {
    uint8_t  arr[8] = { value0, value1, value2, value3, value4, value5, value6, value7 };
    uint8_t result = 0;
    for (int i = 7; i >= 0; i--) {
        uint8_t current_value = arr[i];
        result = (result << 1) | current_value;
    }
    return result;
}

uint8_t isBitSet(uint8_t value, int bitIndex) {
    return (value >> bitIndex) & 1;
}

uint8_t popCount(uint32_t value) {
    uint8_t count = 0;
    while (value != 0) {
        uint8_t low_bit = value & 1;
        if (low_bit == 1) {
            count++;
        }
        value >>= 1;
    }
    return count;
}

uint8_t setBit(uint8_t value, int bitIndex) {
    uint8_t temp = 1;
    temp <<= bitIndex;
    return value | temp;
}

uint8_t clearBit(uint8_t value, int bitIndex) {
    uint8_t temp = 1;
    temp <<= bitIndex;
    temp = ~temp;
    return value & temp;
}

uint8_t toggleBit(uint8_t value, int bitIndex) {
    uint8_t temp = 1;
    temp <<= bitIndex;
    return value ^ temp;
}

int main() {
    // split uint16_t packed
    uint16_t packed = 0xABCD;
    uint8_t high = packed >> 8 & 0xFF;
    uint8_t low = packed & 0xFF;
    printf("split: high=0x%02X low=0x%02X\n", high, low);

    // assemble a uint16_t back from two uint8_t values
    uint16_t back_packed = (high << 8) | low;
    printf("assembled: 0x%04X\n", back_packed);

    // uint8_t bitSwap(uint8_t value) — reverse the order of the bits
    uint8_t bits_to_swap = 0b00001111;
    printf("bitSwap: "); printBits8(bitSwap(bits_to_swap)); printf("\n");

    // uint32_t byteSwap(uint32_t value)
    uint32_t bytes_to_swap = 0b00010001001000100011001101000100;
    printf("byteSwap: "); printBits32(byteSwap(bytes_to_swap)); printf("\n");

    // uint8_t pack(uint8_t value0, ... uint8_t value7) — pack 8 logical 0/1 values into a single uint8_t — e.g. pack(1,1,1,1,0,0,0,0) → 0b00001111
    uint8_t packed_result = pack(1,1,1,1,0,0,0,0);
    printf("pack: "); printBits8(packed_result); printf("\n");

    // uint8_t isBitSet(uint8_t value, int bitIndex) — return the value of bit bitIndex in value — e.g. isBitSet(0b00001111, 0) → 1, isBitSet(0b00001111, 4) → 0
    uint8_t is_bit_set_1 = isBitSet(0b00001111, 0);
    uint8_t is_bit_set_2 = isBitSet(0b00001111, 4);
    printf("isBitSet(0b00001111, 0) = %u\n", is_bit_set_1);
    printf("isBitSet(0b00001111, 4) = %u\n", is_bit_set_2);

    // uint8_t popCount(uint32_t value) — return the number of set bits in value — e.g. popCount(0b00001111) → 4
    uint8_t count = popCount(0b00000111);
    printf("popCount: %u\n", count);

    // uint8_t setBit(uint8_t value, int bitIndex) — return a new value with bit bitIndex set to 1 — e.g. setBit(0b00000000, 4) → 0b00010000
    uint8_t set_bit_result = setBit(0b00000000, 4);
    printf("setBit: "); printBits8(set_bit_result); printf("\n");

    // uint8_t clearBit(uint8_t value, int bitIndex) — return a new value with bit bitIndex cleared to 0 — e.g. clearBit(0b11111111, 4) → 0b11101111
    uint8_t clear_bit_result = clearBit(0b11111111, 4);
    printf("clearBit: "); printBits8(clear_bit_result); printf("\n");

    // uint8_t toggleBit(uint8_t value, int bitIndex) — return a new value with bit bitIndex flipped — e.g. toggleBit(0b00001111, 0) → 0b00001110
    uint8_t toggle_bit_result = toggleBit(0b00001111, 0);
    printf("toggleBit: "); printBits8(toggle_bit_result); printf("\n");
}