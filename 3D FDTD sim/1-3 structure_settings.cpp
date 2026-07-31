#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

// proto type function of each feature of data processing
SETTINGS field_scale_settings(SETTINGS);
SETTINGS analytic_structure_layer_settings(SETTINGS);
SETTINGS making_grid_field(SETTINGS);


SETTINGS structure_settings(SETTINGS s_temp)
{
	char slt; // selection, keeping selected characters
	SETTINGS original_setting = s_temp;// make a copy of s_temp

	do // print menu list
	{
		system("cls"); // clear screen
		printf("<3D FDTD simulation>\n");

		print_setting_struct(s_temp); // print out current settings

		printf("1. field range settings\n\n");
		printf("2. analytic structure layer settings\n\n");
		printf("3. making grid field\n\n");
		printf("q. quit parameter settings without save\n\n");
		printf("s. save and quit parameter settings\n\n");
		printf("Please input the process number which you want to perform : ");


		slt = getchar(); // input character

		switch (slt)
		{
		case '1': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = field_scale_settings(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '2':// working-------------------------------------------------------------------------------
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = analytic_structure_layer_settings(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '3':// working-------------------------------------------------------------------------------
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = making_grid_field(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case 'q': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			return original_setting;
			break;

		case 's': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			return s_temp;
			break;

		default: // coding finished
			printf("\nYou input wrong number : %c", slt);
			printf("\nPlease input proper number.\n\n");
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream

		}

		printf("\n");
		system("pause");

	} while (1); // always TRUE

}
