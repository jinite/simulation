#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "material and csv file operation.h"

SETTINGS csv_file_registration(SETTINGS);
SETTINGS file_transform_2csv(SETTINGS);
void delete_one_mat(void);

SETTINGS material_file_registration(SETTINGS s_temp)
{

	char slt; // selection, keeping selected characters
	SETTINGS original_setting = s_temp;// make a copy of s_temp

	do // print menu list
	{
		system("cls"); // clear screen
		printf("<3D FDTD simulation>\n");


		print_material_info(); // print information of registered materials

		printf("1. file registration (you can only register .csv file)\n\n");
		printf("2. file transform to .csv format\n\n");
		printf("3. delete one material information\n\n");
		printf("4. making readable material file\n\n");
		printf("q. quit parameter settings without save\n\n");
		printf("s. save and quit parameter settings\n\n");
		printf("Please input the process number which you want to perform : ");


		slt = getchar(); // input character

		switch (slt)
		{
		case '1': // working
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = csv_file_registration(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '2':// working
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			s_temp = file_transform_2csv(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '3':// working
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			delete_one_mat();
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '4':// working
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			// redefine fast-accessible material constant as MATERIAL_CONSTANT_RECONST file
			redef_mater_const(s_temp, MATERIAL_SETTING, MATERIAL_CONSTANT_RECONST);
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

