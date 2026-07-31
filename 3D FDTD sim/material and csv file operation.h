#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"

#define MAX_material_number 20
#define LENGTH_value 20
#define Pi 3.141592
#define E1 1
#define E2 2
#define U1 3
#define U2 4
#define Epsilon 1
#define Sigma 2
#define Mu 3
#define Sigma_m 4

typedef struct mateiral_list
{
	char n_mat;
	char filename[LENGTH_filename];
	TUPLE_2_FF range;
	char comment[100];

} MATERIAL_LIST;

// print information of registered materials
void print_material_info(void);

// exchange column of .csv file
void csv_column_exchanger(FILE *f, char column_1, char column_2);

// find minimum value and maximum vulue and return them (tester = 0 no error, tester = EOF error occured)
TUPLE_2_FFE csv_value_range(FILE *f, char column_number);

// find the nearest smaller value and the nearest greater value of picked value
TUPLE_2_FFE csv_nearest_value(FILE *f, char column_number, float picked_value);

// csv column reader into array variable column
void csv_column_read(float *column, FILE *f, char column_number);

// find the nearest smaller value and the nearest greater value of picked value from array
TUPLE_4_IFIF nearest_value_from_arr(float *column, float picked_value, int number_of_array);

// csv seek (active FILE pointer moving)
char csv_seek(FILE *f, int offset_row, int offset_column, char position);

// rearrange active pointer cursor in front of comma (,) for csv file
void rearrange_cursor_csv(FILE *f);

// csv float type value loader
float csv_value(FILE *f);

// total number of columns for csv
int csv_total_column(FILE *f);

// total number of cells (total row * total column) for csv
int csv_total_length(FILE *f);

// position calculation in csv format (first data = 1, ... , last data = total length)
int csv_tell(FILE *f);

// re-define fast-accessible material constant in terms of wavelength interval in simulatioin
void redef_mater_const(SETTINGS s_temp, const char *mat_set_filename, const char *redef_mat_filename);

// wavelength load from mat value array
int wavelength_number_loader(const float *m_reader, int n_sampling_mat_data, float wavelength);

// material constant loader, epsilon_mu_code options : 1 for "e1 or e", 2 for "e2 or sigma", 3 for "u1 or u", 4 for "u2 or sigma_m", material number : n_mat, wavelength number is defined by wavelength_number_loader() function
float mat_const_loader(float *m_reader, int n_sampling_mat_data, char n_mat, int wavelength_number, char epsilon_mu_code);
