#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include "memory_control.h"



// 1 byte memory loader moving n times (hexadecimal)
void memory_loader_hexa(void *ptr_init, int n_byte, int columns)
{

	unsigned char *ptr = (unsigned char *)ptr_init;
	int i;

	printf("\n You try to load memory : \n");
	for (i = 1; i <= n_byte; i++, ptr++)
	{
		printf("%02X ", *ptr);
		if ((i%columns) == 0) printf("\n");
	}
	printf("\n");
	system("pause");
}

// 1 byte memory loader moving n times (binary)
void memory_loader_binary(void *ptr_init, int n_byte, int columns)
{

	unsigned char *ptr = (unsigned char *)ptr_init;
	int i;

	printf("\n You try to load memory : \n");
	for (i = 1; i <= n_byte; i++, ptr++)
	{
		if (((*ptr)&((unsigned char)128)) == (unsigned char)128) printf("1");
		else printf("0");
		if (((*ptr)&((unsigned char)64)) == (unsigned char)64) printf("1");
		else printf("0");
		if (((*ptr)&((unsigned char)32)) == (unsigned char)32) printf("1");
		else printf("0");
		if (((*ptr)&((unsigned char)16)) == (unsigned char)16) printf("1");
		else printf("0");
		printf(" ");
		if (((*ptr)&((unsigned char)8)) == (unsigned char)8) printf("1");
		else printf("0");
		if (((*ptr)&((unsigned char)4)) == (unsigned char)4) printf("1");
		else printf("0");
		if (((*ptr)&((unsigned char)2)) == (unsigned char)2) printf("1");
		else printf("0");
		if (((*ptr)&((unsigned char)1)) == (unsigned char)1) printf("1");
		else printf("0");
		printf("   ");
		if ((i%columns) == 0) printf("\n");
	}
	printf("\n");
	system("pause");
}


// bit input (char == 1 byte input) ex) "10110110"
void memory_input_binary(unsigned char *ptr_init, const char *binary_number_input)
{
	unsigned char original = *ptr_init;
	*ptr_init = 0; // initialize value

	if (*binary_number_input == '1') *ptr_init += 128;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}
	if (*(binary_number_input + 1) == '1') *ptr_init += 64;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}
	if (*(binary_number_input + 2) == '1') *ptr_init += 32;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}
	if (*(binary_number_input + 3) == '1') *ptr_init += 16;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}
	if (*(binary_number_input + 4) == '1') *ptr_init += 8;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}
	if (*(binary_number_input + 5) == '1') *ptr_init += 4;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}
	if (*(binary_number_input + 6) == '1') *ptr_init += 2;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}
	if (*(binary_number_input + 7) == '1') *ptr_init += 1;
	else if (*binary_number_input == '\0')
	{
		*ptr_init = original;
		return;
	}	
}











// transform hexa code to floating point value



// type / int = 1, float = 2
void bit_reader_4BYTE(void *variable, int type)
{
	struct bit_field {
		unsigned b1 : 1;
		unsigned b2 : 1;
		unsigned b3 : 1;
		unsigned b4 : 1;
		unsigned b5 : 1;
		unsigned b6 : 1;
		unsigned b7 : 1;
		unsigned b8 : 1;
		unsigned b9 : 1;
		unsigned b10 : 1;
		unsigned b11 : 1;
		unsigned b12 : 1;
		unsigned b13 : 1;
		unsigned b14 : 1;
		unsigned b15 : 1;
		unsigned b16 : 1;
		unsigned b17 : 1;
		unsigned b18 : 1;
		unsigned b19 : 1;
		unsigned b20 : 1;
		unsigned b21 : 1;
		unsigned b22 : 1;
		unsigned b23 : 1;
		unsigned b24 : 1;
		unsigned b25 : 1;
		unsigned b26 : 1;
		unsigned b27 : 1;
		unsigned b28 : 1;
		unsigned b29 : 1;
		unsigned b30 : 1;
		unsigned b31 : 1;
		unsigned b32 : 1;

	};
	union float_bit {
		int test_int;
		float test_float;
		struct bit_field bit;
	};

	union float_bit bittester = {};

	switch (type)
	{
	case 1: // int
		bittester.test_int = *((int*)variable);
		break;

	case 2: // float
		bittester.test_float = *((float*)variable);
		break;

	default:
		bittester.test_int = 0;
		break;
	}

	printf("\n");
	printf("%d ", bittester.bit.b1);
	printf("%d ", bittester.bit.b2);
	printf("%d ", bittester.bit.b3);
	printf("%d ", bittester.bit.b4);
	printf("%d ", bittester.bit.b5);
	printf("%d ", bittester.bit.b6);
	printf("%d ", bittester.bit.b7);
	printf("%d ", bittester.bit.b8);
	printf(" ");
	printf("%d ", bittester.bit.b9);
	printf("%d ", bittester.bit.b10);
	printf("%d ", bittester.bit.b11);
	printf("%d ", bittester.bit.b12);
	printf("%d ", bittester.bit.b13);
	printf("%d ", bittester.bit.b14);
	printf("%d ", bittester.bit.b15);
	printf("%d ", bittester.bit.b16);
	printf(" ");
	printf("%d ", bittester.bit.b17);
	printf("%d ", bittester.bit.b18);
	printf("%d ", bittester.bit.b19);
	printf("%d ", bittester.bit.b20);
	printf("%d ", bittester.bit.b21);
	printf("%d ", bittester.bit.b22);
	printf("%d ", bittester.bit.b23);
	printf("%d ", bittester.bit.b24);
	printf(" ");
	printf("%d ", bittester.bit.b25);
	printf("%d ", bittester.bit.b26);
	printf("%d ", bittester.bit.b27);
	printf("%d ", bittester.bit.b28);
	printf("%d ", bittester.bit.b29);
	printf("%d ", bittester.bit.b30);
	printf("%d ", bittester.bit.b31);
	printf("%d ", bittester.bit.b32);
	printf("\n");

}