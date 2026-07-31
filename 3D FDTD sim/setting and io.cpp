#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

SETTINGS initialize_settings(void) // IS unit
{
	SETTINGS s_temp;

	s_temp.c0 = 299792458.0f; // m/s (float)
	s_temp.u0 = 1.2566e-6f; // N/A^2 (float)
	s_temp.e0 = 8.8542e-12f; // F/m (float)

	s_temp.scalew = 1e-9f; // = nm (SCALEw = scale in terms of wavelength) (float)
	s_temp.wv_range_1 = 380; // unit by SCALEw value (float)
	s_temp.wv_range_2 = 780; // unit by SCALEw value (float)
	s_temp.wv_interval = 10; // unit by SCALEw value (float)
	s_temp.wv_1 = 450; // unit by SCALEw value (float)
	s_temp.wv_2 = 550; // unit by SCALEw value (float)
	s_temp.wv_3 = 650; // unit by SCALEw value (float)

	s_temp.scales = 1e-9f; // = nm (SCALEs = scale in terms of structure) (float)
	s_temp.f_size_1 = { 0,0,0 }; // unit by SCALEs value (float)
	s_temp.f_size_2 = { 2000,2000,2000 }; // unit by SCALEs value (float)

	s_temp.grid_setting.g_type = 1; // 1 (uniform grid setting) (char)
	s_temp.grid_setting.a = 40; // dx for uniform grid setting (float)
	s_temp.grid_setting.b = 40; // dy for uniform grid setting (float)
	s_temp.grid_setting.c = 40; // dz for uniform grid setting (float)

	s_temp.source_type = 1; // source type - hard source (char)

	s_temp.internal_sc_range_1 = { 25,25,25 }; // unit by index value (float)
	s_temp.internal_sc_range_2 = { 25,25,25 }; // unit by index value -> point source (float)

	s_temp.inter_wave_polarization = 1; // Ex wave

	s_temp.TF_range_1 = { 17,17,17 }; // unit by index value (float)
	s_temp.TF_range_2 = { 34,34,34 }; // unit by index value (float)
	s_temp.SF_range_1 = { 2,2,2 }; // unit by index value (float)
	s_temp.SF_range_2 = { 50,50,50 }; // unit by index value (float)
	s_temp.TF_SF_i_wave_polarization = 1; // Ex wave
	s_temp.TF_SF_i_wave_propa_direction = 1; // +x direction

	s_temp.sample_method = 1; // simulation of E-field after total time steps (char)
	s_temp.t_steps = 50; // one step = interval by CFL condition (int)
	s_temp.sampling_plane_1 = { 25,2,2 }; // sampling index range1 (float)
	s_temp.sampling_plane_2 = { 25,50,50 }; // sampling index range2 (float)

	return s_temp;

}

SETTINGS setting_loader(void) // setting loader can load settings from setting file settings.dat
{
	FILE *f;
	SETTINGS s_temp;

	if ((f = fopen(SETTINGS_FILE, "rb+")) == NULL)
	{
		perror("\nThere is no setting.dat file\n");
		printf("\nGenerating setting file...\n");

		if ((f = fopen(SETTINGS_FILE, "wb")) == NULL) // generating new setting file
		{
			perror("\nfailure to construct setting.dat file");
			printf("\nPlease check disk or other problems\n");

			s_temp = {};
			return s_temp;
		}

		s_temp = initialize_settings(); // initialize setting structure

		fwrite(&s_temp, sizeof(SETTINGS), 1, f);

		fflush(stdin);

		fclose(f);

		return s_temp;

	}

	fread(&s_temp, sizeof(SETTINGS), 1, f);

	fclose(f);

	return s_temp;

}

void setting_saver(SETTINGS s_temp) // setting saver can save settings in setting file settings.dat
{
	FILE *f;
	if ((f = fopen(SETTINGS_FILE, "wb")) == NULL)
	{
		perror("\nSETTINGS FILE could not be constructed or replaced\n");
		return; // quit function
	}

	fwrite(&s_temp, sizeof(SETTINGS), 1, f);

	fclose(f);
}

void print_setting_struct(SETTINGS s_temp) // print out values in setting structure
{
	printf("\n\n------------------<CURRENT SETTINGS>------------------\n");

	printf("\n speed of light in ambient (m/s) : %g\n", s_temp.c0);
	printf(" magnetic constant in ambient (N/A^2) : %g\n", s_temp.u0);
	printf(" electric constant in ambient (F/m) : %g\n", s_temp.e0);

	printf("\n wave scale (m) : %g\n", s_temp.scalew);

	printf("\n wavelength range (SCALEw) from : %g\n", s_temp.wv_range_1);
	printf(" wavelength range (SCALEw) to : %g\n", s_temp.wv_range_2);
	printf(" wavelength interval (SCALEw) : %g\n", s_temp.wv_interval);

	printf("\n primary wavelength (SCALEw) : %g\n", s_temp.wv_1);
	printf(" secondary wavelength (SCALEw) : %g\n", s_temp.wv_2);
	printf(" tertiary wavelength (SCALEw) : %g\n", s_temp.wv_3);

	printf("\n structure scale (m) : %g\n", s_temp.scales);

	printf("\n field size (SCALEs) from : (%g, %g, %g)\n", s_temp.f_size_1.x, s_temp.f_size_1.y, s_temp.f_size_1.z);
	printf(" field size (SCALEs) to : (%g, %g, %g)\n", s_temp.f_size_2.x, s_temp.f_size_2.y, s_temp.f_size_2.z);

	printf("\n grid type : %d\n", s_temp.grid_setting.g_type);
	printf(" grid parameter : a = %g, b = %g, c = %g\n", s_temp.grid_setting.a, s_temp.grid_setting.b, s_temp.grid_setting.c);

	printf("\n source type : %d\n", s_temp.source_type);

	printf(" internal source range (index) from : (%g, %g, %g)\n", s_temp.internal_sc_range_1.i, s_temp.internal_sc_range_1.j, s_temp.internal_sc_range_1.k);
	printf(" internal source range (index) to : (%g, %g, %g)\n", s_temp.internal_sc_range_2.i, s_temp.internal_sc_range_2.j, s_temp.internal_sc_range_2.k);
	printf(" internal wave polarization type (SCALEs) to : %d\n", s_temp.inter_wave_polarization);
	
	printf("\n total field range (index) from : (%g, %g, %g)\n", s_temp.TF_range_1.i, s_temp.TF_range_1.j, s_temp.TF_range_1.k);
	printf(" total field range (index) to :  (%g, %g, %g)\n", s_temp.TF_range_2.i, s_temp.TF_range_2.j, s_temp.TF_range_2.k);
	printf(" scattering field range (index) from :  (%g, %g, %g)\n", s_temp.SF_range_1.i, s_temp.SF_range_1.j, s_temp.SF_range_1.k);
	printf(" scattering field range (index) to :  (%g, %g, %g)\n", s_temp.SF_range_2.i, s_temp.SF_range_2.j, s_temp.SF_range_2.k);
	printf(" TF/SF incident wave setting : polar. type = %d, propa. type = %d\n", s_temp.TF_SF_i_wave_polarization, s_temp.TF_SF_i_wave_propa_direction);

	printf("\n sampling method : %d\n", s_temp.sample_method);
	printf(" total time steps : %d\n", s_temp.t_steps);

	printf("\n Sampling Plane (index) from :  (%g, %g, %g)\n", s_temp.sampling_plane_1.i, s_temp.sampling_plane_1.j, s_temp.sampling_plane_1.k);
	printf(" Sampling Plane (index) to :  (%g, %g, %g)\n", s_temp.sampling_plane_2.i, s_temp.sampling_plane_2.j, s_temp.sampling_plane_2.k);

	printf("\n------------------------------------------------------\n\n");
}


LAYER_SETTINGS layer_loader(char layer_number)
{
	FILE *f;
	LAYER_SETTINGS l_temp = {};

	f = fopen(LAYER_SETTING_FILE, "rb");

	if (f == NULL)
	{
		perror("fail to read layer file.");
		return l_temp;
	}

	fseek(f, sizeof(LAYER_SETTINGS)*(layer_number - 1), SEEK_SET);
	fread(&l_temp, sizeof(LAYER_SETTINGS), 1, f);
	
	fclose(f);

	return l_temp;
}

int count_layers(void)
{
	int n_layers;
	FILE *f;
	f = fopen(LAYER_SETTING_FILE, "rb");

	// count total number of layers
	fseek(f, 0, SEEK_END);
	n_layers = ftell(f) / sizeof(LAYER_SETTINGS);

	fclose(f);

	return n_layers;
}



void print_layer_info(void)
{
	FILE *f;
	LAYER_SETTINGS l_temp = {};
	int i;
	printf("\n\n------------------<CURRENT LAYERS>------------------\n");

	f = fopen(LAYER_SETTING_FILE, "rb");

	if (f == NULL) {
		perror("\nThere is no layer information\n\n");
		printf("\n------------------------------------------------------\n\n");
		return;
	}

	// file size defining
	fseek(f, 0, SEEK_END);
	i = ftell(f) / sizeof(LAYER_SETTINGS);

	// if there is no layer in the file, quit the function
	if (ftell(f) == 0) {
		perror("\nThere is no layer information\n\n");
		printf("\n------------------------------------------------------\n\n");
		return;
	}


	// print reverse order of layers

	fseek(f, -sizeof(LAYER_SETTINGS), SEEK_END);
	fread(&l_temp, sizeof(LAYER_SETTINGS), 1, f);
	fseek(f, -sizeof(LAYER_SETTINGS), SEEK_CUR);
	printf("layer%02d: SHAPE%d TYPE%d, MATERIAL%d OFFSET(%g,%g,%g), MEMO=%s",
		i, l_temp.o_type, l_temp.f_type, l_temp.mat, l_temp.offset.x, l_temp.offset.y, l_temp.offset.z, l_temp.memo);
	printf("\n");

	printf("         BASIC(%g,%g,%g) EX1(%g,%g) EX2(%g,%g) EX3(%g,%g) EX4(%g,%g) EX5(%g,%g) EX6(%g,%g)",
		l_temp.a, l_temp.b, l_temp.c,
		l_temp.prty[0][0], l_temp.prty[0][1], l_temp.prty[1][0], l_temp.prty[1][1], l_temp.prty[2][0], l_temp.prty[2][1],
		l_temp.prty[3][0], l_temp.prty[3][1], l_temp.prty[4][0], l_temp.prty[4][1], l_temp.prty[5][0], l_temp.prty[5][1]);

	printf("\n");


	while (ftell(f)) // if you reach the start point of file, you can escape
	{
		fseek(f, -sizeof(LAYER_SETTINGS), SEEK_CUR);
		fread(&l_temp, sizeof(LAYER_SETTINGS), 1, f);
		fseek(f, -sizeof(LAYER_SETTINGS), SEEK_CUR);
		printf("layer%02d: SHAPE%d TYPE%d, OFFSET(%g,%g,%g), MEMO=%s",
			--i, l_temp.o_type, l_temp.f_type, l_temp.offset.x, l_temp.offset.y, l_temp.offset.z, l_temp.memo);
		printf("\n");

		printf("         BASIC(%g,%g,%g) EX1(%g,%g) EX2(%g,%g) EX3(%g,%g) EX4(%g,%g) EX5(%g,%g) EX6(%g,%g)",
			l_temp.a, l_temp.b, l_temp.c,
			l_temp.prty[0][0], l_temp.prty[0][1], l_temp.prty[1][0], l_temp.prty[1][1], l_temp.prty[2][0], l_temp.prty[2][1],
			l_temp.prty[3][0], l_temp.prty[3][1], l_temp.prty[4][0], l_temp.prty[4][1], l_temp.prty[5][0], l_temp.prty[5][1]);

		printf("\n");
	}

	
	fclose(f);
	printf("\n------------------------------------------------------\n\n");
	return;
}



void print_source_type(void) // print out option for source type
{
	printf("\n\n------------------<SOURCE TYPE>------------------\n");

	printf("\n 1. Internal light source\n");
	printf(" 2. Total Field/ Scattering Field\n");

	printf("\n-------------------------------------------------\n\n");
}



void print_sampling_method(void) // print out option for sampling methods
{
	printf("\n\n------------------<DATA SAMPLING METHODS>------------------\n");

	printf("\n 1. E-field after total time steps\n");
	printf(" 2. time-resolved E-field variation on Sampling Plane\n");
	printf(" 3. ... \n");

	printf("\n-----------------------------------------------------------\n\n");
}


FILE *fopen_directory(const char directory[], const char file[],const char mode[])
{
	FILE *f;
	int d_length;
	int f_length;
	char ch;
	int i; // loop counter
	char material_directory_and_file[100];

	// calculate directory string length
	for (i = 0; (ch = directory[i]) != '\0'; i++);
	d_length = i + 1;
	// calculate filename string length
	for (i = 0; (ch = file[i]) != '\0'; i++);
	f_length = i + 1;
	
	//directory string variable set
	for (i = 0; i <= d_length - 2; i++)
	{
		material_directory_and_file[i] = directory[i];
	}
	material_directory_and_file[i] = '\\';
	material_directory_and_file[i + 1] = '\0';

	//test existance of file, and perform automatic range setting
	for (i = 0; i <= f_length; i++)
	{
		material_directory_and_file[i + d_length] = file[i];
	}

	return f = fopen(material_directory_and_file, mode);

}
