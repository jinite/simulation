#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include "setup.h"
#include "linked_list.h"
#include "information.h"
#include "important operation.h"
#include "text_graphics.h"
#include "complex_matrix.h"
#include "matrix theory of multilayer optics.h"
#include "inline_functions.h"
#include "revised_system_function.h"

#define Pi 3.141592653589793

void menu_material_settings(void)
{

	char slt_num;
	int escape_code = 1;
	int maximum_material_number = MAXIMUM_NUMBER_OF_MATERIALS;
	int current_material_number = 1;
	int i;// loop counter
	int quit = 0; // registration quit code
	int remove_mat;
	char a1_csv_file_name[255];
	LNKP A1_csv_raw_data[MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING + 3] = {};
	LNKP A1_csv_sampled_data[MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING + 3] = {};

	int host_matrial_number;
	int guest_matrial_number;
	float guest_fraction; // 0~1
	int approximation_type;
	LNKP *host_material_data;
	LNKP *guest_material_data;
	LNKP *ptr_host;
	LNKP *ptr_guest;
	MATERIAL_DATA_INFO m_data_from_file[MAXIMUM_NUMBER_OF_MATERIALS];
	int host_material_cal_starting_addr_i;
	int guest_material_cal_starting_addr_i;
	FLOAT_COMPLEX host_nk;
	FLOAT_COMPLEX guest_nk;
	FLOAT_COMPLEX result_nk;

	MATERIAL_DATA_INFO m_data = {}, m_data_dummy = {};
	FILE *f, *f_csv;

	while (escape_code)
	{

		system("cls");
		
		print_structure();
		print_current_MACRO_SETTING();
		print_material_settings();

		printf("The type of file is CSV only\n");
		printf("csv column format (material) : (ascending order) wavelength(nm) n k\n");
		printf("csv column format (weight function) : (ascending order) wavelength(nm) w1 w2\n");

		printf("\n");
		printf("1. register/ 2. effective medium register/ 3. remove/ r. return ? ");

		switch (slt_num = revised_getche())
		{
		case '1': //register

			printf("\n");
			printf("You selected 1\n");
			system("pause");

			m_data.activation = 1;

			printf("material number (1 ~ %d) ? ", MAXIMUM_NUMBER_OF_MATERIALS);
			scanf_s("%d", &current_material_number);
			//flush the keyboard buffer
			while (getchar() != '\n');
			
			// input filename
			printf("filename (CSV) ? ");
			scanf_s("%s", a1_csv_file_name, 255);
			//flush the keyboard buffer
			while (getchar() != '\n');

			// 1. csv data load and transfrom into array
			csv_data_loader(A1_csv_raw_data, a1_csv_file_name);

			// 2. csv data linear interpolation and save
			data_list_linear_interpolation(A1_csv_raw_data, A1_csv_sampled_data);
			
			// 3. value confirm
			printf("\nraw data\n");
			for (i = 0; i <= 5; i++)
			{
				printf("%g %g %g %d\n", A1_csv_raw_data[i].lambda, A1_csv_raw_data[i].n, A1_csv_raw_data[i].k, A1_csv_raw_data[i].prog);

			}
			printf("\nlinear interpolation\n");
			for (i = 0; i <= 5; i++)
			{
				printf("%g %g %g %d\n", A1_csv_sampled_data[i].lambda, A1_csv_sampled_data[i].n, A1_csv_sampled_data[i].k, A1_csv_sampled_data[i].prog);

			}
			printf("\n");
			printf("Proceeding data registration (return == press 'r') ? ");
			if ('r' == revised_getche()) break;

			printf("\n");
			printf("proceeding...\n");
			
			// 4. re-align data list
			quick_sorting(A1_csv_sampled_data);

			// 5. the number of sampling
			for (i = 0; 1; i++)
			{
				if (A1_csv_sampled_data[i].prog == 0) break;
			}
			m_data.n_sampling = i;

			// 6. lower and upper data range define
			m_data.range_1 = A1_csv_sampled_data[0].lambda;
			m_data.range_2 = A1_csv_sampled_data[m_data.n_sampling - 1].lambda;

			// 7. comments
			printf("material comments (length : 30 Byte) ? ");
			scanf_s("%s", m_data.comment, 30);
			//flush the keyboard buffer
			while (getchar() != '\n');

			// 8. save the information in the material.dat
			fopen_s(&f, MATERIAL_FILE_NAME, "rb+");
			if (f == NULL)
			{
				fopen_s(&f, MATERIAL_FILE_NAME, "wb+");
				fwrite(&maximum_material_number, sizeof(int), 1, f);
				for (i = 1; i <= MAXIMUM_NUMBER_OF_MATERIALS; i++)
				{
					fwrite(&m_data_dummy, sizeof(MATERIAL_DATA_INFO), 1, f);
				}
			}

			// 1) save the material data in material.dat
			fseek(f, sizeof(MATERIAL_DATA_INFO) * (current_material_number - 1) + sizeof(int), SEEK_SET);
			fwrite(&m_data, sizeof(MATERIAL_DATA_INFO), 1, f);
			// 2) save the re-arranged data set
			save_material(m_data.n_sampling, m_data.comment, A1_csv_sampled_data, current_material_number);


			fclose(f);
			system("pause");
			break;

		case '2': //effective medium

			printf("\n");
			printf("You selected 2\n");
			system("pause");


			m_data.activation = 1;

			printf("material number (1 ~ %d) ? ", MAXIMUM_NUMBER_OF_MATERIALS);
			scanf_s("%d", &current_material_number);
			//flush the keyboard buffer
			while (getchar() != '\n');

			printf("host material number (1 ~ %d) ? ", MAXIMUM_NUMBER_OF_MATERIALS);
			scanf_s("%d", &host_matrial_number);
			//flush the keyboard buffer
			while (getchar() != '\n');

			printf("guest material number (1 ~ %d) ? ", MAXIMUM_NUMBER_OF_MATERIALS);
			scanf_s("%d", &guest_matrial_number);
			//flush the keyboard buffer
			while (getchar() != '\n');

			printf("guest material volume fraction (0 ~ 1) ? ", MAXIMUM_NUMBER_OF_MATERIALS);
			scanf_s("%f", &guest_fraction);
			//flush the keyboard buffer
			while (getchar() != '\n');

			printf("approximation type (1 Br, 2 MG, 3 LL, default Br) ? ", MAXIMUM_NUMBER_OF_MATERIALS);
			scanf_s("%d", &approximation_type);
			//flush the keyboard buffer
			while (getchar() != '\n');

			
			// 1. host and guest material loaded
			load_material(host_matrial_number, &host_material_data);
			load_material(guest_matrial_number, &guest_material_data);
			
			// 2. range and index offset setting
			// 2-1 load material information
			if (0 == load_material_info(m_data_from_file)) return;

			// 2-2 range setting
			m_data.range_1 = m_data_from_file[host_matrial_number - 1].range_1;
			m_data.range_2 = m_data_from_file[host_matrial_number - 1].range_2;
			if (m_data.range_1 < m_data_from_file[guest_matrial_number - 1].range_1) m_data.range_1 = m_data_from_file[guest_matrial_number - 1].range_1;
			if (m_data.range_2 > m_data_from_file[guest_matrial_number - 1].range_2) m_data.range_2 = m_data_from_file[guest_matrial_number - 1].range_2;

			// 2-3 calculation starting address setting
			host_material_cal_starting_addr_i = wavelength_indexer(m_data.range_1) - wavelength_indexer(m_data_from_file[host_matrial_number - 1].range_1);
			guest_material_cal_starting_addr_i = wavelength_indexer(m_data.range_1) - wavelength_indexer(m_data_from_file[guest_matrial_number - 1].range_1);
			m_data.n_sampling = wavelength_indexer(m_data.range_2) - wavelength_indexer(m_data.range_1) + 1;
			
			// 3. calculation and save
			// pre setting : address initialization
			ptr_host = host_material_data + host_material_cal_starting_addr_i;
			ptr_guest = guest_material_data + guest_material_cal_starting_addr_i;

			for (i = 1; i <= m_data.n_sampling; i++)
			{
				A1_csv_sampled_data[i - 1].lambda = ptr_host->lambda;
				A1_csv_sampled_data[i - 1].prog = 1;
				host_nk.re = ptr_host->n;
				host_nk.im = -ptr_host->k;
				guest_nk.re = ptr_guest->n;
				guest_nk.im = -ptr_guest->k;
				
				effective_nk(&host_nk, &guest_nk, guest_fraction, approximation_type, &result_nk);

				A1_csv_sampled_data[i - 1].n = result_nk.re;
				A1_csv_sampled_data[i - 1].k = -1 * result_nk.im;

				ptr_host = ptr_host + 1;
				ptr_guest = ptr_guest + 1;
			}
			
			// 4. comments
			printf("material comments (length : 30 Byte) ? ");
			scanf_s("%s", m_data.comment, 30);
			//flush the keyboard buffer
			while (getchar() != '\n');

			// 5. save the information in the material.dat
			fopen_s(&f, MATERIAL_FILE_NAME, "rb+");
			if (f == NULL)
			{
				fopen_s(&f, MATERIAL_FILE_NAME, "wb+");
				fwrite(&maximum_material_number, sizeof(int), 1, f);
				for (i = 1; i <= MAXIMUM_NUMBER_OF_MATERIALS; i++)
				{
					fwrite(&m_data_dummy, sizeof(MATERIAL_DATA_INFO), 1, f);
				}
			}

			// 1) save the material data in material.dat
			fseek(f, sizeof(MATERIAL_DATA_INFO) * (current_material_number - 1) + sizeof(int), SEEK_SET);
			fwrite(&m_data, sizeof(MATERIAL_DATA_INFO), 1, f);
			// 2) save the re-arranged data set
			save_material(m_data.n_sampling, m_data.comment, A1_csv_sampled_data, current_material_number);


			fclose(f);
			system("pause");
			
			free(host_material_data);
			free(guest_material_data);
			break;

		case '3': //remove
			printf("\n");

			// input filename
			printf("input number of material to remove ? ");
			scanf_s("%d", &remove_mat);
			//flush the keyboard buffer
			while (getchar() != '\n');
			
			fopen_s(&f, MATERIAL_FILE_NAME, "rb+");
			if (f == NULL)
			{
				fopen_s(&f, MATERIAL_FILE_NAME, "wb+");
				fwrite(&maximum_material_number, sizeof(int), 1, f);
				for (i = 1; i <= MAXIMUM_NUMBER_OF_MATERIALS; i++)
				{
					fwrite(&m_data_dummy, sizeof(MATERIAL_DATA_INFO), 1, f);
				}
			}
			
			fseek(f, sizeof(int) + sizeof(MATERIAL_DATA_INFO) * (remove_mat - 1), SEEK_SET);
			fread(&m_data, sizeof(MATERIAL_DATA_INFO), 1, f);
			m_data.activation = 0;

			fseek(f, -(int)sizeof(MATERIAL_DATA_INFO), SEEK_CUR);
			fwrite(&m_data, sizeof(MATERIAL_DATA_INFO), 1, f);
			
			
			fclose(f);
			system("pause");
			break;

		case 'r':
			escape_code = 0;
			printf("\n");
			printf("Quitting thin film simulator ... \n");
			break;

		default:
			printf("\n");
			printf("You typed something else\n");
			system("pause");
			break;
		}

	}

	
	//1. file information input (csv type)

	//2. generatiting linear interpolation fitting

	//3. record

}

void menu_structure_settings(void)
{
	OPTICAL_STRUCTURE o_structure;
	MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS] = {};
	int ambi = 0, subs = 0, one_layer = 0;
	int copy_1, copy_2;
	int temp;
	LINKED_LIST *p_init=NULL, *p_cur = NULL, *p1 = NULL, *p2 = NULL, *p3 = NULL, *p4 = NULL;
	LINKED_LIST *p_init_copy = NULL, *p_cur_copy, *p_temp_copy = NULL; // for copy data
	char input = NULL;
	int cur = 1;
	int cn_layers = 0;
	int cn_layers_copy = 0; // for copy data
	int q = 0;
	int i; // loop counter
	FILE *f_structure;


	// load material information
	if (0 == load_material_info(m_data)) return;

	// load layer structure 
	if (0 == load_layer_structure(&o_structure)) return;
	
	// array to linked list (o_structure to p_init) o_structure -> linked list (*p_init)
	for (i = 0; i <= MAXIMUM_NUMBER_OF_LAYERS - 1; i++)
	{
		if (o_structure.layer[i] == 0) break;
		if (i == 0)
		{
			p_init = make_start_node(); // starting node defined
			p_cur = p_init; // current node defined
			p_cur->prpty.mat_number = o_structure.layer[i]; // material number input
			cn_layers++;

		}
		else
		{
			p_cur = add_new_node(p_cur, NULL); // make new node
			p_cur->prpty.mat_number = o_structure.layer[i]; // material number input
			cn_layers++;
		}
	}

	ambi = o_structure.ambient;
	subs = o_structure.substrate;
	
	while (1)
	{
		system("cls");
		print_structure();
		print_current_MACRO_SETTING();
		print_material_settings();

		// print current layer situation
		layer_print(m_data, ambi, subs, p_init);
		layer_print_gerneral(m_data, p_init_copy, "Copied Layer Structure");



		printf("\n\nTotal Number of Layers : %d\n", cn_layers);
		printf("\n\nHelp : press 'h'\n");
		printf("Current Layer Number : ");
		printf("%4d%c%c%c%c", cur, 8, 8, 8, 8);

		while (1)
		{

			switch (input = _getch())
			{

			case '.':
				if (cn_layers <= cur) break;
				cur++;
				break;

			case ',':
				if ((cur - 1) < 1) break;
				cur--;
				break;

			case '>':
				if (cn_layers <= cur) break;
				cur += 10;
				break;

			case '<':
				if ((cur - 10) < 1) break;
				cur -= 10;
				break;

			case 'a': // add new layer

				if ((cn_layers + 1) > MAXIMUM_NUMBER_OF_LAYERS)
				{
					printf("\nreached maximum number of layer %d\n", MAXIMUM_NUMBER_OF_LAYERS);
					system("pause");
				}
				else
				{

					printf("\n");
					printf(" (add one layer) input material number ? ");
					scanf_s("%d", &one_layer);
					//flush the keyboard buffer
					while (getchar() != '\n');

					if ((one_layer > MAXIMUM_NUMBER_OF_MATERIALS) || (m_data[one_layer - 1].activation == 0))
					{
						printf("undefined material number\n");
						system("pause");

					}
					else
					{
						if (p_init == NULL)
						{
							p_init = make_start_node(); // starting node defined
							p_cur = p_init; // current node defined
							p_cur->prpty.mat_number = one_layer; // input material number
							cn_layers++;
						}
						else
						{
							p_cur = linked_list_seek(p_init, p_init, cur - 1, SEEK_SET);
							p_cur = add_new_node(p_cur, p_cur->next);
							p_cur->prpty.mat_number = one_layer; // input material number
							cn_layers++;
							cur++;
						}

					}

				}

				q = 1;
				break;

			case 'x': // delete corresponding layer
				if (cn_layers == 0)
				{
					// do nothing
				}
				else
				{
					p_cur = linked_list_seek(p_init, p_init, cur - 1, SEEK_SET);
					if (p_cur->next == NULL)
					{
						if (p_cur == p_init)
						{
							node_delete(p_cur, p_cur);
							p_init = NULL;
							cn_layers--;
						}
						else
						{
							p_cur = linked_list_seek(p_init, p_init, cur - 2, SEEK_SET);
							node_delete(p_cur->next, p_cur->next);
							node_connect(p_cur, NULL); // end node
							cur--;
							cn_layers--;
						}
					}
					else
					{
						if (p_cur == p_init)
						{
							p_init = p_cur->next;
							node_delete(p_cur, p_cur);
							cn_layers--;
						}
						else
						{
							p1 = p_cur->next;
							p_cur = linked_list_seek(p_init, p_init, cur - 2, SEEK_SET);
							node_delete(p_cur->next, p_cur->next);
							node_connect(p_cur, p1); // end node
							cn_layers--;
						}
					}




				}

				q = 1;
				break;

			case 'c': // copy layers
				cn_layers_copy = 0;

				printf("\n");
				printf(" (copy layers) from ? ");
				scanf_s("%d", &copy_1);
				//flush the keyboard buffer
				while (getchar() != '\n');

				printf(" (copy layers) to ? ");
				scanf_s("%d", &copy_2);
				//flush the keyboard buffer
				while (getchar() != '\n');

				if ((copy_1 > cn_layers) || (copy_2 > cn_layers) || (copy_1 < 1) || (copy_2 < 1))
				{
					printf("invalid layer number\n");
					system("pause");
				}
				else
				{
					// find smaller value
					if (copy_1 > copy_2)
					{
						temp = copy_2;
					}
					else
					{
						temp = copy_1;
					}

					p_cur = linked_list_seek(p_init, p_init, temp - 1, SEEK_SET);

					p_init_copy = linked_list_copy(p_cur, abs(copy_2 - copy_1) + 1);
					cn_layers_copy = abs(copy_2 - copy_1) + 1;

				}

				q = 1;
				break;

			case 'v': // paste layers
				// make another copy (copy function modulize
				if (p_init_copy == NULL)
				{
					// do nothing
				}
				else
				{
					if ((cn_layers + cn_layers_copy) > MAXIMUM_NUMBER_OF_LAYERS)
					{
						printf("\nreached maximum number of layer %d\n", MAXIMUM_NUMBER_OF_LAYERS);
						system("pause");
					}
					else
					{
						if (p_init == NULL)
						{
							p_temp_copy = linked_list_copy(p_init_copy, cn_layers_copy);
							p_init = p_temp_copy;
							cn_layers += cn_layers_copy;
							cur += cn_layers_copy - 1;
						}
						else
						{
							p_temp_copy = linked_list_copy(p_init_copy, cn_layers_copy);

							p_cur = linked_list_seek(p_init, p_init, cur - 1, SEEK_SET);
							p_cur_copy = linked_list_seek(p_temp_copy, p_temp_copy, 0, SEEK_END);
							p_cur_copy->next = p_cur->next;
							p_cur->next = p_temp_copy;
							cn_layers += cn_layers_copy;
							cur += cn_layers_copy;

						}

					}
				}
				
				q = 1;
				break;

			case '2': // ambient setting
				temp = ambi;

				printf("\n");
				printf(" Ambient setting / material number ? ");
				scanf_s("%d", &ambi);
				//flush the keyboard buffer
				while (getchar() != '\n');

				if ((ambi > MAXIMUM_NUMBER_OF_MATERIALS) || (m_data[ambi - 1].activation == 0))
				{
					printf("undefined material number\n");
					ambi = temp;
					system("pause");

				}


				q = 1;
				break;

			case '1': // substrate setting
				temp = subs;

				printf("\n");
				printf(" Substrate setting / material number ? ");
				scanf_s("%d", &subs);
				//flush the keyboard buffer
				while (getchar() != '\n');

				if ((subs > MAXIMUM_NUMBER_OF_MATERIALS) || (m_data[subs - 1].activation == 0))
				{
					printf("undefined material number\n");
					subs = temp;
					system("pause");

				}

				q = 1;
				break;

			case 's': // save setting

				// initialize o_structure
				o_structure = {};

				// linked list to array
				o_structure.m_layers = MAXIMUM_NUMBER_OF_LAYERS;
				o_structure.cn_layers = cn_layers;
				o_structure.ambient = ambi;
				o_structure.substrate = subs;

				p_cur = p_init;
				for (i = 0;; i++)
				{
					if (p_cur == NULL) break;
					o_structure.layer[i] = p_cur->prpty.mat_number;
					p_cur = p_cur->next;
				}

				// save structure into file
				if (0 == save_layer_structure(&o_structure)) return;

				q = 1;
				break;

			case 'h': // help
				printf("\n\n");
				printf(" r : return\n");
				printf(" s : save layer structure\n");
				printf("\n");
				printf(" a : add one layer\n");
				printf(" x : delete one layer\n");
				printf(" c : copy layers\n");
				printf(" v : paste layers\n");
				printf("\n");
				printf(" 1 : substrate setting\n");
				printf(" 2 : ambient setting\n");
				printf("\n");
				printf(" . : increase current layer number (+1)\n");
				printf(" , : decrease current layer number (-1)\n");
				printf(" shift + . : increase current layer number (+10)\n");
				printf(" shift + , : decrease current layer number (-10)\n");
				printf("\n");
				system("pause");

				q = 1;
				break;

			case 'r': // return

				// linked_list removing process

				// main list
				if (cn_layers == 0)
				{
					// do nothing
				}
				else
				{
					node_delete(p_init, NULL);
				}

				// copied list
				if (p_init_copy == NULL)
				{
					// do nothing
				}
				else
				{
					node_delete(p_init_copy, NULL);
				}


				return;
				q = 1;
				break;

			default:
				break;
			}

			if (q == 1) break;

			printf("%4d%c%c%c%c", cur, 8, 8, 8, 8);
		}
		q = 0;

	}
	

	
}

void menu_simple_calculation(void)
{
	MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS];
	OPTICAL_STRUCTURE o_structure;
	LNKP *ptr_A1_csv_sampled_data[MAXIMUM_NUMBER_OF_MATERIALS] = {}; // material data to make scaterring matrix list
	void *wv_interface_M = NULL;
	void *wv_interface_M_TM_support = NULL; // for TE+TM mode
	void *wv_propagation_M = NULL;
	void *wv_propagation_M_TM_support = NULL; // for TE+TM mode
	void *result = NULL;
	void *result_TM_support = NULL; // for TE+TM mode
	void *ptr_result = NULL;
	float thickness_set[MAXIMUM_NUMBER_OF_LAYERS] = {};
	int TE_TM_mode = 0;
	int i, j; //loop counter

	char input, cur = 1;
	int q = 0;

	// for text graphics
	float y_max = 100, y_min = 0;
	int n_split = 20;

	float incident_degree_angle_in_ambient;
	float starting_range = 0;
	int start_range_i = 0;
	float final_range = 0;
	int final_range_i = 0;
	int n_skip_point_x_axis = 0;

	/* header
	[int:total number of wavelength : -]
	[int:total number of layers except for substrate and ambient : -]
	[float:starting wavelength : -]
	[int:wave index from separation origin(== 0) for starting wavelength : -]
	[float:final wavelength : -]
	[int:wave index from separation origin(== 0) for final wavelength : -]
	*/
	struct header_loader {
		int n_wavelength;
		int n_layers;
		float start_wavelength;
		int start_index;
		float final_wavelength;
		int final_index;
	} *header_copy;


	system("cls");
	// ------------------------------------------ basic setting routine start------------------------------------
	// 1. load material information
	if (0 == load_material_info(m_data)) return;

	// 2. load layer structure 
	if (0 == load_layer_structure(&o_structure)) return;

	// 3. load material information from files
	for (i = 1; i <= MAXIMUM_NUMBER_OF_MATERIALS; i++)
	{
		load_material(i, &ptr_A1_csv_sampled_data[i - 1]);
	}

	// 4. transform n+ki to n-ki
	for (i = 1; i <= MAXIMUM_NUMBER_OF_MATERIALS; i++)
	{
		transform_nk(&ptr_A1_csv_sampled_data[i - 1]);
	}


	// 5-1. TE/TM mode setting
	printf("Please set the TE/TM mode (1:TE, 2:TM, 3:TE+TM, default:TE+TM) : ");
	scanf_s("%d", &TE_TM_mode);
	//flush the keyboard buffer
	while (getchar() != '\n');


	// 5-2. incident angle setting
	printf("Please set the angle of incidence : ");
	scanf_s("%f", &incident_degree_angle_in_ambient);
	//flush the keyboard buffer
	while (getchar() != '\n');
	

	// 6. inteface calculation
	switch (TE_TM_mode)
	{
	case 1:
		printf("TE polarization calculation mode-----------------------");
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TE_Polarization);
		break;

	case 2:
		printf("TM polarization calculation mode-----------------------");
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TM_Polarization);
		break;

	case 3:
		printf("nonpolarization calculation mode-----------------------");
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TE_Polarization);
		wv_interface_M_TM_support = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TM_Polarization);
		break;

	default :
		printf("nonpolarization calculation mode-----------------------");
		TE_TM_mode = 3;
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TE_Polarization);
		wv_interface_M_TM_support = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TM_Polarization);
		break;
	}
	
	// --------------------------------------------basic setting routine end -----------------------------------


	// --------------------------------------------additional setting  -----------------------------------
	// 1. thickness initialization
	thickness_initialize(thickness_set);
	
	// 2. visualization option (range and resolution)
	header_copy = (struct header_loader*)wv_interface_M;
	printf("wavelength range : %7.2f %s ~ %7.2f %s\n", header_copy->start_wavelength / _UNIT, "nm", header_copy->final_wavelength / _UNIT, "nm");
	printf("Please set the starting range (%s) : ","nm");
	scanf_s("%f", &starting_range);
	//flush the keyboard buffer
	while (getchar() != '\n');
	start_range_i = (int)((header_copy->n_wavelength - 1) * (starting_range * _UNIT - header_copy->start_wavelength) / (header_copy->final_wavelength - header_copy->start_wavelength));
	
	if (start_range_i < 0)
	{
		start_range_i = 0;
	}
	else if (start_range_i > (header_copy->n_wavelength - 1))
	{
		start_range_i = header_copy->n_wavelength - 1;
	}
	
	printf("Please set the final range (%s) : ", "nm");
	scanf_s("%f", &final_range);
	//flush the keyboard buffer
	while (getchar() != '\n');
	final_range_i = (int)((header_copy->n_wavelength - 1) * (final_range * _UNIT - header_copy->start_wavelength) / (header_copy->final_wavelength - header_copy->start_wavelength));

	if (final_range_i < start_range_i)
	{
		final_range_i = start_range_i;
	}
	else if (final_range_i >(header_copy->n_wavelength - 1))
	{
		final_range_i = header_copy->n_wavelength - 1;
	}



	while (1)
	{
		printf("Please set the number of plot points to skip : ");
		scanf_s("%d", &n_skip_point_x_axis);
		if (n_skip_point_x_axis < 0)
		{
			printf("unallowed value\n");
			continue;
		}
		else
		{
			n_skip_point_x_axis++;
			//flush the keyboard buffer
			while (getchar() != '\n');
			break;
		}

	}


	// --------------------------------------------additional setting end -----------------------------------
	
	// ------------------------------------------ calculation loop start-----------------------------------------
	while (1)
	{


		q = 0;
		system("cls");
		// 1. propagation caculation
		wv_propagation_M = generate_full_propagation_matrix_M(wv_interface_M, thickness_set);
		if (TE_TM_mode == 3) wv_propagation_M_TM_support = generate_full_propagation_matrix_M(wv_interface_M_TM_support, thickness_set);
		
		// 2. combine propagation and interface matrix
		combine_interface_propagation_S(wv_interface_M, wv_propagation_M, thickness_set, &result);
		if (TE_TM_mode == 3)
		{
			combine_interface_propagation_S(wv_interface_M_TM_support, wv_propagation_M_TM_support, thickness_set, &result_TM_support);

			// combining TE&TM results
			combine_TE_TM_results(&result, &result_TM_support);
			
		}

		// 3. visualize (text) <------------------------------------------------------ not yet completed
		ptr_result = result;
		ptr_result = (int*)ptr_result + 5; // skip FOM
		ptr_result = (float*)ptr_result + 5; // skip FOM
		ptr_result = (float*)ptr_result + 2; // skip header
		ptr_result = (int*)ptr_result + 4; // skip header
		print_text_axis_upper("+", n_split, "wavelength");

		for (i = 0; i <= (header_copy->n_wavelength - 1); i++)
		{
			if ((i >= start_range_i)&& (i <= final_range_i))
			{
				if (i % n_skip_point_x_axis == 0)
				{
					print_text_point("*", *((float*)ptr_result), y_min, y_max, *((float*)((FCMATRIX_22*)((float*)ptr_result + 1) + 1)));
				}
			}

			ptr_result = (float*)ptr_result + 1; // wavelength
			ptr_result = (FCMATRIX_22*)ptr_result + 1; // matrix
			ptr_result = (float*)ptr_result + 3; // RTA
		}
		print_text_axis_lower("+", y_min, y_max, n_split, "Reflectance");


		print_thickness_setting(thickness_set, m_data, &o_structure, 1, 1, _UNIT, "nm");
		for (i = 1; 1 != print_thickness_setting(thickness_set, m_data, &o_structure, i, 0, _UNIT, "nm"); i++);

		// 4. thickness setting <------------------------------------------------------------ (user interface making)
	
		printf("\n\nTotal Number of Layers : %d\n", o_structure.cn_layers);
		printf("\n\nHelp : press 'h'\n");
		printf("Current Layer Number : ");
		printf("%4d%c%c%c%c", cur, 8, 8, 8, 8);


		// initialize result (void) pointer <----------------------------------------------varifying
		free(result);
		free(wv_propagation_M);
		if (TE_TM_mode == 3) free(wv_propagation_M_TM_support);


		while (1)
		{

			switch (input = _getch())
			{
			case '.':
				if (o_structure.cn_layers <= cur) break;
				cur++;
				break;

			case ',':
				if ((cur - 1) < 1) break;
				cur--;
				break;

			case '>':
				if (o_structure.cn_layers <= (cur + 10))
				{
					cur = o_structure.cn_layers;
					break;
				}
				cur += 10;
				break;

			case '<':
				if ((cur - 10) < 1) break;
				cur -= 10;
				break;

			case '=':
				thickness_set[cur - 1] += 1 * _UNIT;
				q = 1;
				break;

			case '-':
				if ((thickness_set[cur - 1] - _UNIT) <= 0.1 * _UNIT)
				{
					thickness_set[cur - 1] = 0;
					q = 1;
					break;
				}
				thickness_set[cur - 1] -= 1 * _UNIT;
				q = 1;
				break;

			case '+':
				thickness_set[cur - 1] += 10 * _UNIT;
				q = 1;
				break;

			case '_':
				if ((thickness_set[cur - 1] - 10 * _UNIT) <= 0.1 * _UNIT)
				{
					thickness_set[cur - 1] = 0;
					q = 1;
					break;
				}
				thickness_set[cur - 1] -= 10 * _UNIT;
				q = 1;
				break;

			case 'x':
				thickness_set[cur - 1] = 0;
				q = 1;
				break;

			case 'h':
				printf("\n\n");
				printf(" r : return\n");
				printf(" x : set thickness to zero\n");
				printf("\n");
				printf(" . : increase current layer number (+1)\n");
				printf(" , : decrease current layer number (-1)\n");
				printf(" shift + . : increase current layer number (+10)\n");
				printf(" shift + , : decrease current layer number (-10)\n");
				printf("\n");
				printf(" = : increase current thickness (+1 unit)\n");
				printf(" - : decrease current thickness (-1 unit)\n");
				printf(" shift + = : increase current thickness (+10 unit)\n");
				printf(" shift + - : decrease current thickness (-10 unit)\n");
				printf("\n");
				system("pause");

				q = 1;
				break;

			case 'r':
				// clear memory
				delete_all_loaded_material(ptr_A1_csv_sampled_data);
				free(wv_interface_M);
				if (TE_TM_mode == 3) free(wv_interface_M_TM_support);
				thickness_save(thickness_set);

				return;
				break;

			default:
				break;
			}

			if (q == 1) break;
			printf("%4d%c%c%c%c", cur, 8, 8, 8, 8);
		}



	}


	// ------------------------------------------ calculation loop end -----------------------------------------


	/*

	// test print
	j = 13;
	while (1)
	{
	if (ptr_A1_csv_sampled_data[j] == NULL) break;
	for (i = 0;; i++)
	{
	if ((ptr_A1_csv_sampled_data[j] + i)->prog == 0) break;
	printf("%d %g %g %g %d\n", i + 1, (ptr_A1_csv_sampled_data[j] + i)->lambda, (ptr_A1_csv_sampled_data[j] + i)->n, (ptr_A1_csv_sampled_data[j] + i)->k, (ptr_A1_csv_sampled_data[j] + i)->prog);
	}
	if ((ptr_A1_csv_sampled_data[j] + i)->prog == 0) break;
	}

	*/

}

void menu_film_optimization(void)
{
	MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS];
	OPTICAL_STRUCTURE o_structure;
	LNKP *ptr_A1_csv_sampled_data[MAXIMUM_NUMBER_OF_MATERIALS] = {}; // material data to make scaterring matrix list
	void *wv_interface_M = NULL;
	void *wv_interface_M_TM_support = NULL; // for TE+TM mode
	void *wv_propagation_M = NULL;
	void *wv_propagation_M_TM_support = NULL; // for TE+TM mode
	void *weight_function = NULL;
	void *result = NULL;
	void *result_TM_support = NULL; // for TE+TM mode
	void *ptr_result = NULL;
	float thickness_set[MAXIMUM_NUMBER_OF_LAYERS] = {};
	float maximum_thickness[MAXIMUM_NUMBER_OF_LAYERS] = {};
	float minimum_thickness[MAXIMUM_NUMBER_OF_LAYERS] = {};
	float increment[MAXIMUM_NUMBER_OF_LAYERS] = {};
	int layer_index[MAXIMUM_NUMBER_OF_LAYERS] = {};
	int n_m_repeat[MAXIMUM_NUMBER_OF_LAYERS] = {}; // the number of repeatation of increment of each layer defined by : n_m_repeat == 1 + (maximum_thickness-minimum_thickness)/increment
	
	int TE_TM_mode = 0; // for TE+TM mode





	void *result_list[MAXIMUM_NUMBER_OF_RESULTS] = { NULL, };

	float temp = 0;
	
	unsigned long long int thickness_loop_counter;
	unsigned long long int thickness_loop_counter_max;
	int n_var_th = 0;
	int i, j; //loop counter
	int c_record, c_compare; // for sorting algorithm
	void *temp_space; // for sorting algorith

	char input, cur = 1;
	int q = 0;
	int non_re_load_q = 0;

	// for text graphics
	float y_max = 100, y_min = 0;
	int n_split = 20;

	float incident_degree_angle_in_ambient;
	float starting_range = 0;
	int start_range_i = 0;
	float final_range = 0;
	int final_range_i = 0;
	int n_skip_point_x_axis = 0;

	/* header
	[int:total number of wavelength : -]
	[int:total number of layers except for substrate and ambient : -]
	[float:starting wavelength : -]
	[int:wave index from separation origin(== 0) for starting wavelength : -]
	[float:final wavelength : -]
	[int:wave index from separation origin(== 0) for final wavelength : -]
	*/
	struct header_loader {
		int n_wavelength;
		int n_layers;
		float start_wavelength;
		int start_index;
		float final_wavelength;
		int final_index;
	} *header_copy;
	
	/* structure of weight data set

	[struct weight_fnt_loader]
	[struct weight_fnt_loader]
	...
	[struct weight_fnt_loader]

	*/
	struct weight_fnt_loader {
		float wavelength;
		float weight_value;
		int prog;
	} *weight_fnt;


	/* structure of result data set
	
	[struct result_FOM_loader]
	[struct header_loader]
	[struct result_RTA_loader]
	[struct result_RTA_loader]
	...
	[struct result_RTA_loader]
		
	*/
	struct result_RTA_loader {
		float wavelength;
		FCMATRIX_22 scattering_matrix;
		float reflectance;
		float transmittance;
		float absorption;
	} *result_RTA;

	struct result_FOM_loader {
		int slot_int_1;
		int slot_int_2;
		int slot_int_3;
		int slot_int_4;
		int slot_int_5;
		float slot_float_1;
		float slot_float_2;
		float slot_float_3;
		float slot_float_4;
		float slot_float_5;
	} *result_FOM;

	struct resulting_thickness_loader {
		float thickness_set[MAXIMUM_NUMBER_OF_LAYERS];
	} *T_results;





	
	system("cls");
	// ------------------------------------------ basic setting routine start------------------------------------
	// 1. load material information
	if (0 == load_material_info(m_data)) return;

	// 2. load layer structure 
	if (0 == load_layer_structure(&o_structure)) return;

	// 3. load material information from files
	for (i = 1; i <= MAXIMUM_NUMBER_OF_MATERIALS; i++)
	{
		load_material(i, &ptr_A1_csv_sampled_data[i - 1]);
	}

	// 4. transform n+ki to n-ki
	for (i = 1; i <= MAXIMUM_NUMBER_OF_MATERIALS; i++)
	{
		transform_nk(&ptr_A1_csv_sampled_data[i - 1]);
	}

	// 5-1. TE/TM mode setting
	printf("Please set the TE/TM mode (1:TE, 2:TM, 3:TE+TM, default:TE+TM) : ");
	scanf_s("%d", &TE_TM_mode);
	//flush the keyboard buffer
	while (getchar() != '\n');

	// 5-2. incident angle setting
	printf("Please set the angle of incidence : ");
	scanf_s("%f", &incident_degree_angle_in_ambient);
	//flush the keyboard buffer
	while (getchar() != '\n');

	// 6. inteface calculation
	wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TE_Polarization);
	
	
	switch (TE_TM_mode)
	{
	case 1:
		printf("TE polarization calculation mode-----------------------");
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TE_Polarization);
		break;

	case 2:
		printf("TM polarization calculation mode-----------------------");
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TM_Polarization);
		break;

	case 3:
		printf("nonpolarization calculation mode-----------------------");
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TE_Polarization);
		wv_interface_M_TM_support = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TM_Polarization);
		break;

	default:
		printf("nonpolarization calculation mode-----------------------");
		TE_TM_mode = 3;
		wv_interface_M = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TE_Polarization);
		wv_interface_M_TM_support = generate_full_interface_matrix_M(m_data, o_structure, ptr_A1_csv_sampled_data, incident_degree_angle_in_ambient * Pi / 180.0f, TM_Polarization);
		break;
	}
	
	
	// --------------------------------------------basic setting routine end -----------------------------------
		
	// 1. weight function load
	if (0 == weight_function_load(wv_interface_M, &weight_function))
	{
		free(wv_interface_M);
		if (TE_TM_mode == 3) free(wv_interface_M_TM_support);
		return;
	}

	// 2. calculation setting
	// 1) determination of layer to change thickness

	// initialize thickness from file
	thickness_initialize(thickness_set);

	// print layer settings
	print_thickness_setting(thickness_set, m_data, &o_structure, 1, 1, _UNIT, "nm");
	for (i = 1; 1 != print_thickness_setting(thickness_set, m_data, &o_structure, i, 0, _UNIT, "nm"); i++);
	
	printf("Inputting 0 (zero) will finish the layer setting\n");
	n_var_th = 0;
	while (1)
	{
		printf("(%d) Please input the layer number to change : ", n_var_th + 1);
		scanf_s("%d", &layer_index[n_var_th]);
		//flush the keyboard buffer
		while (getchar() != '\n');
		if (layer_index[n_var_th] == 0) break;
		layer_index[n_var_th]--;
		n_var_th++;
		
	}
	if (n_var_th == 0) return;

	// check the layer number
	printf("Variable layers are as follows.\n");
	for (i = 0; i <= n_var_th - 1; i++)
	{
		printf("%d ", layer_index[i] + 1);
	}
	printf("\n");
	

	// 2) thickness limitation setting (batch setting)
	// maximum of thickness
	printf("maximum thickness batch setting (Yes : 0, No : 1, default : Yes) ? ");
	switch (revised_getche())
	{
	case'1':
		printf("\n");
		for (i = 0; i <= n_var_th - 1; i++)
		{
			printf("input the thickness of LAYER %d (%s) = ", layer_index[i] + 1, "nm");
			scanf_s("%f", &temp);
			//flush the keyboard buffer
			while (getchar() != '\n');
			maximum_thickness[layer_index[i]] = temp * _UNIT;
		}

		break;

	default: // batch setting
		printf("\n");
		printf("input the thickness (%s) = ","nm");
		scanf_s("%f", &temp);
		//flush the keyboard buffer
		while (getchar() != '\n');
		for (i = 0; i <= n_var_th - 1; i++)
		{
			maximum_thickness[layer_index[i]] = temp * _UNIT;
		}

		break;
	}

	// check the thickness of each layer
	printf("maximum thickness of variable layers are as follows.\n");
	for (i = 0; i <= n_var_th - 1; i++)
	{
		printf("%g nm ", maximum_thickness[layer_index[i]] / _UNIT);
	}
	printf("\n");



	// minimum of thickness
	printf("minimum thickness batch setting (Yes : 0, No : 1, default : Yes) ? ");
	switch (revised_getche())
	{
	case'1':
		printf("\n");
		for (i = 0; i <= n_var_th - 1; i++)
		{
			printf("input the thickness of LAYER %d (%s) = ", layer_index[i] + 1, "nm");
			scanf_s("%f", &temp);
			//flush the keyboard buffer
			while (getchar() != '\n');
			minimum_thickness[layer_index[i]] = temp * _UNIT;
		}

		break;

	default: // batch setting
		printf("\n");
		printf("input the thickness (%s) = ", "nm");
		scanf_s("%f", &temp);
		//flush the keyboard buffer
		while (getchar() != '\n');
		for (i = 0; i <= n_var_th - 1; i++)
		{
			minimum_thickness[layer_index[i]] = temp * _UNIT;
		}

		break;
	}

	// check the thickness of each layer
	printf("minimum thickness of variable layers are as follows.\n");
	for (i = 0; i <= n_var_th - 1; i++)
	{
		printf("%g nm ", minimum_thickness[layer_index[i]] / _UNIT);
	}
	printf("\n");


	// increment of thickness
	printf("increment batch setting (Yes : 0, No : 1, default : Yes) ? ");
	switch (revised_getche())
	{
	case'1':
		printf("\n");
		for (i = 0; i <= n_var_th - 1; i++)
		{
			printf("input increment of LAYER %d (%s) = ", layer_index[i] + 1, "nm");
			scanf_s("%f", &temp);
			//flush the keyboard buffer
			while (getchar() != '\n');
			increment[layer_index[i]] = temp * _UNIT;
		}

		break;

	default: // batch setting
		printf("\n");
		printf("input the thickness (%s) = ", "nm");
		scanf_s("%f", &temp);
		//flush the keyboard buffer
		while (getchar() != '\n');
		for (i = 0; i <= n_var_th - 1; i++)
		{
			increment[layer_index[i]] = temp * _UNIT;
		}

		break;
	}

	// check the thickness of each layer
	printf("increment of variable layers are as follows.\n");
	for (i = 0; i <= n_var_th - 1; i++)
	{
		printf("%g nm ", increment[layer_index[i]] / _UNIT);
	}
	printf("\n");

	// 3) maximum repeat setting for each layer
	for (i = 0; i <= n_var_th - 1; i++)
	{
		n_m_repeat[layer_index[i]] = 1 + (maximum_thickness[layer_index[i]] - minimum_thickness[layer_index[i]]) / increment[layer_index[i]];
	}
	
	// 3-1) calculation of maximum loop
	thickness_loop_counter = 1;
	for (i = 0; i <= n_var_th - 1; i++)
	{
		thickness_loop_counter *= n_m_repeat[layer_index[i]];
	}
	printf("the number of maximum calculation loop is %lld\n", thickness_loop_counter);
	printf("start (yes : 1, no : the other) ?");
	switch (revised_getche())
	{
	case '1':
		break;
	default:
		return;
		break;
	}
	thickness_loop_counter_max = thickness_loop_counter;
	system("cls");
	// ------------------------------------------ calculation loop start-----------------------------------------


	header_copy = (struct header_loader*)wv_interface_M;
	c_record = 0; // variable for the data ordering
	for (thickness_loop_counter = 0;
		0 != thickness_auto_setter(layer_index, minimum_thickness, n_m_repeat, increment, thickness_set, n_var_th, thickness_loop_counter);
		thickness_loop_counter++)
	{
		
		// 1. propagation caculation
		wv_propagation_M = generate_full_propagation_matrix_M(wv_interface_M, thickness_set);
		if (TE_TM_mode == 3) wv_propagation_M_TM_support = generate_full_propagation_matrix_M(wv_interface_M_TM_support, thickness_set);


		// 2. combine propagation and interface matrix
		combine_interface_propagation_S(wv_interface_M, wv_propagation_M, thickness_set, &result);
		if (TE_TM_mode == 3)
		{
			combine_interface_propagation_S(wv_interface_M_TM_support, wv_propagation_M_TM_support, thickness_set, &result_TM_support);

			// combining TE&TM results
			combine_TE_TM_results(&result, &result_TM_support);
		}


		// 3. preparation for FOM
		ptr_result = result;
		result_FOM = (struct result_FOM_loader*)ptr_result;
		ptr_result = (struct result_FOM_loader*)ptr_result + 1;
		ptr_result = (struct header_loader*)ptr_result + 1;
		result_RTA = (struct result_RTA_loader*)ptr_result;
		weight_fnt = (struct weight_fnt_loader*)weight_function;
		


		// 4. calculate FOM and selective recording (in case of reflectance)
		// 4-1. calculate FOM
		for (i = 1; i <= header_copy->n_wavelength; i++)
		{
			result_FOM->slot_float_1 += result_RTA->reflectance * weight_fnt->weight_value;
			result_RTA = result_RTA + 1;
			weight_fnt = weight_fnt + 1;
		}

		// 4-2. selective recording
		if (c_record < MAXIMUM_NUMBER_OF_RESULTS)
		{
			c_compare = c_record - 1;
			result_list[c_record] = result;

			// comparing process
			while (c_compare != -1)
			{
				if (result_FOM->slot_float_1 < ((struct result_FOM_loader*)result_list[c_compare])->slot_float_1)
				{
					// exchange if FOM is smaller
					temp_space = result_list[c_compare];
					result_list[c_compare] = result_list[c_compare + 1];
					result_list[c_compare + 1] = temp_space;
					c_compare--;
				}
				else
				{
					// stop exchanging if FOM is bigger
					break;
				}
			}
			c_record++;
		}
		else
		{
			c_compare = c_record - 1;
			if (result_FOM->slot_float_1 < ((struct result_FOM_loader*)result_list[c_compare])->slot_float_1)
			{
				free(result_list[c_compare]);
				result_list[c_compare] = result;
				c_compare--;

				// comparing process
				while (c_compare != -1)
				{
					if (result_FOM->slot_float_1 < ((struct result_FOM_loader*)result_list[c_compare])->slot_float_1)
					{
						// exchange if FOM is smaller
						temp_space = result_list[c_compare];
						result_list[c_compare] = result_list[c_compare + 1];
						result_list[c_compare + 1] = temp_space;
						c_compare--;
					}
					else
					{
						// stop exchanging if FOM is bigger
						break;
					}
				}

			}
			else
			{
				// remove useless data set
				free(result);
			}

		}
		
		free(wv_propagation_M);
		if (TE_TM_mode == 3) free(wv_propagation_M_TM_support);
		
		// calculation process visualization
		if (thickness_loop_counter % 10000 == 0)
		{
			printf("current loop : %lld / %lld (%lld)\n", thickness_loop_counter, thickness_loop_counter_max, (thickness_loop_counter_max - thickness_loop_counter) / 10000);
		}

	

	}
	

	printf("calculation finished\n");
	system("pause");
	// ------------------------------------------ calculation loop end-----------------------------------------

	
	// ------------------------------------------ visualization setting -----------------------------------------------
	system("cls");

	// 1. visualization option (range and resolution)
	header_copy = (struct header_loader*)wv_interface_M;
	printf("wavelength range : %7.2f %s ~ %7.2f %s\n", header_copy->start_wavelength / _UNIT, "nm", header_copy->final_wavelength / _UNIT, "nm");
	printf("Please set the starting range (%s) : ", "nm");
	scanf_s("%f", &starting_range);
	//flush the keyboard buffer
	while (getchar() != '\n');
	start_range_i = (int)((header_copy->n_wavelength - 1) * (starting_range * _UNIT - header_copy->start_wavelength) / (header_copy->final_wavelength - header_copy->start_wavelength));

	if (start_range_i < 0)
	{
		start_range_i = 0;
	}
	else if (start_range_i >(header_copy->n_wavelength - 1))
	{
		start_range_i = header_copy->n_wavelength - 1;
	}

	printf("Please set the final range (%s) : ", "nm");
	scanf_s("%f", &final_range);
	//flush the keyboard buffer
	while (getchar() != '\n');
	final_range_i = (int)((header_copy->n_wavelength - 1) * (final_range * _UNIT - header_copy->start_wavelength) / (header_copy->final_wavelength - header_copy->start_wavelength));

	if (final_range_i < start_range_i)
	{
		final_range_i = start_range_i;
	}
	else if (final_range_i >(header_copy->n_wavelength - 1))
	{
		final_range_i = header_copy->n_wavelength - 1;
	}



	while (1)
	{
		printf("Please set the number of plot points to skip : ");
		scanf_s("%d", &n_skip_point_x_axis);
		if (n_skip_point_x_axis < 0)
		{
			printf("unallowed value\n");
			continue;
		}
		else
		{
			n_skip_point_x_axis++;
			//flush the keyboard buffer
			while (getchar() != '\n');
			break;
		}

	}
		
	// ------------------------------------------ visualization setting end -----------------------------------------------
	cur = 0;
	while (1)
	{
		non_re_load_q = 1;

		system("cls");
		printf("RESULT NUMBER #%02d\n", cur + 1);
		printf("figure of merit : %f\n", ((struct result_FOM_loader*)result_list[cur])->slot_float_1);
		// 1. thickness initialize
		T_results = (struct resulting_thickness_loader*)((struct result_RTA_loader*)((struct header_loader*)((struct result_FOM_loader*)result_list[cur] + 1) + 1) + header_copy->n_wavelength);

		// 2. propagation caculation
		wv_propagation_M = generate_full_propagation_matrix_M(wv_interface_M, T_results->thickness_set);
		if(TE_TM_mode == 3) wv_propagation_M_TM_support = generate_full_propagation_matrix_M(wv_interface_M_TM_support, T_results->thickness_set);

		// 3. combine propagation and interface matrix
		combine_interface_propagation_S(wv_interface_M, wv_propagation_M, T_results->thickness_set, &result);
		if (TE_TM_mode == 3)
		{
			combine_interface_propagation_S(wv_interface_M_TM_support, wv_propagation_M_TM_support, T_results->thickness_set, &result_TM_support);

			// combining TE&TM results
			combine_TE_TM_results(&result, &result_TM_support);

		}

		// 3. visualize (text) <------------------------------------------------------ not yet completed
		ptr_result = result;
		ptr_result = (int*)ptr_result + 5; // skip FOM
		ptr_result = (float*)ptr_result + 5; // skip FOM
		ptr_result = (float*)ptr_result + 2; // skip header
		ptr_result = (int*)ptr_result + 4; // skip header
		print_text_axis_upper("+", n_split, "wavelength");

		for (i = 0; i <= (header_copy->n_wavelength - 1); i++)
		{
			if ((i >= start_range_i) && (i <= final_range_i))
			{
				if (i % n_skip_point_x_axis == 0)
				{
					print_text_point("*", *((float*)ptr_result), y_min, y_max, *((float*)((FCMATRIX_22*)((float*)ptr_result + 1) + 1)));
				}
			}

			ptr_result = (float*)ptr_result + 1; // wavelength
			ptr_result = (FCMATRIX_22*)ptr_result + 1; // matrix
			ptr_result = (float*)ptr_result + 3; // RTA
		}
		print_text_axis_lower("+", y_min, y_max, n_split, "Reflectance");


		print_thickness_setting(T_results->thickness_set, m_data, &o_structure, 1, 1, _UNIT, "nm");
		for (i = 1; 1 != print_thickness_setting(T_results->thickness_set, m_data, &o_structure, i, 0, _UNIT, "nm"); i++);


		// initialize result (void) pointer <----------------------------------------------varifying
		free(result);
		free(wv_propagation_M);
		if (TE_TM_mode == 3) free(wv_propagation_M_TM_support);

		printf("next result : . / previous result : , / quit : q\n");
		while (1)
		{
			switch (_getch())
			{
			case '.':
				if (result_list[cur + 1] == NULL)
				{
					non_re_load_q = 0;
					break;
				}
				if (cur + 1 >= MAXIMUM_NUMBER_OF_RESULTS)
				{
					non_re_load_q = 0;
					break;
				}
				cur++;
				non_re_load_q = 1;
				break;

			case ',':
				if (cur - 1 < 0)
				{
					non_re_load_q = 0;
					break;
				}
				cur--;
				non_re_load_q = 1;
				break;

			case 'q':
				q = 1;
				break;

			default:

				break;
			}
			if (non_re_load_q == 1) break;
			if (q == 1) break;
		}
		
		if (q == 1) break;
	}


	


	printf("optimization finished, results will be saved in file\n");
	system("pause");

	// 1. save results----------------------------------------will be realized (as CSV format)

	save_results(&o_structure, m_data, result_list);


	// 2. clear result memoery
	for (i = 1; i <= MAXIMUM_NUMBER_OF_RESULTS; i++)
	{
		free(result_list[i - 1]);
	}


	// ------------------------------------------------------------------------------------clear memory
	delete_all_loaded_material(ptr_A1_csv_sampled_data);
	free(wv_interface_M);
	if (TE_TM_mode == 3) free(wv_interface_M_TM_support);
	free(weight_function);
}


