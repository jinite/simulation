#include <stdio.h>
#include "setup.h"
#include "linked_list.h"

void print_structure(void)
{
	printf("\n");
	printf("|------------------------------------------------------------------|\n");
	printf("| layers :  SUB       L1   L2   ...  Ln-1  Ln      AMB             |\n");
	printf("|                   |    |    |     |    |    |                    |\n");
	printf("|                   |    |    |     |    |    |      incidence     |\n");
	printf("|                   |    |    |     |    |    |      <-----        |\n");
	printf("|                   |    |    |     |    |    |                    |\n");
	printf("|  transmittance    |    |    |     |    |    |                    |\n");
	printf("|         <-----    |    |    | ... |    |    |                    |\n");
	printf("|                   |    |    |     |    |    |                    |\n");
	printf("|                   |    |    |     |    |    |                    |\n");
	printf("|                   |    |    |     |    |    |                    |\n");
	printf("|                   |    |    |     |    |    |      reflectance   |\n");
	printf("|                   |    |    |     |    |    |      ----->        |\n");
	printf("|                   |    |    |     |    |    |                    |\n");
	printf("|------------------------------------------------------------------|\n");
	printf("\n");
}

void print_current_MACRO_SETTING(void)
{
	printf("\n");
	printf("WAVELENGTH_SEPARATION = %g (m)\n", WAVELENGTH_SEPARATION);
	printf("MAXIMUM_NUMBER_OF_MATERIALS = %d\n", MAXIMUM_NUMBER_OF_MATERIALS);
	printf("MAXIMUM_NUMBER_OF_LAYERS = %d\n", MAXIMUM_NUMBER_OF_LAYERS);
	printf("MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING = %d\n", MAXIMUM_LENGTH_OF_RAW_AND_SAMPLING);
	printf("SETTINGS_FILE_NAME = %s\n", SETTINGS_FILE_NAME);
	printf("MATERIAL_FILE_NAME = %s\n", MATERIAL_FILE_NAME);
	printf("\n");
}


// print material settings from material file
void print_material_settings(void)
{
	FILE *f_in;
	int m_mat_number;
	int i; // loop counter
	MATERIAL_DATA_INFO buffer;


	fopen_s(&f_in, MATERIAL_FILE_NAME, "rb");
	if (f_in == NULL)
	{
		printf("\n===============================\n");
		printf("No %s file\n", MATERIAL_FILE_NAME);
		printf("\n===============================\n");
		return;
	}
	
	fread(&m_mat_number, sizeof(int), 1, f_in);

	printf("\n===============================\n");
	printf("material %3s : (%30s) %10s ~ %10s (%6s)\n", "Num", "comments", "range1", "range2", "split");
	for (i = 1; i <= m_mat_number; i++)
	{
		fread(&buffer, sizeof(MATERIAL_DATA_INFO), 1, f_in);
		if (buffer.activation == 1)
		{
			printf("material %3d : (%30s) %10g ~ %10g (%6d)\n",i,buffer.comment,buffer.range_1,buffer.range_2,buffer.n_sampling);
		}
	}
	printf("\n===============================\n");
	
	fclose(f_in);
	
	printf("\n");
	
}


// print layer information (linked list)
void layer_print(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], int ambient, int substrate, LINKED_LIST *p_init)
{
	LINKED_LIST *ptr = NULL;
	int i = 0;

	if ((ambient == 0) || (substrate == 0))
	{
		printf("Please set ambient and substrate material first");
		return;
	}
	
	printf("============Current Layer Structure===========\n");
	printf("Substrate : %30s\n", m_data[substrate - 1].comment);

	for (ptr = p_init; ptr != NULL; ptr = ptr->next)
	{
		i++;
		printf("Layer%4d : %30s\n", i, m_data[ptr->prpty.mat_number - 1].comment);
	}
	
	printf("Ambient   : %30s\n", m_data[ambient - 1].comment);
	printf("==============================================\n");

}

// print general layers
void layer_print_gerneral(MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], LINKED_LIST *p_init, const char *description)
{
	LINKED_LIST *ptr = NULL;
	int i = 0;

	printf("============%s===========\n", description);

	for (ptr = p_init; ptr != NULL; ptr = ptr->next)
	{
		i++;
		printf("Layer%4d : %30s\n", i, m_data[ptr->prpty.mat_number - 1].comment);
	}

	printf("==============================================\n");


}

// print thickness settings, pages means current page (15 layers per page), upper_bar : 1 = print upper bar only, 0 = print layer info only, return value 0 = fail to print, 1 = found ambient layer, 2 = normal situation
int print_thickness_setting(float thickness_set[MAXIMUM_NUMBER_OF_LAYERS], MATERIAL_DATA_INFO m_data[MAXIMUM_NUMBER_OF_MATERIALS], OPTICAL_STRUCTURE *o_structure, int pages, int upper_bar, float unit, const char *unit_char)
{
	int i;
	int result = 2;
	int n_print_layers = 15; // = multiples of 3

	// exclude improper page printing
	if ((n_print_layers * (pages - 1)) >= (o_structure->cn_layers + 2))
	{
		return 0;
	}
	if (pages <= 0)
	{
		return 0;
	}

	// upper bar
	printf(":|-------------------------------------------------|:");
	printf(":|-------------------------------------------------|:");
	printf(":|-------------------------------------------------|:");
	printf("\n");
	if (upper_bar == 1)
	{

		printf(":| ### : %30s     THK %s |:", "material comments", unit_char);
		printf(":| ### : %30s     THK %s |:", "material comments", unit_char);
		printf(":| ### : %30s     THK %s |:", "material comments", unit_char);
		printf("\n");
		printf(":|-------------------------------------------------|:");
		printf(":|-------------------------------------------------|:");
		printf(":|-------------------------------------------------|:");
		printf("\n");
	}
	else
	{

		for (i = 1; i <= n_print_layers / 3; i++)
		{
			// 1. the first column
			if ((pages == 1) && (i == 1))
			{
				// substrate information
				printf(":| SUB : %30s     inf.%s |:", m_data[o_structure->substrate - 1].comment, unit_char);
			}
			else
			{
				if (pages == 1)
				{
					if ((i - 2) == o_structure->cn_layers)
					{
						// ambient information
						printf(":| AMB : %30s     inf.%s |:", m_data[o_structure->ambient - 1].comment, unit_char);
						result = 1;
					}
					else
					{
						if (m_data[o_structure->layer[i - 2] - 1].activation == 1)
						{
							printf(":| %03d : %30s %7.2f %s |:", i - 1, m_data[o_structure->layer[i - 2] - 1].comment, thickness_set[i - 2] / unit, unit_char);
						}
						else
						{
							printf(":| %03d : %30s %7s %s |:", i - 1, " ", " ", unit_char);
						}
					}
				}
				else
				{
					if ((i - 2 + (pages - 1) * n_print_layers) == o_structure->cn_layers)
					{
						// ambient information
						printf(":| AMB : %30s     inf.%s |:", m_data[o_structure->ambient - 1].comment, unit_char);
						result = 1;
					}
					else
					{
						if (m_data[o_structure->layer[i - 2 + (pages - 1) * n_print_layers] - 1].activation == 1)
						{
							printf(":| %03d : %30s %7.2f %s |:", i - 1 + (pages - 1) * n_print_layers, m_data[o_structure->layer[i - 2 + (pages - 1) * n_print_layers] - 1].comment, thickness_set[i - 2 + (pages - 1) * n_print_layers] / unit, unit_char);
						}
						else
						{
							printf(":| %03d : %30s %7s %s |:", i - 1 + (pages - 1) * n_print_layers, " ", " ", unit_char);

						}
					}

				}

			}

			// 2. the second column
			if ((i - 2 + (n_print_layers / 3) + (pages - 1) * n_print_layers) == o_structure->cn_layers)
			{
				// ambient information
				printf(":| AMB : %30s     inf.%s |:", m_data[o_structure->ambient - 1].comment, unit_char);
				result = 1;
			}
			else
			{
				if (m_data[o_structure->layer[i - 2 + (n_print_layers / 3) + (pages - 1) * n_print_layers] - 1].activation == 1)
				{
					printf(":| %03d : %30s %7.2f %s |:", i - 1 + (n_print_layers / 3) + (pages - 1) * n_print_layers, m_data[o_structure->layer[i - 2 + (n_print_layers / 3) + (pages - 1) * n_print_layers] - 1].comment, thickness_set[i - 2 + (n_print_layers / 3) + (pages - 1) * n_print_layers] / unit, unit_char);
				}
				else
				{
					printf(":| %03d : %30s %7s %s |:", i - 1 + (n_print_layers / 3) + (pages - 1) * n_print_layers, " ", " ", unit_char);
				}
			}

			// 3. the third column
			if ((i - 2 + 2 * (n_print_layers / 3) + (pages - 1) * n_print_layers) == o_structure->cn_layers)
			{
				// ambient information
				printf(":| AMB : %30s     inf.%s |:", m_data[o_structure->ambient - 1].comment, unit_char);
				result = 1;
			}
			else
			{
				if (m_data[o_structure->layer[i - 2 + 2 * (n_print_layers / 3) + (pages - 1) * n_print_layers] - 1].activation == 1)
				{
					printf(":| %03d : %30s %7.2f %s |:", i - 1 + 2 * (n_print_layers / 3) + (pages - 1) * n_print_layers, m_data[o_structure->layer[i - 2 + 2 * (n_print_layers / 3) + (pages - 1) * n_print_layers] - 1].comment, thickness_set[i - 2 + 2 * (n_print_layers / 3) + (pages - 1) * n_print_layers] / unit, unit_char);
				}
				else
				{
					printf(":| %03d : %30s %7s %s |:", i - 1 + 2 * (n_print_layers / 3) + (pages - 1) * n_print_layers, " ", " ", unit_char);
				}
			}

			printf("\n");
		}

		printf(":|-------------------------------------------------|:");
		printf(":|-------------------------------------------------|:");
		printf(":|-------------------------------------------------|:");
		printf("\n");

	}

	return result;
}
