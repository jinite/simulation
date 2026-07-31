#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "setup.h"
#include "linked_list.h"
#include "information.h"
#include "revised_system_function.h"

void menu_material_settings(void);
void menu_structure_settings(void);
void menu_simple_calculation(void);
void menu_film_optimization(void);
void menu_test_mode(void);

void main()
{
	char slt_num;
	int escape_code = 1;
	
	while (escape_code)
	{
		system("cls");

		print_current_MACRO_SETTING();
		print_structure();
		printf(" 1. Material Settings\n");
		printf(" 2. Structure Settings\n");
		printf(" 3. Simple Calculation\n");
		printf(" 4. Film Optimization\n");
		printf(" t. function test mode\n");
		printf(" q. Quit Software\n");
		printf("\n");
		printf("? ");


		switch (slt_num = revised_getche())
		{
		case '1':
			printf("\n");
			printf("You selected 1\n");
			system("pause");
			menu_material_settings();
			break;

		case '2':
			printf("\n");
			printf("You selected 2\n");
			system("pause");
			menu_structure_settings();
			break;

		case '3':
			printf("\n");
			printf("You selected 3\n");
			system("pause");
			menu_simple_calculation();
			break;

		case '4':
			printf("\n");
			printf("You selected 4\n");
			system("pause");
			menu_film_optimization();
			break;

		case 't':
			printf("\n");
			printf("You selected t\n");
			system("pause");
			menu_test_mode();
			break;


		case 'q':
			escape_code = 0;
			printf("\n");
			printf("Quitting thin film simulator ... \n");
			break;

		default:
			printf("\n");
			printf("You typed something else\n");
			system("pause");
			break;
		}

	}

	system("pause");
}