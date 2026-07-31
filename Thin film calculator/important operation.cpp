#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include "setup.h"
#include "linked_list.h"
#include "information.h"
#include "important operation.h"
#include "complex_matrix.h"
#include "matrix theory of multilayer optics.h"
#include <time.h>

// this is complex version of LNKP to be loaded in the function which needs complex variable.
// therefore, this has to have exact the same Byte position with LNKP struct
typedef struct lnkp_complex {
	float lambda;
	FLOAT_COMPLEX fc_nk;
	int prog;
} LNKP_complex;


// load csv file with a1_file_name (return : operation fail 0, success 1)
int csv_data_loader(LNKP A1_data_list[], char *a1_file_name)
{
	FILE *f_in;
	char str[30];
	char ch;
	int i, j, k; // loop counter
	int file_size_BYTE; // size of file
	float a1_temp[3];
	
	fopen_s(&f_in, a1_file_name, "r");
	if (f_in == NULL)
	{
		perror("fail to load material file\n");
		return NULL;
	}

	fseek(f_in, 0, SEEK_END);
	file_size_BYTE = ftell(f_in);
	fseek(f_in, 0, SEEK_SET);

	for (k = 1; 1; k++)
	{
		if (file_size_BYTE == ftell(f_in)) break;

		for (j = 1; j <= 3; j++)
		{
			// initailize loop counter
			i = 0;
			while ((',' != (ch = fgetc(f_in))) && ('\n' != ch))
			{
				if (i >= 29)
				{
					printf("error : too long string\n");
					return 0;
				}

				str[i] = ch;
				i++;
			}
			str[i] = '\0';

			// input transformed string (float number)
			a1_temp[j - 1] = atof(str);
		}
		A1_data_list[k - 1].lambda = a1_temp[0];
		A1_data_list[k - 1].n = a1_temp[1];
		A1_data_list[k - 1].k = a1_temp[2];

		// true data confirmed
		A1_data_list[k - 1].prog = 1;
	}
	// end of data confirmed
	A1_data_list[k - 1].prog = 0;


	fclose(f_in);
	return 1;
}



int data_list_linear_interpolation(LNKP A1_csv_raw_data[], LNKP A1_csv_sampled_data[])
{
	int i, j = 0; // loop counter
	float x1_s, x2_s, x_t;

	for (i = 0; 1; i++)
	{
		// escape if encounter last of data (raw)
		if (A1_csv_raw_data[i].prog == 0) break;
		if (A1_csv_raw_data[i + 1].prog == 0) break;
		
		// escape if encounter last of data (sampling)
		if (j + 1 >= MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING) break;

		// escape in advance preventing overflow for float_mode() fnt.
		if ((fabsf((A1_csv_raw_data[i].lambda - SEPARATION_ORIGIN) / WAVELENGTH_SEPARATION) > 1e15) || (fabsf((A1_csv_raw_data[i].lambda - SEPARATION_ORIGIN) / WAVELENGTH_SEPARATION) < 1e-15))
		{
			printf("\npossible data overflow threat\n");
			printf("Please modify wavelength or its separation\n");
			printf("quit the linear interpolation\n");
			system("pause");
			return 0;
		}
		
		// 1) wavelength decrease
		if (A1_csv_raw_data[i].lambda >  A1_csv_raw_data[i + 1].lambda)
		{

			x1_s = A1_csv_raw_data[i].lambda - mode_float(A1_csv_raw_data[i].lambda - SEPARATION_ORIGIN, WAVELENGTH_SEPARATION);
			x2_s = (A1_csv_raw_data[i + 1].lambda - mode_float(A1_csv_raw_data[i + 1].lambda - SEPARATION_ORIGIN, WAVELENGTH_SEPARATION)) + WAVELENGTH_SEPARATION;

			for (x_t = x1_s; x2_s - (fabsf(x2_s * 0.0001)) <= x_t; x_t -= WAVELENGTH_SEPARATION)  // fabsf(x2_s * 0.0001) <- float data type error compensation
			{
				// escape if encounter last of data (sampling)
				if (j + 1 >= MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING) break;
				// input linearly interpolated data
				A1_csv_sampled_data[j].lambda = x_t;
				A1_csv_sampled_data[j].n = ((A1_csv_raw_data[i].n - A1_csv_raw_data[i + 1].n) / (A1_csv_raw_data[i].lambda - A1_csv_raw_data[i + 1].lambda)) * (x_t - A1_csv_raw_data[i].lambda) + A1_csv_raw_data[i].n;
				A1_csv_sampled_data[j].k = ((A1_csv_raw_data[i].k - A1_csv_raw_data[i + 1].k) / (A1_csv_raw_data[i].lambda - A1_csv_raw_data[i + 1].lambda)) * (x_t - A1_csv_raw_data[i].lambda) + A1_csv_raw_data[i].k;
				A1_csv_sampled_data[j].prog = 1;
				j++;
			}
		
		
		}
		// 2) wavelength increase
		else
		{
			x1_s = A1_csv_raw_data[i].lambda - mode_float(A1_csv_raw_data[i].lambda - SEPARATION_ORIGIN, WAVELENGTH_SEPARATION) + WAVELENGTH_SEPARATION;
			x2_s = (A1_csv_raw_data[i + 1].lambda - mode_float(A1_csv_raw_data[i + 1].lambda - SEPARATION_ORIGIN, WAVELENGTH_SEPARATION));

			for (x_t = x1_s; x2_s + (fabsf(x2_s * 0.0001)) >= x_t; x_t += WAVELENGTH_SEPARATION) // fabsf(x2_s * 0.0001) <- float data type error compensation
			{
				// escape if encounter last of data (sampling)
				if (j + 1 >= MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING) break;
				// input linearly interpolated data
				A1_csv_sampled_data[j].lambda = x_t;
				A1_csv_sampled_data[j].n = ((A1_csv_raw_data[i].n - A1_csv_raw_data[i + 1].n) / (A1_csv_raw_data[i].lambda - A1_csv_raw_data[i + 1].lambda)) * (x_t - A1_csv_raw_data[i].lambda) + A1_csv_raw_data[i].n;
				A1_csv_sampled_data[j].k = ((A1_csv_raw_data[i].k - A1_csv_raw_data[i + 1].k) / (A1_csv_raw_data[i].lambda - A1_csv_raw_data[i + 1].lambda)) * (x_t - A1_csv_raw_data[i].lambda) + A1_csv_raw_data[i].k;
				A1_csv_sampled_data[j].prog = 1;
				j++;
			}
		}
	}

	// end of data confirmed
	j++;
	A1_csv_sampled_data[j].prog = 0;

	return 1;
}


// mode function for float type
float mode_float(float a, float b)
{
	long long int c = fabsf(a / b);
	return a - b * c;
}

// re-align data list quick sorting (ascending order)
void quick_sorting(LNKP d_list[])
{
	int pivot, left, right, low, high;
	int i; // loop counter
	LNKP temp;
	int q = 0, quit = 0;
	int last_array_number;

	// store last array number
	for (i = 0; 1; i++)
	{
		if (d_list[i].prog == 0) break;
	}
	last_array_number = i - 1;

	// reset all the prog variable as 0
	for (i = 0; i <= last_array_number; i++)
	{
		d_list[i].prog = 0;
	}

	// rearrangement for sorting process
	for (i = 0; i < last_array_number + 1; i++)
	{
		d_list[last_array_number - i + 1] = d_list[last_array_number - i];
	}
	d_list[0] = { 0,0,0,0 };

	//data range setting for pivot
	d_list[0].prog = 1;
	d_list[last_array_number + 2].prog = 1;

	// from now on, 'prog' value is confirmed element as a right position in the new alignment.
	// code based on quick sort theory (without recursive function call using prog)

	while (1)
	{
		// select pivot and left
		for (i = 0; i <= last_array_number + 1; i++)
		{
			if ((d_list[i].prog == 1) && (d_list[i + 1].prog == 0))
			{
				pivot = i + 1;
				left = pivot + 1;
				break;
			}
			if (i == last_array_number + 1)
			{
				quit = 1;
				break;
			}
		}
		if (quit == 1)break;


		// select right
		for (i = 0; i <= last_array_number + 1; i++)
		{
			if ((d_list[i].prog == 0) && (d_list[i + 1].prog == 1))
			{
				right = i;
				break;
			}
		}

		// select low and high
		low = left;
		high = right;
		while (q == 0)
		{
			// moving low and high
			for (; d_list[low].lambda <= d_list[pivot].lambda; low++)
			{
				if (high < low) break;
			}
			for (; d_list[high].lambda >= d_list[pivot].lambda; high--)
			{
				if (high < low) break;
			}

			if (low < high)
			{
				// value exchange
				temp = d_list[low];
				d_list[low] = d_list[high];
				d_list[high] = temp;
			}
			else
			{
				// pivot exchange
				temp = d_list[high];
				d_list[high] = d_list[pivot];
				d_list[pivot] = temp;
				d_list[high].prog = 1;
				q = 1;
			}

		}
		q = 0;
	}




	// rearrangement for post-sorting process
	for (i = 0; i <= last_array_number + 1; i++)
	{
		d_list[i] = d_list[i + 1];
	}
	d_list[i] = {};
	d_list[i - 1] = {};

}

// save material data set
void save_material(int n_sampling, char comment[], LNKP A1_csv_sampled_data[], int material_number)
{
	FILE *f_out;
	char str_filename[20] = { 'm','a','t', };
	char str_number[MATERIAL_NUMBER_DIGITS + 1] = {};
	int i,j; // loop counter
	
	_itoa_s(material_number, str_number,10);

	// input material number string
	for (i = 0; i <= MATERIAL_NUMBER_DIGITS; i++ )
	{
		str_filename[3 + i] = str_number[i];
	}

	// number character right-shift
	while(1)
	{
		if (!((str_filename[2 + MATERIAL_NUMBER_DIGITS] >= '0') && (str_filename[2 + MATERIAL_NUMBER_DIGITS] <= '9')))
		{
			for (i = 1; i <= MATERIAL_NUMBER_DIGITS; i++)
			{
				str_filename[2 + MATERIAL_NUMBER_DIGITS - (i - 2)] = str_filename[2 + MATERIAL_NUMBER_DIGITS - (i - 1)];
			}
			str_filename[3] = '0';
		}
		else
		{
			break;
		}
	}
	
	// filename extension
	str_filename[3 + MATERIAL_NUMBER_DIGITS] = '.';
	str_filename[4 + MATERIAL_NUMBER_DIGITS] = 'd';
	str_filename[5 + MATERIAL_NUMBER_DIGITS] = 'a';
	str_filename[6 + MATERIAL_NUMBER_DIGITS] = 't';
	str_filename[7 + MATERIAL_NUMBER_DIGITS] = '\0';

	// file writing
	fopen_s(&f_out, str_filename, "wb");

	fwrite(&n_sampling, sizeof(int), 1, f_out);
	fwrite(comment, sizeof(char[30]), 1, f_out);
	fwrite(A1_csv_sampled_data, sizeof(LNKP[MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING + 3]), 1, f_out);

	fclose(f_out);
}

// load material data set (malloc)
int load_material(int material_number, LNKP **A1_csv_sampled_data)
{
	FILE *f_in;
	char str_filename[20] = { 'm','a','t', };
	char str_number[MATERIAL_NUMBER_DIGITS + 1] = {};
	int i, j; // loop counter

	_itoa_s(material_number, str_number, 10);

	// input material number string
	for (i = 0; i <= MATERIAL_NUMBER_DIGITS; i++)
	{
		str_filename[3 + i] = str_number[i];
	}

	// number character right-shift
	while (1)
	{
		if (!((str_filename[2 + MATERIAL_NUMBER_DIGITS] >= '0') && (str_filename[2 + MATERIAL_NUMBER_DIGITS] <= '9')))
		{
			for (i = 1; i <= MATERIAL_NUMBER_DIGITS; i++)
			{
				str_filename[2 + MATERIAL_NUMBER_DIGITS - (i - 2)] = str_filename[2 + MATERIAL_NUMBER_DIGITS - (i - 1)];
			}
			str_filename[3] = '0';
		}
		else
		{
			break;
		}
	}

	// filename extension
	str_filename[3 + MATERIAL_NUMBER_DIGITS] = '.';
	str_filename[4 + MATERIAL_NUMBER_DIGITS] = 'd';
	str_filename[5 + MATERIAL_NUMBER_DIGITS] = 'a';
	str_filename[6 + MATERIAL_NUMBER_DIGITS] = 't';
	str_filename[7 + MATERIAL_NUMBER_DIGITS] = '\0';

	// file loading
	fopen_s(&f_in, str_filename, "rb");
	if (f_in == NULL)
	{
		*A1_csv_sampled_data = NULL;
		return NULL;
	}

	fseek(f_in, sizeof(int) + sizeof(char[30]), SEEK_SET);
	*A1_csv_sampled_data = (LNKP*)malloc(sizeof(LNKP[MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING + 3]));
	fread(*A1_csv_sampled_data, sizeof(LNKP[MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING + 3]), 1, f_in);

	fclose(f_in);
	return 1;
}

// n+ki to n-ki
int transform_nk(LNKP **A1_csv_sampled_data)
{
	int i; // loop counter

	if (*A1_csv_sampled_data == NULL)
	{
		return 0;
	}

	for (i = 0;; i++)
	{
		if (((*A1_csv_sampled_data) + i)->prog == 0) break;
		((*A1_csv_sampled_data) + i)->k = -((*A1_csv_sampled_data) + i)->k;
	}

	return 1;

}






// delete material data set (malloc->free)
void delete_all_loaded_material(LNKP *A1_csv_sampled_data[])
{
	int i;
	for (i = 0; i <= MAXIMUM_NUMBER_OF_MATERIALS - 1; i++)
	{
		free(A1_csv_sampled_data[i]);

	}
}


// load material information into array
int load_material_info(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS])
{
	FILE *f_in;

	fopen_s(&f_in, MATERIAL_FILE_NAME, "rb");
	if (f_in == NULL)
	{
		printf("No %s file\n", MATERIAL_FILE_NAME);
		return 0;
	}
	fseek(f_in, sizeof(int), SEEK_SET);
	fread(m_data, sizeof(MATERIAL_DATA_INFO)*MAXIMUM_NUMBER_OF_MATERIALS, 1, f_in);

	fclose(f_in);

	return 1;
}

// load structure information
int load_layer_structure(OPTICAL_STRUCTURE *o_structure)
{
	FILE *f_structure;

	fopen_s(&f_structure, STRUCTURE_FILE_NAME, "rb");
	if (f_structure == NULL)
	{
		printf("%s file not found\n", STRUCTURE_FILE_NAME);
		printf("making new one\n");
		system("pause");

		fopen_s(&f_structure, STRUCTURE_FILE_NAME, "wb");
		*o_structure = { MAXIMUM_NUMBER_OF_LAYERS , };
		fwrite(o_structure, sizeof(OPTICAL_STRUCTURE), 1, f_structure);
		fclose(f_structure);
		return 1;
		
	}
	else
	{
		fread(&(o_structure->m_layers), sizeof(int), 1, f_structure);
		if (o_structure->m_layers == MAXIMUM_NUMBER_OF_LAYERS)
		{
			fseek(f_structure, 0, SEEK_SET);
			fread(o_structure, sizeof(OPTICAL_STRUCTURE), 1, f_structure);
			fclose(f_structure);
			return 1;
		}
		else
		{
			printf("Not proper file structure. Please remove %s, and retry\n", STRUCTURE_FILE_NAME);
			fclose(f_structure);
			system("pause");
			return 0;
		}

	}
	
}

// save structure information
int save_layer_structure(OPTICAL_STRUCTURE *o_structure)
{
	FILE *f_out;
	
	fopen_s(&f_out, STRUCTURE_FILE_NAME, "wb");
	if (f_out == NULL)
	{
		printf("fail to save layer structure\n");
		system("pause");
		return 0;
	}
	
	fwrite(o_structure, sizeof(OPTICAL_STRUCTURE), 1, f_out);
	printf("\nSucceeded saving layer structure\n");
	system("pause");

	fclose(f_out);
	return 1;
}



// wavelength indexer, separation origin == 0
int wavelength_indexer(float current_wavelength)
{
	// 1.001 is to remove imaginable transformation error for int type. ex) 1.9999 -> (int) -> 1, however, 1.9999 * 1.001 -> (int) -> 2
	return 1.001 * (current_wavelength - SEPARATION_ORIGIN) / WAVELENGTH_SEPARATION;
}


// wavelength decoder
float wavelength_decoder(int current_index)
{
	return current_index * WAVELENGTH_SEPARATION + SEPARATION_ORIGIN;
}



// generate full interface matrix (wave transfer matrix)
void *generate_full_interface_matrix_M(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], OPTICAL_STRUCTURE o_structure, LNKP *ptr_A1_csv_sampled_data[MAXIMUM_NUMBER_OF_MATERIALS], float inc_angle_radian_in_ambient, int TE_TM_mode)
{
	/* > interface matrix field structure
	[datatype:explanation:data index]

	w>
	data index : w1 - wn
	array index : 0 - (n-1)

	m>
	data index : m1 - (mn+1)
	array index : 0 - n

		<header>
		[int:total number of wavelength:-]
		[int:total number of layers except for substrate and ambient:-]
		[float : starting wavelength:-]
		[int : wave index from separation origin (== 0) for starting wavelength :-]
		[float : final wavelength:-]
		[int : wave index from separation origin (== 0) for final wavelength :-]

		<starting index material data>
		[int:starting index of mat#1:-]
		[int:starting index of mat#2:-]
		[int:starting index of mat#3:-]
		[int:starting index of mat#4:-]
		...
		[int:starting index of mat#(final index):-]

		<body>
		[flaot:wavelength:w1]
		[FLOAT_COMPLEX:n-ki in ambient:-]
		[FLOAT_COMPLEX:cosine of angle in ambient:-]
		[FCMATRIX_22:wavetransfer matrix, ambient-Layer(n):m1]
		[FLOAT_COMPLEX:n-ki in Layer(n):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(n):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(n)-Layer(n-1):m2]
		[FLOAT_COMPLEX:n-ki in Layer(n-1):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(n-1):-]
		...
		[FLOAT_COMPLEX:n-ki in Layer(2):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(2):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(2)-Layer(1):mn]
		[FLOAT_COMPLEX:n-ki in Layer(1):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(1):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(1)-substrate:mn+1]
		[FLOAT_COMPLEX:n-ki in substrate:-]
		[FLOAT_COMPLEX:cosine of angle in substrate:-]

		[flaot:wavelength:w2]
		[FLOAT_COMPLEX:n-ki in ambient:-]
		[FLOAT_COMPLEX:cosine of angle in ambient:-]
		[FCMATRIX_22:wavetransfer matrix, ambient-Layer(n):m1]
		[FLOAT_COMPLEX:n-ki in Layer(n):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(n):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(n)-Layer(n-1):m2]
		[FLOAT_COMPLEX:n-ki in Layer(n-1):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(n-1):-]
		...
		[FLOAT_COMPLEX:n-ki in Layer(2):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(2):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(2)-Layer(1):mn]
		[FLOAT_COMPLEX:n-ki in Layer(1):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(1):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(1)-substrate:mn+1]
		[FLOAT_COMPLEX:n-ki in substrate:-]
		[FLOAT_COMPLEX:cosine of angle in substrate:-]

		...
		...

		[flaot:wavelength:wn]
		[FLOAT_COMPLEX:n-ki in ambient:-]
		[FLOAT_COMPLEX:cosine of angle in ambient:-]
		[FCMATRIX_22:wavetransfer matrix, ambient-Layer(n):m1]
		[FLOAT_COMPLEX:n-ki in Layer(n):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(n):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(n)-Layer(n-1):m2]
		[FLOAT_COMPLEX:n-ki in Layer(n-1):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(n-1):-]
		...
		[FLOAT_COMPLEX:n-ki in Layer(2):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(2):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(2)-Layer(1):mn]
		[FLOAT_COMPLEX:n-ki in Layer(1):-]
		[FLOAT_COMPLEX:cosine of angle in Layer(1):-]
		[FCMATRIX_22:wavetransfer matrix, Layer(1)-substrate:mn+1]
		[FLOAT_COMPLEX:n-ki in substrate:-]
		[FLOAT_COMPLEX:cosine of angle in substrate:-]

	*/

	int i, j; // loop counter
	float lower_data_range;
	float upper_data_range;
	int total_n_wavelength;
	int starting_index;
	int final_index;
	int total_n_layers = o_structure.cn_layers;
	int starting_index_mat_data[MAXIMUM_NUMBER_OF_MATERIALS] = {};
	int index_difference_i = 0; // for index difference between starting_index_mat_data[i] and starting_index;
	int index_difference_t = 0; // for index difference between starting_index_mat_data[i] and starting_index;

	// function pointer array
	FLOAT_COMPLEX(*r_mode[3])(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value) = {};
	FLOAT_COMPLEX(*t_mode[3])(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value) = {};

	R_AND_T rt_temp;
	FLOAT_COMPLEX nk_i_temp;
	FLOAT_COMPLEX nk_t_temp;
	FLOAT_COMPLEX inc_sine_temp;
	FLOAT_COMPLEX trs_sine_temp;
	void *fc_matrix_temp = fc_matrix_generation(2, 2);

	void *ptr_M_init;
	void *p1;


	// function define
	r_mode[TE_Polarization] = TE_wave_r;
	r_mode[TM_Polarization] = TM_wave_r;

	t_mode[TE_Polarization] = TE_wave_t;
	t_mode[TM_Polarization] = TM_wave_t;






	// 0. random wavelength data input (initialization)
	lower_data_range = m_data[o_structure.substrate - 1].range_1;
	upper_data_range = m_data[o_structure.substrate - 1].range_2;

	// 1. wavelength selecting operation with m_data
	for (i = 0; i <= o_structure.cn_layers - 1; i++)
	{
		if (m_data[o_structure.layer[i] - 1].range_1 > lower_data_range) lower_data_range = m_data[o_structure.layer[i] - 1].range_1;
		if (m_data[o_structure.layer[i] - 1].range_2 < upper_data_range) upper_data_range = m_data[o_structure.layer[i] - 1].range_2;
	}
	if (m_data[o_structure.ambient - 1].range_1 > lower_data_range) lower_data_range = m_data[o_structure.ambient - 1].range_1;
	if (m_data[o_structure.ambient - 1].range_2 < upper_data_range) upper_data_range = m_data[o_structure.ambient - 1].range_2;
	





	printf("\nusable data range : %g ~ %g\n", lower_data_range, upper_data_range);


	// 2. total number of wavelength calculation
	starting_index = wavelength_indexer(lower_data_range);
	final_index = wavelength_indexer(upper_data_range);
	total_n_wavelength = abs(final_index - starting_index + 1);

	printf("\nindex of starting wavelength : %d\n", starting_index);
	printf("\nindex of final wavelength : %d\n", final_index);
	printf("\ntotal number of wavelength : %d\n", total_n_wavelength);


	// 3. ptr_A1_csv_sampled_data starting index determine
	for (i = 0; i <= MAXIMUM_NUMBER_OF_MATERIALS - 1; i++)
	{
		if (ptr_A1_csv_sampled_data[i] == NULL) continue;
		starting_index_mat_data[i] = wavelength_indexer((ptr_A1_csv_sampled_data[i] + 0)->lambda);
	}
	/* material number print
	for (i = 0; i <= MAXIMUM_NUMBER_OF_MATERIALS - 1; i++)
	{
		printf("mat%d = %d \n", i + 1, starting_index_mat_data[i]);
	}
	*/

	// 4. generate wave transfer matrix field

	/* generate space
	4 * sizeof(int) + 2 * sizeof(float) : header space
	sizeof(starting_index_mat_data) : set of starting index of each material dataset
	total_n_wavelength * sizeof(float) : wavelength space
	total_n_wavelength * (total_n_layers + 2) * sizeof(FLOAT_COMPLEX) : cosine data space
	total_n_wavelength * (total_n_layers + 2) * sizeof(FLOAT_COMPLEX) : nk data space
	total_n_wavelength * (o_structure.cn_layers + 1) * sizeof(FCMATRIX_22) : space of wave transfer matrix for each interface in each wavelength
	*/
	printf("\nexpected space neccessary to make wave transfer matrix : %d Byte\n", 
		4 * sizeof(int) + 2 * sizeof(float) +
		sizeof(starting_index_mat_data) +
		total_n_wavelength * sizeof(float) +
		total_n_wavelength * (total_n_layers + 2) * sizeof(FLOAT_COMPLEX) +
		total_n_wavelength * (total_n_layers + 2) * sizeof(FLOAT_COMPLEX) +
		total_n_wavelength * (o_structure.cn_layers + 1) * sizeof(FCMATRIX_22)
	);

	ptr_M_init = 
		malloc(
			4 * sizeof(int) + 2 * sizeof(float) + 
			sizeof(starting_index_mat_data) + 
			total_n_wavelength * sizeof(float) +
			total_n_wavelength * (total_n_layers + 2) * sizeof(FLOAT_COMPLEX) + 
			total_n_wavelength * (total_n_layers + 2) * sizeof(FLOAT_COMPLEX) +
			total_n_wavelength * (o_structure.cn_layers + 1) * sizeof(FCMATRIX_22)
		);



	// input header
	p1 = ptr_M_init;

	*((int *)p1) = total_n_wavelength;
	p1 = (int *)p1 + 1;

	*((int *)p1) = total_n_layers;
	p1 = (int *)p1 + 1;

	*((float *)p1) = lower_data_range;
	p1 = (float *)p1 + 1;

	*((int *)p1) = starting_index;
	p1 = (int *)p1 + 1;

	*((float *)p1) = upper_data_range;
	p1 = (float *)p1 + 1;

	*((int *)p1) = final_index;
	p1 = (int *)p1 + 1;



	// input starting index data
	for (i = 0; i <= MAXIMUM_NUMBER_OF_MATERIALS - 1; i++)
	{
		*((int *)p1) = starting_index_mat_data[i];
		p1 = (int *)p1 + 1;
	}
	

	// input wave transfer matrix
	for (j = 0; j <= total_n_wavelength - 1; j++)
	{
		// save the current wavelength
		*((float *)p1) = wavelength_decoder(j + starting_index);
		p1 = (float *)p1 + 1;



		if (total_n_layers == 0)
		{
			// 1) fc_matrix calculation
			
			index_difference_i = starting_index - starting_index_mat_data[o_structure.ambient - 1];
			index_difference_t = starting_index - starting_index_mat_data[o_structure.substrate - 1];

			nk_i_temp = ((LNKP_complex*)ptr_A1_csv_sampled_data[o_structure.ambient - 1] + j + index_difference_i)->fc_nk;
			nk_t_temp = ((LNKP_complex*)ptr_A1_csv_sampled_data[o_structure.substrate - 1] + j + index_difference_t)->fc_nk;

			inc_sine_temp = fc_gen(sinf(inc_angle_radian_in_ambient), 0); // starting sine
			trs_sine_temp = transmitted_sine(inc_sine_temp, nk_i_temp, nk_t_temp);
			
			rt_temp.r_it = r_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
			rt_temp.r_ti = r_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));
			rt_temp.t_it = t_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
			rt_temp.t_ti = t_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));

			interface_M(&rt_temp, fc_matrix_temp);

			

			// 2) save n-ki of incident material
			*((FLOAT_COMPLEX *)p1) = nk_i_temp;
			p1 = (FLOAT_COMPLEX *)p1 + 1;

			// 3) save the incident angle cosine
			*((FLOAT_COMPLEX *)p1) = fc_angle_sine2cosine(inc_sine_temp, 1);
			p1 = (FLOAT_COMPLEX *)p1 + 1;

			// 4) record the result matrix
			*((FCMATRIX_22 *)p1) = *fcm_loader_22(fc_matrix_temp);
			p1 = (FCMATRIX_22 *)p1 + 1;

		}
		else
		{
			// 1. Interface between ambient and final layer
			// 1) fc_matrix calculation
			index_difference_i = starting_index - starting_index_mat_data[o_structure.ambient - 1];
			index_difference_t = starting_index - starting_index_mat_data[o_structure.layer[total_n_layers - 1] - 1];

			nk_i_temp = ((LNKP_complex*)ptr_A1_csv_sampled_data[o_structure.ambient - 1] + j + index_difference_i)->fc_nk;
			nk_t_temp = ((LNKP_complex*)ptr_A1_csv_sampled_data[o_structure.layer[total_n_layers - 1] - 1] + j + index_difference_t)->fc_nk;

			inc_sine_temp = fc_gen(sinf(inc_angle_radian_in_ambient), 0); // starting sine
			trs_sine_temp = transmitted_sine(inc_sine_temp, nk_i_temp, nk_t_temp);

			rt_temp.r_it = r_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
			rt_temp.r_ti = r_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));
			rt_temp.t_it = t_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
			rt_temp.t_ti = t_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));

			interface_M(&rt_temp, fc_matrix_temp);

			// 2) save n-ki of incident material
			*((FLOAT_COMPLEX *)p1) = nk_i_temp;
			p1 = (FLOAT_COMPLEX *)p1 + 1;

			// 3) save the incident angle cosine
			*((FLOAT_COMPLEX *)p1) = fc_angle_sine2cosine(inc_sine_temp, 1);
			p1 = (FLOAT_COMPLEX *)p1 + 1;

			// 4) record the result matrix
			*((FCMATRIX_22 *)p1) = *fcm_loader_22(fc_matrix_temp);
			p1 = (FCMATRIX_22 *)p1 + 1;
			


			for (i = 0; i <= total_n_layers - 2; i++) // -2 is because of ambient and substrate interface
			{

				// 2. Interface between layer and layer
				// 1) fc_matrix calculation
				index_difference_i = index_difference_t; // re-use of pre-calculation
				index_difference_t = starting_index - starting_index_mat_data[o_structure.layer[total_n_layers - (2 + i)] - 1];

				nk_i_temp = nk_t_temp; // re-use of pre-calculation
				nk_t_temp = ((LNKP_complex*)ptr_A1_csv_sampled_data[o_structure.layer[total_n_layers - (2 + i)] - 1] + j + index_difference_t)->fc_nk;

				inc_sine_temp = trs_sine_temp; // re-use of pre-calculation
				trs_sine_temp = transmitted_sine(inc_sine_temp, nk_i_temp, nk_t_temp);

				rt_temp.r_it = r_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
				rt_temp.r_ti = r_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));
				rt_temp.t_it = t_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
				rt_temp.t_ti = t_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));

				interface_M(&rt_temp, fc_matrix_temp);


				// 2) save n-ki of incident material
				*((FLOAT_COMPLEX *)p1) = nk_i_temp;
				p1 = (FLOAT_COMPLEX *)p1 + 1;

				// 3) save the incident angle cosine
				*((FLOAT_COMPLEX *)p1) = fc_angle_sine2cosine(inc_sine_temp, 1);
				p1 = (FLOAT_COMPLEX *)p1 + 1;

				// 4) record the result matrix
				*((FCMATRIX_22 *)p1) = *fcm_loader_22(fc_matrix_temp);
				p1 = (FCMATRIX_22 *)p1 + 1;
			}



			// 3. Interface between first layer and substrate
			// 1) fc_matrix calculation
			index_difference_i = index_difference_t; // re-use of pre-calculation
			index_difference_t = starting_index - starting_index_mat_data[o_structure.substrate - 1];

			nk_i_temp = nk_t_temp; // re-use of pre-calculation
			nk_t_temp = ((LNKP_complex*)ptr_A1_csv_sampled_data[o_structure.substrate - 1] + j + index_difference_t)->fc_nk;

			inc_sine_temp = trs_sine_temp; // re-use of pre-calculation
			trs_sine_temp = transmitted_sine(inc_sine_temp, nk_i_temp, nk_t_temp);

			rt_temp.r_it = r_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
			rt_temp.r_ti = r_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));
			rt_temp.t_it = t_mode[TE_TM_mode](nk_i_temp, nk_t_temp, fc_angle_sine2cosine(inc_sine_temp, 1), fc_angle_sine2cosine(trs_sine_temp, 1));
			rt_temp.t_ti = t_mode[TE_TM_mode](nk_t_temp, nk_i_temp, fc_angle_sine2cosine(trs_sine_temp, 1), fc_angle_sine2cosine(inc_sine_temp, 1));

			interface_M(&rt_temp, fc_matrix_temp);


			// 2) save n-ki of incident material
			*((FLOAT_COMPLEX *)p1) = nk_i_temp;
			p1 = (FLOAT_COMPLEX *)p1 + 1;

			// 3) save the incident angle cosine
			*((FLOAT_COMPLEX *)p1) = fc_angle_sine2cosine(inc_sine_temp, 1);
			p1 = (FLOAT_COMPLEX *)p1 + 1;

			// 4) record the result matrix
			*((FCMATRIX_22 *)p1) = *fcm_loader_22(fc_matrix_temp);
			p1 = (FCMATRIX_22 *)p1 + 1;




		}

		// save n-ki of transmitted material (substrate)
		*((FLOAT_COMPLEX *)p1) = nk_t_temp;
		p1 = (FLOAT_COMPLEX *)p1 + 1;

		// save the transmitted angle cosine (final data of the wavelength)
		*((FLOAT_COMPLEX *)p1) = fc_angle_sine2cosine(trs_sine_temp, 1);
		p1 = (FLOAT_COMPLEX *)p1 + 1;





	}


	free(fc_matrix_temp);
	return ptr_M_init;


}






// thickness initialize with file
void thickness_initialize(float thickness_set[MAXIMUM_NUMBER_OF_LAYERS])
{
	FILE *f_in;
	float init = 0;
	int i;
	
	fopen_s(&f_in, "thickness_settings.dat", "rb");
	if (f_in == NULL)
	{
		fopen_s(&f_in, "thickness_settings.dat", "wb+");
		for (i = 1; i <= MAXIMUM_NUMBER_OF_LAYERS; i++)
		{
			fwrite(&init, sizeof(float), 1, f_in);
			thickness_set[i - 1] = init;
		}

	}
	else
	{
		fread(thickness_set, sizeof(float) * MAXIMUM_NUMBER_OF_LAYERS, 1, f_in);
	}

	fclose(f_in);
}

// thickness initialize with file
void thickness_save(float thickness_set[MAXIMUM_NUMBER_OF_LAYERS])
{
	FILE *f_out;
	fopen_s(&f_out, "thickness_settings.dat", "wb");
	fwrite(thickness_set, sizeof(float) * MAXIMUM_NUMBER_OF_LAYERS, 1, f_out);
	fclose(f_out);
}

// weight function load from the csv file using header of interface data set : 0 failed, 1 success
int weight_function_load(void *wv_interface_M, void **weight_function)
{
	/* > weight function data set structure
	[datatype:explanation:data index]

	<structure>
	[float:wavelength:w1]
	[float:weight value:v1]
	[int:prog:-]
	[float:wavelength:w2]
	[float:weight value:v1]
	[int:prog:-]
	...
	[float:wavelength:header_loader->total_n_wavelength]
	[float:weight value:header_loader->total_n_wavelength]
	[int:prog:-]
	*/
	void *ptr = NULL;

	struct weight_list_ {
		float wavelength;
		float weight_value;
		int prog;
	} A1_weight_list[MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING] = {}
	, A1_weight_resampled_list[MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING] = {};

	char str[30] = {};
	char ch = 0;
	int i, j;

	struct sl_value {
		float wavelength;
		float weight_value;
	} smallist_value, largest_value;

	int file_size_BYTE; // size of file
	FILE *f_csv;

	struct HEADER_LOADER {
		int total_n_wavelength;
		int total_n_layers;
		float starting_wavelength;
		int starting_index;
		float final_wavelength;
		int final_index;
	} *header_loader = (struct HEADER_LOADER*)wv_interface_M;
	


	fopen_s(&f_csv, WEIGHT_FUNCTION_FILE_NAME, "r");
	if (f_csv == NULL)
	{
		printf("There is no weight function file\n");
		printf("Necessary File name : %s (.csv (,)format)\n", WEIGHT_FUNCTION_FILE_NAME);
		printf("structure : [wavelength SI unit], [weight value] (repeated)\n");
		system("pause");
		return 0;
	}

	// save size of file
	fseek(f_csv, 0, SEEK_END);
	file_size_BYTE = ftell(f_csv);
	fseek(f_csv, 0, SEEK_SET);



	// 1. csv data load to A1_weight_list array
	for (j = 0; j <= MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING - 1; j++)
	{
		if (file_size_BYTE == ftell(f_csv)) break;

		// wavelength
		for (i = 0; (',' != (ch = fgetc(f_csv))) && ('\n' != ch); i++)
		{
			if (i > 28)
			{
				printf("too long string\n");
				break;
			}
			str[i] = ch;
		}
		str[i] = '\0';
		A1_weight_list[j].wavelength = atof(str);

		// weight value
		for (i = 0; (',' != (ch = fgetc(f_csv))) && ('\n' != ch); i++)
		{
			if (i > 28)
			{
				printf("too long string\n");
				break;
			}
			str[i] = ch;
		}
		str[i] = '\0';
		A1_weight_list[j].weight_value = atof(str);

		// programe convenience
		A1_weight_list[j].prog = 1;

	}
	fclose(f_csv);



	// 2. linear interpolation of weight function
	// 1) data range test (this process set the smallist value reference and largest value reference)
	smallist_value.wavelength = A1_weight_list[0].wavelength;
	smallist_value.weight_value = A1_weight_list[0].weight_value;
	largest_value.wavelength = A1_weight_list[0].wavelength;
	largest_value.weight_value = A1_weight_list[0].weight_value;
	for (i = 0; A1_weight_list[i].prog == 1; i++)
	{
		if (smallist_value.wavelength > A1_weight_list[i].wavelength)
		{
			smallist_value.wavelength = A1_weight_list[i].wavelength;
			smallist_value.weight_value = A1_weight_list[i].weight_value;
		}

		if (largest_value.wavelength < A1_weight_list[i].wavelength)
		{
			largest_value.wavelength = A1_weight_list[i].wavelength;
			largest_value.weight_value = A1_weight_list[i].weight_value;
		}
	}
	
	// 2) linear interpolation
	j = 0;
	for (i = 0; i <= header_loader->total_n_wavelength - 1; i++)
	{
		// input wavelength
		A1_weight_resampled_list[i].wavelength = header_loader->starting_wavelength + i * WAVELENGTH_SEPARATION;

		// input linear-interpolated weight value
		// If the wavelength of interest is out of the range of the weight function, value has to be zero.
		if ((A1_weight_resampled_list[i].wavelength < smallist_value.wavelength)|| (A1_weight_resampled_list[i].wavelength > largest_value.wavelength))
		{
			A1_weight_resampled_list[i].weight_value = 0;
		}
		else
		{
			// if the wavelength of interest is bigger than the wavelength(j, j+1) of raw data (for interpolation),
			// the next wavelength dataset has to be refered to. (j, j+1) -> (j+1, j+2)
			for (; A1_weight_list[j + 1].wavelength < A1_weight_resampled_list[i].wavelength; j++);

			A1_weight_resampled_list[i].weight_value =
				(A1_weight_resampled_list[i].wavelength - A1_weight_list[j].wavelength) * 
				(A1_weight_list[j + 1].weight_value - A1_weight_list[j].weight_value) / 
				(A1_weight_list[j + 1].wavelength - A1_weight_list[j].wavelength) + 
				A1_weight_list[j].weight_value;
		}
		
		// input programming value
		A1_weight_resampled_list[i].prog = 1;
	}

	// 3. storing space setting
	*weight_function = malloc(sizeof(struct weight_list_) * MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING);

	// 4. save the weight function results
	ptr = *weight_function;
	for (i = 0; i <= MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING - 1; i++)
	{
		*((struct weight_list_*)ptr) = A1_weight_resampled_list[i];
		ptr = (struct weight_list_*)ptr + 1;
	}
	
	return 1;
}


// auto-setter of thickness combination in accordance with loop_counter (the counter starts from zero)
int thickness_auto_setter(int layer_index[MAXIMUM_NUMBER_OF_LAYERS], float minimum_thickness[MAXIMUM_NUMBER_OF_LAYERS], int n_m_repeat[MAXIMUM_NUMBER_OF_LAYERS], float increment[MAXIMUM_NUMBER_OF_LAYERS], float thickness_set[MAXIMUM_NUMBER_OF_LAYERS], int n_var_th, unsigned long long int loop_counter)
{

	int i;
	unsigned long long int temp;

	// loop range error test
	temp = 1;
	for (i = 0; i <= n_var_th - 1; i++)
	{
		temp *= n_m_repeat[layer_index[i]];
	}
	if ((temp - 1) < loop_counter) return 0;


	// layer thickness input
	for (i = 0; i <= n_var_th - 1; i++)
	{
		temp = (loop_counter % n_m_repeat[layer_index[i]]);
		thickness_set[layer_index[i]] = minimum_thickness[layer_index[i]] + temp * increment[layer_index[i]];
		loop_counter = (loop_counter - temp) / n_m_repeat[layer_index[i]];
	}
	
	return 1;


}

// save results in CSV
void save_results(OPTICAL_STRUCTURE *o_structure, MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], void *result_list[MAXIMUM_NUMBER_OF_RESULTS])
{
	time_t r_sec;
	struct tm l_time;
	int i, j;
	char str[40] = {};
	char number[20] = {};
	const char *filename_ends = "results_list.csv"; // size = 17
	char *p_str = str;
	FILE *f_out;

	struct FOM_reader {
		int int1;
		int int2;
		int int3;
		int int4;
		int int5;
		float float1;
		float float2;
		float float3;
		float float4;
		float float5;
	} *FOM_R;
	
	struct HEAD_reader {
		int n_wavelength;
		int n_layers;
		float start_wv;
		int start_wv_i;
		float final_wv;
		int final_wv_i;
	} *H_R = (struct HEAD_reader*)((struct FOM_reader*)result_list[0] + 1); // initialize with first result list

	struct DATA_reader {
		float wavelength;
		FCMATRIX_22 scattering;
		float reflectance;
		float transmittance;
		float absorption;
	} *D_R;

	void *v_ptr;





	time(&r_sec);
	localtime_s(&l_time, &r_sec);
	

	// time string generation-------------------------------------
	_itoa_s(l_time.tm_year + 1900, p_str, 5, 10);
	p_str += 4;

	if (l_time.tm_mon + 1 > 9)
	{
		_itoa_s(l_time.tm_mon + 1, p_str, 3, 10);
		p_str += 2;
	}
	else
	{
		*p_str = '0';
		p_str += 1;
		_itoa_s(l_time.tm_mon + 1, p_str, 2, 10);
		p_str += 1;
	}

	if (l_time.tm_mday > 9)
	{
		_itoa_s(l_time.tm_mday, p_str, 3, 10);
		p_str += 2;
	}
	else
	{
		*p_str = '0';
		p_str += 1;
		_itoa_s(l_time.tm_mday, p_str, 2, 10);
		p_str += 1;
	}

	*p_str = '_';
	p_str += 1;
	
	if (l_time.tm_hour > 9)
	{
		_itoa_s(l_time.tm_hour, p_str, 3, 10);
		p_str += 2;
	}
	else
	{
		*p_str = '0';
		p_str += 1;
		_itoa_s(l_time.tm_hour, p_str, 2, 10);
		p_str += 1;
	}

	if (l_time.tm_min > 9)
	{
		_itoa_s(l_time.tm_min, p_str, 3, 10);
		p_str += 2;
	}
	else
	{
		*p_str = '0';
		p_str += 1;
		_itoa_s(l_time.tm_min, p_str, 2, 10);
		p_str += 1;
	}

	*p_str = '_';
	p_str += 1;
	// time string generation ends-------------------------------------

	for (i = 1; i <= 17; i++)
	{
		*(p_str + i - 1) = *(filename_ends + i - 1);
	}
	

	// file writing starts
	fopen_s(&f_out, str, "w");
	
	// 1. upper bar
	fputs(",",f_out);
	for (i = 1; i <= MAXIMUM_NUMBER_OF_RESULTS; i++)
	{
		fputs(",#", f_out);
		_itoa_s(i, number, 4, 10);
		fputs(number, f_out);
	}
	fputc('\n', f_out);

	// 2. Figure of merit
	fputs("Figure of Merit,", f_out);
	for (i = 1; i <= MAXIMUM_NUMBER_OF_RESULTS; i++)
	{
		fputs(",", f_out);
		if (result_list[i - 1] == NULL) continue;
		_gcvt_s(number, ((struct FOM_reader*)result_list[i - 1])->float1, 6);
		fputs(number, f_out);
	}
	fputc('\n', f_out);
	fputs("(nm scale)", f_out);
	fputc('\n', f_out);

	// 3. Layer structure
	// 3.1. ambient
	fputs("ambient,", f_out);
	fputs(m_data[o_structure->ambient - 1].comment, f_out);
	fputc('\n', f_out);

	// 3.2. layers
	for (i = 1; i <= o_structure->cn_layers; i++)
	{
		// layer order
		fputs("layer", f_out);
		_itoa_s(o_structure->cn_layers - (i - 1), number, 10, 10);
		fputs(number, f_out);
		fputc(',', f_out);

		// layer comment
		fputs(m_data[o_structure->layer[o_structure->cn_layers - i] - 1].comment, f_out);
		
		// layer thickness information
		for (j = 1; j <= MAXIMUM_NUMBER_OF_RESULTS; j++)
		{
			fputs(",", f_out);
			if (result_list[i - 1] == NULL) continue;

			v_ptr = (struct FOM_reader*)result_list[j - 1] + 1;
			v_ptr = (struct HEAD_reader*)v_ptr + 1;
			v_ptr = (struct DATA_reader*)v_ptr + H_R->n_wavelength;
			v_ptr = (float *)v_ptr + o_structure->cn_layers - i;
			_gcvt_s(number, (*((float *)v_ptr)) / _UNIT, 6);
			
			fputs(number, f_out);
		}
		
		fputc('\n', f_out);
	}

	// 3.3. substrate
	fputs("substrate,", f_out);
	fputs(m_data[o_structure->substrate - 1].comment, f_out);
	fputc('\n', f_out);

	fclose(f_out);
}