#pragma once


// 1 byte memory loader moving n times
void memory_loader_hexa(void *ptr_init, int n_byte, int columns);

// 1 byte memory loader moving n times (binary)
void memory_loader_binary(void *ptr_init, int n_byte, int columns);

// bit input (char == 1 byte input) ex) "10110110"
void memory_input_binary(unsigned char *ptr_init, const char *binary_number_input);

// type / int = 1, float = 2
void bit_reader_4BYTE(void *variable, int type);