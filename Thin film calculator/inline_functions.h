#pragma once



// generate full propagation matrix (wave transfer matrix)
void *generate_full_propagation_matrix_M(void *full_interface_info_M, float thickness_set[MAXIMUM_NUMBER_OF_LAYERS])
{
	/* > propagation matrix field structure
	[datatype:explanation:data index]

	w1 == 0
	wn == n - 1



	<header>
	not neccessary

	<body>
	[float:wavelength:w1]
	[FCMATRIX_22:propagation matrix M for final layer:-]
	[FCMATRIX_22:propagation matrix M:-]
	...
	[FCMATRIX_22:propagation matrix M for first layer:-]

	[float:wavelength:w2]
	[FCMATRIX_22:propagation matrix M for final layer:-]
	[FCMATRIX_22:propagation matrix M:-]
	...
	[FCMATRIX_22:propagation matrix M for first layer:-]

	...
	...

	[float:wavelength:wn]
	[FCMATRIX_22:propagation matrix M for final layer:-]
	[FCMATRIX_22:propagation matrix M:-]
	...
	[FCMATRIX_22:propagation matrix M for first layer:-]

	*/

	void *p0 = full_interface_info_M;

	void *ptr_M_init = NULL;
	void *p1;

	int i, j; // loop counter
	float current_wavelength;
	void *matrix_temp_22 = fc_matrix_generation(2, 2);

	struct HEADER_LOADER {
		int total_n_wavelength;
		int total_n_layers;
		float starting_wavelength;
		int starting_index;
		float final_wavelength;
		int final_index;
	} *header_loader;

	struct STARTING_INDEX_MAT_DATA_SET {
		int list[MAXIMUM_NUMBER_OF_MATERIALS];
	} *starting_index_mat_data_set;

	struct NK_COSINE_LOADER {
		FLOAT_COMPLEX nk;
		FLOAT_COMPLEX cos;
	} *nk_cosine_value_loader;

	// load header of full_interface_info_M
	header_loader = (struct HEADER_LOADER*)p0;
	p0 = (struct HEADER_LOADER*)p0 + 1;

	// load material starting index of full_interface_info_M
	starting_index_mat_data_set = (struct STARTING_INDEX_MAT_DATA_SET*)p0;
	p0 = (struct STARTING_INDEX_MAT_DATA_SET*)p0 + 1;


	// make propagation matrix space
	/*
	header_loader->total_n_wavelength * sizeof(float) : wavelength space
	header_loader->total_n_layers * header_loader->total_n_wavelength * sizeof(FCMATRIX_22) : matrix space
	*/
	ptr_M_init = malloc(
		header_loader->total_n_wavelength * sizeof(float) +
		header_loader->total_n_layers * header_loader->total_n_wavelength * sizeof(FCMATRIX_22)
	);

	p1 = ptr_M_init;
	for (j = 0; j <= header_loader->total_n_wavelength - 1; j++)
	{
		// save the current wavelength
		*((float *)p1) = wavelength_decoder(j + header_loader->starting_index);
		current_wavelength = *((float *)p1);
		p1 = (float *)p1 + 1;

		// skip wavelength
		p0 = (float *)p0 + 1;

		// skip the ambient information
		p0 = (struct NK_COSINE_LOADER *)p0 + 1;

		// skip the first inteface information
		p0 = (FCMATRIX_22 *)p0 + 1;


		if (header_loader->total_n_layers == 0)
		{
			// do nothing
		}
		else
		{

			for (i = 0; i <= header_loader->total_n_layers - 1; i++)
			{
				// load nk, cosine
				nk_cosine_value_loader = (struct NK_COSINE_LOADER *)p0;
				p0 = (struct NK_COSINE_LOADER *)p0 + 1;
				p0 = (FCMATRIX_22 *)p0 + 1;

				// calculation
				wv_propa_M(nk_cosine_value_loader->nk, nk_cosine_value_loader->cos, thickness_set[header_loader->total_n_layers - (i + 1)], current_wavelength, matrix_temp_22);

				*((FCMATRIX_22 *)p1) = *(FCMATRIX_22 *)((int *)matrix_temp_22 + 2);
				p1 = (FCMATRIX_22 *)p1 + 1;

			}

		}

		// skip the substrate information
		p0 = (struct NK_COSINE_LOADER *)p0 + 1;

	}


	free(matrix_temp_22);

	return ptr_M_init;

}




// combine interface and propagation matrix and the result is scattering matrix
void combine_interface_propagation_S(void *wv_interface_M, void *wv_propagation_M, float thickness_set[MAXIMUM_NUMBER_OF_LAYERS], void **result)
{
	/* > result matrix field structure
	[datatype:explanation:data index]

	<figure of merit>
	[int:program:storage1]
	[int:program:storage2]
	[int:program:storage3]
	[int:program:storage4]
	[int:program:storage5]
	[float:Figure of Merit:storage1]
	[float:Figure of Merit:storage2]
	[float:Figure of Merit:storage3]
	[float:Figure of Merit:storage4]
	[float:Figure of Merit:storage5]

	<header>
	[int:total number of wavelength:-]
	[int:total number of layers except for substrate and ambient:-]
	[float : starting wavelength:-]
	[int : wave index from separation origin (== 0) for starting wavelength :-]
	[float : final wavelength:-]
	[int : wave index from separation origin (== 0) for final wavelength :-]



	<body>
	[float:wavelength:w1]
	[FCMATRIX_22:resulting scattering matrix for w1:-]
	[float:reflectacne(%) for w1:-]
	[float:transmittance(%) for w1:-]
	[float:absorption(%) for w1:-]

	[float:wavelength:w2]
	[FCMATRIX_22:resulting scattering matrix for w2:-]
	[float:reflectacne(%) for w2:-]
	[float:transmittance(%) for w2:-]
	[float:absorption(%) for w2:-]

	...

	[float:wavelength:wn]
	[FCMATRIX_22:resulting scattering matrix for wn:-]
	[float:reflectacne(%) for wn:-]
	[float:transmittance(%) for wn:-]
	[float:absorption(%) for wn:-]


	<thickness information>
	[float:thickness info of layer 1:-]
	[float:thickness info of layer 2:-]
	...
	[float:thickness info of layer n:-]

	*/


	void *p0 = wv_interface_M;
	void *p1 = wv_propagation_M;
	void *p_result_init = NULL;
	void *p_result_writer = NULL;

	FLOAT_COMPLEX *ambient_nk = NULL; //for transmittance calculation
	FLOAT_COMPLEX *ambient_cos = NULL; //for transmittance calculation
	FLOAT_COMPLEX *substrate_nk = NULL; //for transmittance calculation
	FLOAT_COMPLEX *substrate_cos = NULL; //for transmittance calculation

	int i, j; // loop counter

	float principal_light_intensity = 1;

	FCMATRIX_22 cal_tester; // for calculation quit if the propagated wave is almost attenuated.

	struct HEADER_LOADER {
		int total_n_wavelength;
		int total_n_layers;
		float starting_wavelength;
		int starting_index;
		float final_wavelength;
		int final_index;
	} *header_loader;

	struct STARTING_INDEX_MAT_DATA_SET {
		int list[MAXIMUM_NUMBER_OF_MATERIALS];
	} *starting_index_mat_data_set;

	struct RTA {
		FCMATRIX_22 S_matrix;
		float reflectance;
		float transmittance;
		float absorption;
	};

	// load header of full_interface_info_M
	header_loader = (struct HEADER_LOADER*)p0;
	p0 = (struct HEADER_LOADER*)p0 + 1;
	p0 = (struct STARTING_INDEX_MAT_DATA_SET*)p0 + 1;


	// result S matrix field setting
	/*
	5 * sizeof(int) : program storage
	5 * sizeof(float) : figure of merit storage
	sizeof(struct HEADER_LOADER) : header space
	header_loader->total_n_wavelength * sizeof(float) : wavelength space
	header_loader->total_n_wavelength * sizeof(FCMATRIX_22) : S matrix space
	header_loader->total_n_wavelength * 3 * sizeof(float) : reflectance, transmittance, absorpation space
	sizeof(float) * MAXIMUM_NUMBER_OF_LAYERS :thickness information space
	*/
	p_result_init = malloc(
		5 * sizeof(int) +
		5 * sizeof(float) +
		sizeof(struct HEADER_LOADER) +
		header_loader->total_n_wavelength * sizeof(float) +
		header_loader->total_n_wavelength * sizeof(FCMATRIX_22) +
		header_loader->total_n_wavelength * 3 * sizeof(float) +
		sizeof(float) * MAXIMUM_NUMBER_OF_LAYERS
	);

	p_result_writer = p_result_init;

	// program storage initialization
	*((int*)p_result_writer) = 0;
	p_result_writer = (int*)p_result_writer + 1;
	*((int*)p_result_writer) = 0;
	p_result_writer = (int*)p_result_writer + 1;
	*((int*)p_result_writer) = 0;
	p_result_writer = (int*)p_result_writer + 1;
	*((int*)p_result_writer) = 0;
	p_result_writer = (int*)p_result_writer + 1;
	*((int*)p_result_writer) = 0;
	p_result_writer = (int*)p_result_writer + 1;

	// Figure of Merit storage initialization
	*((float*)p_result_writer) = 0;
	p_result_writer = (float*)p_result_writer + 1;
	*((float*)p_result_writer) = 0;
	p_result_writer = (float*)p_result_writer + 1;
	*((float*)p_result_writer) = 0;
	p_result_writer = (float*)p_result_writer + 1;
	*((float*)p_result_writer) = 0;
	p_result_writer = (float*)p_result_writer + 1;
	*((float*)p_result_writer) = 0;
	p_result_writer = (float*)p_result_writer + 1;

	// header
	*((struct HEADER_LOADER*)p_result_writer) = *header_loader;
	p_result_writer = (struct HEADER_LOADER*)p_result_writer + 1;

	// body
	for (j = 0; j <= header_loader->total_n_wavelength - 1; j++)
	{
		// initialize light intensity for each wavelength
		principal_light_intensity = 1;

		// save the current wavelength
		*((float *)p_result_writer) = wavelength_decoder(j + header_loader->starting_index);
		p_result_writer = (float *)p_result_writer + 1;

		// skip unneccessary information
		p0 = (float*)p0 + 1; // wavelength
		ambient_nk = (FLOAT_COMPLEX*)p0; // save ambient nk address for this wavelength
		ambient_cos = (FLOAT_COMPLEX*)p0 + 1; // save ambient cosine address for this wavelength
		p0 = (FLOAT_COMPLEX*)p0 + 2; // nk,cosine
		p1 = (float*)p1 + 1; // wavelength

							 // input first matrix M
		*(FCMATRIX_22*)p_result_writer = *((FCMATRIX_22*)p0);
		p0 = (FCMATRIX_22*)p0 + 1;
		if (header_loader->total_n_layers == 0)
		{
			substrate_nk = (FLOAT_COMPLEX*)p0; // save substrate nk address for this wavelength
			substrate_cos = (FLOAT_COMPLEX*)p0 + 1; // save substrate cosine address for this wavelength
		}
		p0 = (FLOAT_COMPLEX*)p0 + 2; // nk,cosine


		for (i = 0; i <= header_loader->total_n_layers - 1; i++)
		{
			cal_tester = fcm_product_22((FCMATRIX_22*)p1, (FCMATRIX_22*)p_result_writer);
			principal_light_intensity *= powf(fc_modulus(((FCMATRIX_22*)p1)->a), 2); // save the principal light intensity

																					 /*
																					 If the light reach optical penetration depth,
																					 reflectance calculation will stop at that material and consider the material
																					 at optical penetration depth as a substrate.
																					 This process is neccessary because high Im(N) makes the repeatedly multiplied small element
																					 that can cause the denormalized value (value smaller than limitation) for floating point number.
																					 */
			if (principal_light_intensity < REFLECTED_WAVE_PENETRATION_INTENSITY)
			{
				// pointer move
				p0 = (FCMATRIX_22*)p0 + 1; // interface matrix

										   // consider the material at optical penetration depth as a substrate
				substrate_nk = (FLOAT_COMPLEX*)p0; // save substrate nk address for this wavelength
				substrate_cos = (FLOAT_COMPLEX*)p0 + 1; // save substrate cosine address for this wavelength

				p0 = (FLOAT_COMPLEX*)p0 + 2; // nk, cosine
				p1 = (FCMATRIX_22*)p1 + 1; // propagation matrix


										   // pointer jump until the next wavelength of p0, p1 dataset
				for (i = i + 1; i <= header_loader->total_n_layers - 1; i++)
				{
					p0 = (FCMATRIX_22*)p0 + 1; // interface matrix
					p0 = (FLOAT_COMPLEX*)p0 + 2; // nk, cosine
					p1 = (FCMATRIX_22*)p1 + 1; // propagation matrix
				}
				break;
			}

			*((FCMATRIX_22*)p_result_writer) = cal_tester;
			*((FCMATRIX_22*)p_result_writer) = fcm_product_22((FCMATRIX_22*)p0, (FCMATRIX_22*)p_result_writer);

			// pointer move
			p0 = (FCMATRIX_22*)p0 + 1; // interface matrix
			if (i == header_loader->total_n_layers - 1)
			{
				substrate_nk = (FLOAT_COMPLEX*)p0; // save substrate nk address for this wavelength
				substrate_cos = (FLOAT_COMPLEX*)p0 + 1; // save substrate cosine address for this wavelength
			}

			p0 = (FLOAT_COMPLEX*)p0 + 2; // nk, cosine
			p1 = (FCMATRIX_22*)p1 + 1; // propagation matrix
		}




		// write S matrix results
		SM_transform_22((FCMATRIX_22*)p_result_writer, (FCMATRIX_22*)p_result_writer);

		// reflecatance(%)
		((struct RTA*)p_result_writer)->reflectance = powf(fc_modulus(((struct RTA*)p_result_writer)->S_matrix.c), 2) * 100;

		// transmittance(%)
		if (principal_light_intensity < TRANSMITTED_WAVE_PENETRATION_INTENSITY) // to remove error value caused by significant figure
		{
			((struct RTA*)p_result_writer)->transmittance = 0;
		}
		else // I am not sure that the transmittance equation is right
		{
			((struct RTA*)p_result_writer)->transmittance = ((substrate_nk->re * substrate_cos->re) / (ambient_nk->re * ambient_cos->re)) * powf(fc_modulus(((struct RTA*)p_result_writer)->S_matrix.a), 2) * 100;
		}

		// absorption(%)
		((struct RTA*)p_result_writer)->absorption = 100 - (((struct RTA*)p_result_writer)->transmittance + ((struct RTA*)p_result_writer)->reflectance);

		// move pointer
		p_result_writer = (struct RTA*)p_result_writer + 1;

	}

	// save the thickness information
	for (i = 1; i <= MAXIMUM_NUMBER_OF_LAYERS; i++)
	{
		*((float*)p_result_writer) = thickness_set[i - 1];
		p_result_writer = (float*)p_result_writer + 1;
	}



	*result = p_result_init;

}

// combining result_TE and result_TM. The combined result is saved in result_TE and result_TM will be removed
void combine_TE_TM_results(void **result_TE, void **result_TM)
{
	/* > TE+TM mode result matrix field structure
	[datatype:explanation:data index]

	<figure of merit>
	[int:program:storage1]
	[int:program:storage2]
	[int:program:storage3]
	[int:program:storage4]
	[int:program:storage5]
	[float:Figure of Merit:storage1]
	[float:Figure of Merit:storage2]
	[float:Figure of Merit:storage3]
	[float:Figure of Merit:storage4]
	[float:Figure of Merit:storage5]

	<header>
	[int:total number of wavelength:-]
	[int:total number of layers except for substrate and ambient:-]
	[float : starting wavelength:-]
	[int : wave index from separation origin (== 0) for starting wavelength :-]
	[float : final wavelength:-]
	[int : wave index from separation origin (== 0) for final wavelength :-]



	<body>
	[float:wavelength:w1]
	[struct RTA_field:TE mode result:-]
	[struct RTA_field:TM mode result:-]
	[float:empty space for format consistency:-]
	[float:empty space for format consistency:-]
	[struct RTA_field:total result:-]

	[float:wavelength:w2]
	[struct RTA_field:TE mode result:-]
	[struct RTA_field:TM mode result:-]
	[float:empty space for format consistency:-]
	[float:empty space for format consistency:-]
	[struct RTA_field:total result:-]

	...

	[float:wavelength:wn]
	[struct RTA_field:TE mode result:-]
	[struct RTA_field:TM mode result:-]
	[float:empty space for format consistency:-]
	[float:empty space for format consistency:-]
	[struct RTA_field:total result:-]

	<thickness information>
	[float:thickness info of layer 1:-]
	[float:thickness info of layer 2:-]
	...
	[float:thickness info of layer n:-]

	*/
	
	void *ptr_TE = NULL;
	void *ptr_TM = NULL;

	int i;

	// define struct and header field and data field
	struct FOM_field {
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
	};
	struct HEAD_field {
		int n_wavelength;
		int n_layers;
		float start_wv;
		int start_i;
		float final_wv;
		int final_i;
	} *header = (struct HEAD_field*)((struct FOM_field*)(*result_TE) + 1);
	struct RTA_field {
		float reflectance;
		float transmittance;
		float absorption;
	};
	struct data_field {
		float wavelength;
		FCMATRIX_22 scattering;
		struct RTA_field prop;
	};
	struct result_data_field {
		float wavelength;
		struct RTA_field TE_prop;
		struct RTA_field TM_prop;
		float empty[2];
		struct RTA_field TOTAL_prop;
	};

	
	// pointer initialize
	ptr_TE = *result_TE;
	ptr_TM = *result_TM;
	
	// move pointer
	ptr_TE = (struct FOM_field*)ptr_TE + 1;
	ptr_TE = (struct HEAD_field*)ptr_TE + 1;
	ptr_TM = (struct FOM_field*)ptr_TM + 1;
	ptr_TM = (struct HEAD_field*)ptr_TM + 1;

	

	// result recording
	for (i = 1; i <= header->n_wavelength; i++)
	{
		// copy TE, TM result
		((struct result_data_field*)ptr_TE)->TE_prop = ((struct data_field*)ptr_TE)->prop;
		((struct result_data_field*)ptr_TE)->TM_prop = ((struct data_field*)ptr_TM)->prop;

		// calculation total results
		((struct result_data_field*)ptr_TE)->TOTAL_prop.reflectance = (((struct result_data_field*)ptr_TE)->TE_prop.reflectance + ((struct result_data_field*)ptr_TE)->TM_prop.reflectance) / 2;
		((struct result_data_field*)ptr_TE)->TOTAL_prop.transmittance = (((struct result_data_field*)ptr_TE)->TE_prop.transmittance + ((struct result_data_field*)ptr_TE)->TM_prop.transmittance) / 2;
		((struct result_data_field*)ptr_TE)->TOTAL_prop.absorption = (((struct result_data_field*)ptr_TE)->TE_prop.absorption + ((struct result_data_field*)ptr_TE)->TM_prop.absorption) / 2;
		
		// empty space initialized
		((struct result_data_field*)ptr_TE)->empty[0] = 0;
		((struct result_data_field*)ptr_TE)->empty[1] = 0;

		// move pointer
		ptr_TE = (struct data_field*)ptr_TE + 1;
		ptr_TM = (struct data_field*)ptr_TM + 1;
	}
	
	

	// initialize TM space
	free(*result_TM);
	*result_TM = NULL;
}