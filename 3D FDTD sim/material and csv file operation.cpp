#pragma once


#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "material and csv file operation.h"

void print_material_info(void)
{
	FILE *f;
	MATERIAL_LIST m_temp;
	int i; //loop counter

	printf("\n-----------------Material information------------------------\n");
	f = fopen("material_settings.dat", "r");
	if (f == NULL)
	{
		perror("There is no material file");
		printf("\n------------------------------------------------------------\n");
		return;
	}
	printf("\nmat.#  filename\n");

	for (i = 0; i <= MAX_material_number; i++)
	{
		fread(&m_temp, sizeof(MATERIAL_LIST), 1, f);
		printf("%02d,  %s, range = %g ~ %g, comments = %s\n", m_temp.n_mat, m_temp.filename, m_temp.range.x1, m_temp.range.x2, m_temp.comment);
	}
	printf("\n------------------------------------------------------------\n");
	fclose(f);
	return;
}

// exchange column of .csv file
void csv_column_exchanger(FILE *f, char column_1, char column_2)
{

	return;
}

// find minimum value and maximum vulue and return them (tester = 0 no error, tester = EOF error occured)
TUPLE_2_FFE csv_value_range(FILE *f, char column_number)
{
	TUPLE_2_FFE temp = {};
	int original_position_Byte; // save original position in Byte
	int total_row;
	int i; // row offset counter
	float value; // variable to reduce calculation time

	// column error checker
	if (column_number > csv_total_column(f) || column_number < 1)
	{
		temp.tester = EOF;
		return temp;
	}

	original_position_Byte = ftell(f);
	total_row = csv_total_length(f) / csv_total_column(f);


	csv_seek(f, 0, column_number - 1, SEEK_SET); // set position to the first data at the corresponding column

	// value initialization
	temp.data.x1 = csv_value(f);
	temp.data.x2 = csv_value(f);

	// value comparison
	for (i = 0; i <= (total_row - 1); i++)
	{
		value = csv_value(f);
		if (value <= temp.data.x1) temp.data.x1 = value;
		if (value >= temp.data.x2) temp.data.x2 = value;
		
		csv_seek(f, 1, 0, SEEK_CUR); // move csv cursor to the next row
	}

	fseek(f, original_position_Byte, SEEK_SET); // recover position
	return temp;
}

// find the nearest smaller value and the nearest greater value of picked value from specific column in file
TUPLE_2_FFE csv_nearest_value(FILE *f, char column_number, float picked_value)
{
	TUPLE_2_FFE temp = {};
	int original_position_Byte; // save original position in Byte
	int total_row;
	int i; // row offset counter
	float value; // variable to reduce calculation time

	// column error checker
	if (column_number > csv_total_column(f) || column_number < 1)
	{
		temp.tester = EOF;
		return temp;
	}

	original_position_Byte = ftell(f);
	total_row = csv_total_length(f) / csv_total_column(f);

	csv_seek(f, 0, column_number - 1, SEEK_SET); // set position to the first data at the corresponding column

	// value initialization
	temp.data.x1 = csv_value(f);
	temp.data.x2 = csv_value(f);

	// value comparison
	for (i = 0; i <= (total_row - 1); i++)
	{
		value = csv_value(f);
		if ((value <= picked_value) && (fabs(picked_value - value) <= fabs(picked_value - temp.data.x1))) temp.data.x1 = value;
		else if ((fabs(picked_value - value) <= fabs(picked_value - temp.data.x2))) temp.data.x2 = value;

		csv_seek(f, 1, 0, SEEK_CUR); // move csv cursor to the next row
	}

	fseek(f, original_position_Byte, SEEK_SET); // recover position
	return temp;
}


// csv column reader into array variable column
void csv_column_read(float *column, FILE *f, char column_number)
{
	int original_position_Byte; // save original position in Byte
	int total_row;
	int i; // row offset counter

	// column error checker
	if (column_number > csv_total_column(f) || column_number < 1)
	{
		perror("failure to column read");
		return;
	}

	original_position_Byte = ftell(f);
	total_row = csv_total_length(f) / csv_total_column(f);

	csv_seek(f, 0, column_number - 1, SEEK_SET); // set position to the first data at the corresponding column


	for (i = 0; i <= (total_row - 1); i++)
	{
		column[i] = csv_value(f);
		csv_seek(f, 1, 0, SEEK_CUR); // move csv cursor to the next row
	}

	fseek(f, original_position_Byte, SEEK_SET); // recover position
	return;
}

// find the nearest smaller value and the nearest greater value of picked value from array
TUPLE_4_IFIF nearest_value_from_arr(float *column, float picked_value, int number_of_array)
{
	TUPLE_4_IFIF temp = {};
	int i;
	float value;


	// value initialization
	temp.f1 = column[0];
	temp.f2 = column[0];

	// value comparison
	for (i = 0; i <= (number_of_array - 1); i++)
	{
		value = column[i];
		if ((value <= picked_value) && (fabs(picked_value - value) <= fabs(picked_value - temp.f1)))
		{
			temp.f1 = value;
			temp.i1 = i;
		}
		else if ((fabs(picked_value - value) <= fabs(picked_value - temp.f2)))
		{
			temp.f2 = value;
			temp.i2 = i;
		}
			

	}

	return temp;
}




// csv seek (active FILE pointer moving)
char csv_seek(FILE *f, int offset_row, int offset_column, char position)
{
	int original_position_Byte; // save original position in Byte
	int original_position_csv; // save current position in csv format
	int current_position_csv; // current position in csv format
	int total_column; // save total column in csv format
	int total_length; // save total length (total row * total column) in csv format
	int offset_position; // save offset position in csv format;
	char ch; // character saver

	original_position_Byte = ftell(f);

	original_position_csv = csv_tell(f); // figure out original position	
	total_column = csv_total_column(f); // figure out total coulmn
	total_length = csv_total_length(f); // figure out total length
							 
	switch (position) // initialization of active pointer
	{
	case SEEK_SET:
		fseek(f, 0, SEEK_SET);
		current_position_csv = 1;
		break;

	case SEEK_CUR:
		fseek(f, original_position_Byte, SEEK_SET);
		current_position_csv = original_position_csv;
		break;

	case SEEK_END:
		fseek(f, 0, SEEK_END);
		fseek(f, -2, SEEK_CUR); // modification for Microsoft Excel

								
		rearrange_cursor_csv(f); // rearrange active pointer cursor in front of comma (,)



		current_position_csv = total_length;
		break;

	default:
		break;
	}

	// offset position from start of file
	offset_position = current_position_csv + (offset_row*total_column + offset_column);


	// verify error by offset limit
	if (offset_position < 0 || offset_position > total_length)
	{
		fseek(f, original_position_Byte, SEEK_SET);
		return EOF; // error
	}

	// moving the active pointer
	while (1)
	{
		if (current_position_csv < offset_position) // + direction
		{
			ch = fgetc(f);
			if (ch == ',' || ch == '\n')
			{
				current_position_csv++;
			}
		}
		if (current_position_csv > offset_position) // - direction
		{
			ch = fgetc(f);
			if (ch == ',' || ch == '\n')
			{
				current_position_csv--;
			}
			if (ch == '\n') // enter key is 2 Byte. Therefore this need extra pointer movement
			{
				fseek(f, -1, SEEK_CUR);
			}
			fseek(f, -1, SEEK_CUR); // To prevent fseek function canceled when pointer encountered start of file, I separated this with two.
			if (current_position_csv == offset_position)
			{
				break;
			}
			if (fseek(f, -1, SEEK_CUR) == EOF)
			{
				break;
			}
		}
		if (current_position_csv == offset_position) // current_position == offset_position
		{
			break;
		}

	}

	
	rearrange_cursor_csv(f); // rearrange active pointer cursor in front of comma (,)


	return 0; // no problem
}

// rearrange active pointer cursor in front of comma (,) for csv file
void rearrange_cursor_csv(FILE *f)
{
	char ch;

	if (fseek(f, -1, SEEK_CUR) != EOF)
	{
		while ((ch = fgetc(f)) != ',')
		{
			if (ch == '\n')
			{
				break;
			}

			fseek(f, -1, SEEK_CUR);
			if ((ch = fseek(f, -1, SEEK_CUR)) == EOF)
			{
				break;
			}
		}
	}

}

// csv float type value loader in the corresponding cell
float csv_value(FILE *f)
{
	char arr[LENGTH_value] = {};
	int i;
	int position;
	position = ftell(f); // save current position of active pointer

	for (i = 0; (arr[i] = fgetc(f)) != ',' && arr[i] != '\n'; i++)
	{
		if (i == LENGTH_value - 1) break; // to prevent value overflow
	}
	arr[i] = '\0';
	fseek(f, position, SEEK_SET); // recover position

	return atof(arr);

}


// total number of columns for csv
int csv_total_column(FILE *f)
{
	int original_position_Byte; // save original position in Byte
	int total_column; // save total column in csv format
	char ch; // character saver

	original_position_Byte = ftell(f);

	// figure out total coulmn
	fseek(f, 0, SEEK_SET);

	total_column = 1;
	while ((ch = fgetc(f)) != '\n')
	{
		if (ch == ',')
		{
			total_column++;
		}
	}

	fseek(f, original_position_Byte, SEEK_SET);

	return total_column;
}

// total number of cells (total row * total column) for csv
int csv_total_length(FILE *f)
{
	int original_position_Byte; // save original position in Byte
	int total_length; // save total length (total row * total column) in csv format
	char ch; // character saver


	original_position_Byte = ftell(f);

	// figure out total length
	fseek(f, 0, SEEK_SET);

	total_length = 1;
	while ((ch = fgetc(f)) != EOF)
	{
		if (ch == ',')
		{
			total_length++;
		}
		else if (ch == '\n')
		{
			total_length++;
		}
	}
	total_length--; // modification for Microsoft Excel

	fseek(f, original_position_Byte, SEEK_SET);

	return total_length;
}

// current position in csv format (first data = 1, ... , last data = total length)
int csv_tell(FILE *f)
{
	int original_position_Byte; // save original position in Byte
	int original_position_csv; // save current position in csv format
	char ch; // character saver

	original_position_Byte = ftell(f);

	// figure out original position				
	fseek(f, original_position_Byte, SEEK_SET);

	original_position_csv = 1;
	while ((ch = fgetc(f)) != EOF)
	{
		if (ch == ',')
		{
			original_position_csv++;
		}
		else if (ch == '\n')
		{
			original_position_csv++;
		}
	}
	original_position_csv = csv_total_length(f) - original_position_csv + 1;
	original_position_csv++; // modification for Microsoft Excel

	fseek(f, original_position_Byte, SEEK_SET);

	return original_position_csv;

}

// re-define fast-accessible material constant in terms of wavelength interval in simulatioin
void redef_mater_const(SETTINGS s_temp, const char *mat_set_filename, const char *redef_mat_filename)
{
	printf("\n-------------------------------------------------------------------------\n");
	printf("\n Material setting file name : %s\n", mat_set_filename);
	printf("\n Re-constructed material file name : %s\n", redef_mat_filename);
	printf("\n This function will re-construct material properties with linear fitting\n");

	FILE *f_in_list, *f_in_mat, *f_out; // f_in_list = material_list file, f_in_mat = material(.csv) file, f_out = reconstructed file
	int n_data; // the number of data
	float temp_data = 0; // temporary variable for file writing
	int i, j, k; // loop counter
	MATERIAL_LIST m_temp; // material list reader

	float data_column_1[LENGTH_DATA_COLUMN] = {}, data_column_2[LENGTH_DATA_COLUMN] = {};// column reader
	TUPLE_4_IFIF cal; // calculation variable
	
	f_in_list = fopen(mat_set_filename, "rb");
	if (f_in_list == NULL)
	{
		perror("Cannot read material setting file");
		printf("\nQuitting the re-construction process\n");
		return;
	}

	f_out = fopen(redef_mat_filename, "wb");
	if (f_out == NULL)
	{
		perror("Cannot generate material file");
		printf("\nQuitting the re-construction process\n");
		fclose(f_in_list); // to close file stream of material setting file
		return;
	}
	n_data = fabs(s_temp.wv_range_1 - s_temp.wv_range_2) / s_temp.wv_interval + 1; // 1 means final data or first data.
	printf("the number of data = %d\n", n_data);

	fwrite(&n_data, sizeof(int), 1, f_out);

	// input wavelength information (x-axis)
	for (i = 1; i <= n_data; i++)
	{
		if (s_temp.wv_range_1 <= s_temp.wv_range_2)
		{
			temp_data = s_temp.wv_range_1 + (i - 1) * s_temp.wv_interval;
			fwrite(&temp_data, sizeof(temp_data), 1, f_out);
			printf("picked wavelength : %f\n", temp_data);
		}
		else
		{
			temp_data = s_temp.wv_range_2 + (i - 1) * s_temp.wv_interval;
			fwrite(&temp_data, sizeof(temp_data), 1, f_out);
			printf("picked wavelength : %f\n", temp_data);
		}
	}

	print_material_info();
	// input electromagnetic property information (y-axis)
	for (i = 0; i <= MAX_material_number; i++) // i is material number counter
	{
		fread(&m_temp, sizeof(MATERIAL_LIST), 1, f_in_list);
		printf("material number = %d\n", m_temp.n_mat);
		printf("material file name = %s\n", m_temp.filename);

		// file open in the material directory
		f_in_mat = fopen_directory(DERECTORY_materials, m_temp.filename, "r");
		if (f_in_mat == NULL)
		{
			perror("Cannot open the material file");
			temp_data = 0;
			for (j = 1; j <= n_data * 4; j++)
			{
				fwrite(&temp_data, sizeof(float), 1, f_out);
			}
			continue; // if there is no such file, go to the next material after making space for dummy material
		}
		
		csv_column_read(data_column_1, f_in_mat, 1);
		printf("wavelength column loading finished from %d material\n", m_temp.n_mat);
		
		for (k = 2; k <= 5; k++) // k is column number here. (2 = e1, 3 = e2, 4 = u1, 5 = u2)
		{
			csv_column_read(data_column_2, f_in_mat, k); // read k th column
			printf("%dth column loading finished from %d material\n", k, m_temp.n_mat);

			// wavelength picking
			for (j = 1; j <= n_data; j++) // j is data number counter
			{
				if (s_temp.wv_range_1 <= s_temp.wv_range_2)
				{
					temp_data = s_temp.wv_range_1 + (j - 1) * s_temp.wv_interval;
					printf("%g ", temp_data); // data checker
					cal = nearest_value_from_arr(data_column_1, temp_data, LENGTH_DATA_COLUMN);

					// linear fitting
					temp_data = ((data_column_2[cal.i2] - data_column_2[cal.i1]) / (data_column_1[cal.i2] - data_column_1[cal.i1])) * (temp_data - data_column_1[cal.i1]) + data_column_2[cal.i1];
					fwrite(&temp_data, sizeof(temp_data), 1, f_out);
					printf(" %g \n", temp_data); // data checker
				}
				else
				{
					temp_data = s_temp.wv_range_2 + (j - 1) * s_temp.wv_interval;
					cal = nearest_value_from_arr(data_column_1, temp_data, LENGTH_DATA_COLUMN);

					// linear fitting
					temp_data = ((data_column_2[cal.i2] - data_column_2[cal.i1]) / (data_column_1[cal.i2] - data_column_1[cal.i1])) * (temp_data - data_column_1[cal.i1]) + data_column_2[cal.i1];
					fwrite(&temp_data, sizeof(temp_data), 1, f_out);
				}

			}
			
		}
		
		fclose(f_in_mat);
		//break;



	}

	
	fclose(f_out);
	fclose(f_in_list);

	return;
}



// wavelength load from mat value array
int wavelength_number_loader(const float *m_reader, int n_sampling_mat_data, float wavelength)
{
	int i;
	for (i = 1; i <= n_sampling_mat_data; i++)
	{
		if (*(m_reader + i - 1) == wavelength)
		{
			return i;
		}
	}

	printf("\nNo matched wavelength data\n");
	return EOF;
}



// material constant loader, epsilon_mu_code options : 1 for "e1 or e", 2 for "e2 or sigma", 3 for "u1 or u", 4 for "u2 or sigma_m", material number : n_mat, wavelength number is defined by wavelength_number_loader() function
float mat_const_loader(float *m_reader,int n_sampling_mat_data, char n_mat, int wavelength_number, char epsilon_mu_code)
{
	return *(m_reader + (wavelength_number - 1) + (n_mat * n_sampling_mat_data * 4) + (epsilon_mu_code * n_sampling_mat_data));
}





