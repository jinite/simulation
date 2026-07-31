#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "material and csv file operation.h"

// proto type function of each feature of data processing


SETTINGS add_one_layer(SETTINGS s_temp) // #1-3-2-1
{
	FILE *f;
	LAYER_SETTINGS l_temp;

	printf("Please input the layer information.\n\n");
	printf("Number template : 3.4589E-3 (Input length < 11 Bytes)\n\n\n");

	printf("<LAYER MAKER (SI unit)>\n\n");

	print_material_info();

	printf("\n - OBJECT TYPE");
	printf("\n 0=ambient 1=ellipsoid 2=elliptic cylinder 3=faceted cylinder 4=ractangular parallelepiped");
	printf("\n input object type : ");
	scanf("%d", &l_temp.o_type);
	printf("\n");

	printf("\n - FIGURE TYPE");
	printf("\n 0=negative figure 1=positive figure");
	printf("\n input figure type : ");
	scanf("%d", &l_temp.f_type);
	printf("\n");

	printf("\n - MATERIAL NUMBER\n");
	
	printf("\n input material_number : ");
	scanf("%d", &l_temp.mat);
	printf("\n");

	printf("\n - OBJECT PROPERTIES");
	printf("\n a = ");
	scanf("%f", &l_temp.a);
	printf("\n b = ");
	scanf("%f", &l_temp.b);
	printf("\n c = ");
	scanf("%f", &l_temp.c);

	printf("\n - ADDITIONAL PROPERTIES");
	printf("\n prty[0][0] = ");
	scanf("%f", &l_temp.prty[0][0]);
	printf("\n prty[0][1] = ");
	scanf("%f", &l_temp.prty[0][1]);

	printf("\n prty[1][0] = ");
	scanf("%f", &l_temp.prty[1][0]);
	printf("\n prty[1][1] = ");
	scanf("%f", &l_temp.prty[1][1]);

	printf("\n prty[2][0] = ");
	scanf("%f", &l_temp.prty[2][0]);
	printf("\n prty[2][1] = ");
	scanf("%f", &l_temp.prty[2][1]);

	printf("\n prty[3][0] = ");
	scanf("%f", &l_temp.prty[3][0]);
	printf("\n prty[3][1] = ");
	scanf("%f", &l_temp.prty[3][1]);

	printf("\n prty[4][0] = ");
	scanf("%f", &l_temp.prty[4][0]);
	printf("\n prty[4][1] = ");
	scanf("%f", &l_temp.prty[4][1]);

	printf("\n prty[5][0] = ");
	scanf("%f", &l_temp.prty[5][0]);
	printf("\n prty[5][1] = ");
	scanf("%f", &l_temp.prty[5][1]);

	printf("\n - OFFSET");
	printf("\n offset x = ");
	scanf("%f", &l_temp.offset.x);
	printf("\n offset y = ");
	scanf("%f", &l_temp.offset.y);
	printf("\n offset z = ");
	scanf("%f", &l_temp.offset.z);

	printf("\n - MEMO");
	printf("\n memo (UNDER 30 BYTES) = ");
	scanf_s("%s", l_temp.memo,30);


	f = fopen("layer_settings.dat", "ab+");

	if (f == NULL) {
		perror("file access fail");
	}

	fwrite(&l_temp, sizeof(LAYER_SETTINGS), 1, f);

	fclose(f);


	return s_temp;
}

SETTINGS layer_macro(SETTINGS s_temp) // #1-3-2-2 pending module. For now, this module is not necessary
{
	return s_temp;
}


SETTINGS exchange_positions(SETTINGS s_temp) // #1-3-2-3
{
	FILE *f;
	LAYER_SETTINGS l_temp_a;
	LAYER_SETTINGS l_temp_b;
	int a;
	int b;
	int total_layer;

	print_layer_info();

	f = fopen("layer_settings.dat", "rb+");

	if (f == NULL)
	{
		perror("There is no layer information");
		return s_temp;
	}

	// find total layer number from file
	fseek(f, 0, SEEK_END);
	total_layer = ftell(f) / sizeof(LAYER_SETTINGS);

	// if there is only one layer, return.
	if (total_layer == 1)
	{
		printf("There is only one layer. You cannot exchange.");
		return s_temp;
	}
	
	printf("This is exchanging module. Please input two layer numbers to exchange.\n");
	printf("The 1st layer number to exchange = ");
	scanf("%d", &a);
	printf("The 2nd layer number to exchange = ");
	scanf("%d", &b);

	// if the numbers input exceed total number of layers from file, return.
	if (total_layer < a || total_layer < b)
	{
		printf("The number of layers is only %d. However, you input %d and %d.", total_layer, a, b);
		return s_temp;
	}

	// data exchange
	fseek(f, sizeof(LAYER_SETTINGS) * (a - 1), SEEK_SET);
	fread(&l_temp_a, sizeof(LAYER_SETTINGS), 1, f);

	fseek(f, sizeof(LAYER_SETTINGS) * (b - 1), SEEK_SET);
	fread(&l_temp_b, sizeof(LAYER_SETTINGS), 1, f);

	fseek(f, sizeof(LAYER_SETTINGS) * (b - 1), SEEK_SET);
	fwrite(&l_temp_a, sizeof(LAYER_SETTINGS), 1, f);

	fseek(f, sizeof(LAYER_SETTINGS) * (a - 1), SEEK_SET);
	fwrite(&l_temp_b, sizeof(LAYER_SETTINGS), 1, f);

	fclose(f);
	return s_temp;
}


SETTINGS delete_one_layer(SETTINGS s_temp) // #1-3-2-4
{
	FILE *f_in, *f_out;
	LAYER_SETTINGS copy_layer;
	int layer_del, num_layer, i;

	f_in = fopen("layer_settings.dat", "rb");
	f_out = fopen("layer_settings(temp).dat", "wb");
	if (f_in == NULL)
	{
		perror("No such file");
		return s_temp;
	}
	if (f_out == NULL)
	{
		perror("fail to write temp file");
		return s_temp;
	}

	print_layer_info();
	num_layer = count_layers();

	printf("\nPlease input the layer number you want to delete : ");
	scanf("%d",&layer_del);
	
	for (i = 1; i <= num_layer; i++)
	{
		fread(&copy_layer, sizeof(LAYER_SETTINGS), 1, f_in);
		if (layer_del == i) continue;
		fwrite(&copy_layer, sizeof(LAYER_SETTINGS), 1, f_out);
	}

	fclose(f_in);
	fclose(f_out);

	if (remove("layer_settings.dat") != 0)
	{
		perror("file removing failed");
		return s_temp;
	}

	if (rename("layer_settings(temp).dat", "layer_settings.dat") != 0)
	{
		perror("file renaming failed");
		return s_temp;
	}

	return s_temp;
}

