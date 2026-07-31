#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "material and csv file operation.h"

// function for csv file registration into material struct
SETTINGS csv_file_registration(SETTINGS s_temp)
{
	MATERIAL_LIST m_temp = { 0, };
	int i; // loop counter
	FILE *f;
	printf("Please input the material information.\n\n");

	// test the existance of material file
	f = fopen("material_settings.dat", "rb");
	if (f == NULL)
	{
		perror("");
		printf("\nmaking new material file\n");

		// make the file if there is no material file
		f = fopen("material_settings.dat", "wb");
		if (f == NULL)
		{
			perror("failure to write\n");
			system("pause");
			return s_temp;
		}

		for (i = 0; i <= MAX_material_number; i++)
		{
			m_temp.n_mat = i;
			fwrite(&m_temp, sizeof(MATERIAL_LIST), 1, f);// file size setting
		}
		fclose(f);

	}

	print_material_info();

	// input the information of file and so on
	mkdir(DERECTORY_materials); // make materials directory
	printf("\nBefore register the material file, please check the material .csv file is in the directory .\\materials\\\n");
	printf("Please press enter key, if you are ready.\n");
	system("pause");

	// material number set
	printf("\n- material number? ");
	scanf("%d", &m_temp.n_mat);

	if (m_temp.n_mat == 0)
	{
		printf("\nMaterial number 0 is for ambient.\nYou cannot use number 0 for any dielectric structure.\nPlease note that.\n");
	}

	if (!(0 <= m_temp.n_mat && m_temp.n_mat <= 20))
	{
		printf("\nMaterial number can be set from 0 to 20.\n");
		return s_temp; // quit
	}

	//filename set
	printf("\n- material filename? ");
	scanf("%s", m_temp.filename);

	f = fopen_directory(DERECTORY_materials, m_temp.filename, "r");

	if (f == NULL)
	{
		perror("failure to search material .csv file.");
		system("pause");
		return s_temp;
	}

	m_temp.range = csv_value_range(f, column_for_xaxis).data;

	printf("\n The range of file %s (column %d) is from %g to %g.\n", m_temp.filename, column_for_xaxis, m_temp.range.x1, m_temp.range.x2);
	
	fclose(f);

	//comment set
	printf("\n- any comments for the material? ");
	scanf("%s", m_temp.comment);
	
	//register the information in the material_settings.dat file
	f = fopen("material_settings.dat", "r+b");
	if (f == NULL)
	{
		perror("something is wrong.");
		system("pause");
		return s_temp;
	}
	fseek(f, sizeof(MATERIAL_LIST)*m_temp.n_mat, SEEK_SET); // because mat. number starts from 0
	fwrite(&m_temp, sizeof(MATERIAL_LIST), 1, f);


	fclose(f);
	return s_temp;
}

// function for e12 file registration into material struct
SETTINGS file_transform_2csv(SETTINGS s_temp)
{
	printf("Now working...\n");
	return s_temp;
}

// delete one registered material
void delete_one_mat(void)
{
	FILE *f;
	int n_mat;
	MATERIAL_LIST deleter = {0,};

	printf("Please input the number which you want to delete : ");
	scanf("%d", &n_mat);

	printf("%d", n_mat);
	
	deleter.n_mat = n_mat;

	f = fopen(MATERIAL_SETTING, "r+b");
	if (f == NULL)
	{
		perror("Cannot open material setting file");
		return;
	}

	fseek(f, sizeof(MATERIAL_LIST)*n_mat, SEEK_SET);

	fwrite(&deleter, sizeof(MATERIAL_LIST), 1, f);

	fclose(f);

	return;


}