#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "grid operation.h"

// proto type function of each feature of data processing
SETTINGS add_one_layer(SETTINGS);
SETTINGS layer_macro(SETTINGS);
SETTINGS exchange_positions(SETTINGS);
SETTINGS delete_one_layer(SETTINGS);

SETTINGS grid_field_settings(SETTINGS);
SETTINGS make_grid(SETTINGS);

SETTINGS field_scale_settings(SETTINGS s_temp) // #1-3-1
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<FIELD RANGE SETTINGS (SI unit)>\n\n");

	printf("\n structure scale (m) : (current val.) %g -> (new val.) ", s_temp.scales);
	scanf("%f", &s_temp.scales);


	printf(" field size x (SCALEs) from : (current val.) %g -> (new val.) ", s_temp.f_size_1.x);
	scanf("%f", &s_temp.f_size_1.x);

	printf(" field size y (SCALEs) from : (current val.) %g -> (new val.) ", s_temp.f_size_1.y);
	scanf("%f", &s_temp.f_size_1.y);

	printf(" field size z (SCALEs) from : (current val.) %g -> (new val.) ", s_temp.f_size_1.z);
	scanf("%f", &s_temp.f_size_1.z);

	printf("\n");

	printf(" field size x (SCALEs) to : (current val.) %g -> (new val.) ", s_temp.f_size_2.x);
	scanf("%f", &s_temp.f_size_2.x);

	printf(" field size y (SCALEs) to : (current val.) %g -> (new val.) ", s_temp.f_size_2.y);
	scanf("%f", &s_temp.f_size_2.y);

	printf(" field size z (SCALEs) to : (current val.) %g -> (new val.) ", s_temp.f_size_2.z);
	scanf("%f", &s_temp.f_size_2.z);

	printf("\n\n you input the values as follows -> %g, %g, %g, %g, %g, %g, %g\n\n", s_temp.scales, s_temp.f_size_1.x, s_temp.f_size_1.y, s_temp.f_size_1.z, s_temp.f_size_2.x, s_temp.f_size_2.y, s_temp.f_size_2.z);

	return s_temp;
}

SETTINGS analytic_structure_layer_settings(SETTINGS s_temp) // #1-3-2
{
	
	char slt; // selection, keeping selected characters
	SETTINGS original_setting = s_temp;// make a copy of s_temp

	do // print menu list
	{
		system("cls"); // clear screen
		printf("<3D FDTD simulation>\n");

		/*
		print_setting_struct(s_temp); // print out current settings
		*/

		print_layer_info(); // print out current layer information

		printf("1. add one layer\n\n");
		printf("2. layer macro\n\n");
		printf("3. exchange positions of two layers\n\n");
		printf("4. delete one layer\n\n");
		printf("q. quit parameter settings without save\n\n");
		printf("s. save and quit parameter settings\n\n");
		printf("Please input the process number which you want to perform : ");


		slt = getchar(); // input character

		switch (slt)
		{
		case '1': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = add_one_layer(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '2': // working
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = layer_macro(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '3': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = exchange_positions(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '4': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = delete_one_layer(s_temp);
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


SETTINGS making_grid_field(SETTINGS s_temp) // #1-3-3
{

	char slt; // selection, keeping selected characters
	SETTINGS original_setting = s_temp;// make a copy of s_temp

	do // print menu list
	{
		system("cls"); // clear screen
		printf("<3D FDTD simulation>\n");

		print_setting_struct(s_temp); // print out current settings

		printf("1. grid field settings\n\n");
		printf("2. make a grid\n\n");
		printf("3. generate .CSV file for grid\n\n");
		printf("q. quit parameter settings without save\n\n");
		printf("s. save and quit parameter settings\n\n");
		printf("Please input the process number which you want to perform : ");


		slt = getchar(); // input character

		switch (slt)
		{
		case '1': // working
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = grid_field_settings(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '2':// pending
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = make_grid(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '3':// coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			printf("\ntransformation of grid data into csv data\n");
			g2csv();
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