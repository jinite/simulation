#pragma once

#define TEST_MODE_X

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "function tester.h"



// proto type function of each feature of data processing
SETTINGS parameter_settings(SETTINGS);
SETTINGS light_source_update_equation(SETTINGS);
SETTINGS data_sampling_method_setting(SETTINGS);
SETTINGS start_simulation(SETTINGS);


#ifdef TEST_MODE

void main()
{
	SETTINGS a;
	a = {};
	printf("%f\n", a.c0);


	system("pause");
}


#else
void main() //main menu, main exe file
{
	
	char slt; // selection, keeping selected characters
	unsigned char quit; // key to escape nested loop (0 = loop again , 1 = escape)

	SETTINGS original_setting; // original setting structure variable, and this is loaded from setting.dat file
	SETTINGS s_temp;// temporary setting. when you select 'save', this will be saved in setting.dat file, and when you discard 'save', this will be discarded.


	original_setting = setting_loader();// setting loader code block to original_setting
	s_temp = original_setting;// make a cope to process
	
	do // print menu list
	{
		system("cls"); // clear screen
		printf("<3D FDTD simulation>\n");

		print_setting_struct(s_temp); // print out current settings

		printf("1. parameter settings\n\n");
		printf("2. defining light source & update equation\n\n");
		printf("3. data sampling method\n\n");
		printf("4. start 3D FDTD simulation\n\n");
		printf("t. C language - function tester\n\n");
		printf("q. quit program without save\n\n");
		printf("s. save settings and quit program\n\n");
		printf("Please input the process number which you want to perform : ");

		slt = getchar(); // input character
		quit = 0; // key to escape nested loop (0 = loop again , 1 = escape)

		switch (slt)
			{
			case '1':
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				system("cls");
				s_temp = parameter_settings(s_temp); // --------------now working (partially finished)--------///
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				break;

			case '2': // coding finished
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				system("cls");
				s_temp = light_source_update_equation(s_temp);
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				break;

			case '3': // coding finished
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				system("cls");
				s_temp = data_sampling_method_setting(s_temp);
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				break;

			case '4':// ------------ not yet finished ---------------------------------------------------------
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				system("cls");
				start_simulation(s_temp);
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				break;

			case 't':// ------------ not yet finished ---------------------------------------------------------
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				system("cls");
				funciton_tester();
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				break;
				
			case 'q': // coding finished
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				quit = 1; // escape key activation
				break;

			case 's': // coding finished
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream
				setting_saver(s_temp);
				quit = 1; // escape key activation
				break;

			default: // coding finished
				printf("\nYou input wrong number : %c",slt);
				printf("\nPlease input proper number.\n\n");
				while ((slt = getchar()) != '\n'&&slt != EOF); //flush keyboard input stream

			}

		printf("\n");
		system("pause");

		if (quit == 1) break; // escape the loop if key is activated

	} while (1); // always TRUE

}

#endif