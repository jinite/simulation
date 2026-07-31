#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "grid operation.h"

// proto type function of each feature of data processing


SETTINGS grid_field_settings(SETTINGS s_temp)
{
	printf("Please input the information below for simulation.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<UNIFORM GRID FIELD SETTINGS (SCALEs)>\n\n");

	printf("grid type : 1=uniform grid, 2=selective grid (not yet prepared), 3=branched grid (not yet prepared), 4=...\n");

	printf("\n grid type : (current val.) %d -> (new val.) ", s_temp.grid_setting.g_type);
	scanf("%d", &s_temp.grid_setting.g_type);

	printf("\n\n");

	printf("\n grid parameter a (SCALEs) from : (current val.) %g -> (new val.) ", s_temp.grid_setting.a);
	scanf("%f", &s_temp.grid_setting.a);

	printf("\n grid parameter a (SCALEs) from : (current val.) %g -> (new val.) ", s_temp.grid_setting.b);
	scanf("%f", &s_temp.grid_setting.b);

	printf("\n grid parameter a (SCALEs) from : (current val.) %g -> (new val.) ", s_temp.grid_setting.c);
	scanf("%f", &s_temp.grid_setting.c);

	printf("\n\n you input the values as follows -> %d, %g, %g, %g \n\n", s_temp.grid_setting.g_type, s_temp.grid_setting.a, s_temp.grid_setting.b, s_temp.grid_setting.c);

	return s_temp;
}




SETTINGS make_grid(SETTINGS s_temp)
{

	switch (s_temp.grid_setting.g_type)
	{
	case 1:
		printf("making the UNIFORM GRID as your settings");
		grid_maker_uniform(s_temp);
		break;
	case 2:
		printf("making the SELECTIVE GRID as your settings");
		break;
	case 3:
		printf("making the BRANCHED GRID as your settings");
		break;
	default:
		printf("Coud not define grid type.\n");
		printf("Please set grid type properly\n");
	}

	return s_temp;
}
