#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

SETTINGS basic_parameter_settings(SETTINGS s_temp) // #1-1
{

	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<PROPERTY OF NATURE (SI unit)>\n\n");

	printf(" speed of light in ambient (m/s) : (current val.) %g -> (new val.) ", s_temp.c0);
	scanf("%f",&s_temp.c0);

	printf(" permeability in ambient (N/s^2) : (current val.) %g -> (new val.) ", s_temp.u0);
	scanf("%f", &s_temp.u0);

	printf(" permittivity in ambient (F/m) : (current val.) %g -> (new val.) ", s_temp.e0);
	scanf("%f", &s_temp.e0);

	printf("\n\n you input the values as follows -> %g, %g, %g\n\n", s_temp.c0, s_temp.u0, s_temp.e0);
	
	return s_temp;
}


// #1-2 - unfinished
// #1-3 - working


SETTINGS scale_wavelength(SETTINGS s_temp) // #1-4
{

	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<SIMULATION SETTINGS (SCALEw unit>\n\n");

	printf("\n wave scale (m) : (current val.) %g -> (new val.) ", s_temp.scalew);
	scanf("%f", &s_temp.scalew);

	printf("\n\n");

	printf("\n wavelength range (SCALEw) from : (current val.) %g -> (new val.) ", s_temp.wv_range_1);
	scanf("%f", &s_temp.wv_range_1);

	printf(" wavelength range (SCALEw) to : (current val.) %g -> (new val.) ", s_temp.wv_range_2);
	scanf("%f", &s_temp.wv_range_2);

	printf(" wavelength interval (SCALEw) : (current val.) %g -> (new val.) ", s_temp.wv_interval);
	scanf("%f", &s_temp.wv_interval);

	printf("\n");
	
	printf(" primary wavelength (SCALEw) : (current val.) %g -> (new val.) ", s_temp.wv_1);
	scanf("%f", &s_temp.wv_1);

	printf(" secondary wavelength (SCALEw) : (current val.) %g -> (new val.) ", s_temp.wv_2);
	scanf("%f", &s_temp.wv_2);

	printf(" tertiary wavelength (SCALEw) : (current val.) %g -> (new val.) ", s_temp.wv_3);
	scanf("%f", &s_temp.wv_3);

	printf("\n\n you input the values as follows -> %g, %g, %g, %g, %g, %g, %g\n\n", s_temp.scalew, s_temp.wv_range_1, s_temp.wv_range_2, s_temp.wv_interval, s_temp.wv_1, s_temp.wv_2, s_temp.wv_3);

	return s_temp;
}

