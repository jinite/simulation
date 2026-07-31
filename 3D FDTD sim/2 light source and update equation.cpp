#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

// proto type function of each feature of data processing
SETTINGS light_source_input_method(SETTINGS);
SETTINGS internal_source_range(SETTINGS);
SETTINGS internal_wave_source_setting(SETTINGS);
SETTINGS total_field_setting(SETTINGS);
SETTINGS scattering_field_setting(SETTINGS);
SETTINGS TSFS_incident_wave_setting(SETTINGS);
SETTINGS pulse_parameter_setting(SETTINGS);

SETTINGS light_source_update_equation(SETTINGS s_temp)
{
	char slt; // selection, keeping selected characters
	SETTINGS original_setting = s_temp;// make a copy of s_temp

	do // print menu list
	{
		system("cls"); // clear screen
		printf("<3D FDTD simulation>\n");

		print_setting_struct(s_temp); // print out current settings

		printf("1. light source input method\n\n");
		printf("2. internal source range\n\n");
		printf("3. internal source setting\n\n");
		printf("4. TF range setting\n\n");
		printf("5. SF range setting\n\n");
		printf("6. TF/SF incident wave setting\n\n");
		printf("7. pulse parameter setting\n\n");

		printf("q. quit defining light source & update equation without save\n\n");
		printf("s. save and quit defining light source & update equation\n\n");
		printf("Please input the process number which you want to perform : ");


		slt = getchar(); // input character

		switch (slt)
		{
		case '1': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = light_source_input_method(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '2': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = internal_source_range(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '3': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = internal_wave_source_setting(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '4': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = total_field_setting(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '5': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = scattering_field_setting(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '6': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = TSFS_incident_wave_setting(s_temp);
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			break;

		case '7': // coding finished
			while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
			system("cls");
			s_temp = pulse_parameter_setting(s_temp);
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