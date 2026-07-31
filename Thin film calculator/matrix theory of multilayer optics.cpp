#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include "complex_matrix.h"
#include "matrix theory of multilayer optics.h"

#define Pi 3.141592653589793




// Snell's law (result is not angle but sine)
FLOAT_COMPLEX transmitted_sine(FLOAT_COMPLEX inc_sine, FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk)
{
	return fc_product(inc_sine, fc_divide(inc_nk, trs_nk));
}

// transform sine into cosine, result_mode -> 1 : first and fourth quadrant, 2: second and third quadrant
FLOAT_COMPLEX fc_angle_sine2cosine(FLOAT_COMPLEX sine_value, int result_mode)
{
	return fc_sqrt(fc_sum(fc_gen(1, 0), fc_product(fc_gen(-1, 0), fc_product(sine_value, sine_value))), result_mode);
}


// Fresnel's equation : TE polarization, r
FLOAT_COMPLEX TE_wave_r(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value)
{
	FLOAT_COMPLEX n1 = fc_product(inc_nk, inc_cos_value);
	FLOAT_COMPLEX n2 = fc_product(trs_nk, trs_cos_value);

	return fc_divide(fc_sub(n1, n2), fc_sum(n1, n2));
}

// Fresnel's equation : TM polarization, r
FLOAT_COMPLEX TM_wave_r(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value)
{
	FLOAT_COMPLEX n1 = fc_product(inc_nk, fc_divide(fc_gen(1, 0), inc_cos_value));
	FLOAT_COMPLEX n2 = fc_product(trs_nk, fc_divide(fc_gen(1, 0), trs_cos_value));

	return fc_divide(fc_sub(n1, n2), fc_sum(n1, n2));
}

// Fresnel's equation : TE polarization, t
FLOAT_COMPLEX TE_wave_t(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value)
{
	FLOAT_COMPLEX n1 = fc_product(inc_nk, inc_cos_value);
	FLOAT_COMPLEX n2 = fc_product(trs_nk, trs_cos_value);

	return fc_divide(fc_product(fc_gen(2, 0), n1), fc_sum(n1, n2));
}

// Fresnel's equation : TM polarization, t
FLOAT_COMPLEX TM_wave_t(FLOAT_COMPLEX inc_nk, FLOAT_COMPLEX trs_nk, FLOAT_COMPLEX inc_cos_value, FLOAT_COMPLEX trs_cos_value)
{
	FLOAT_COMPLEX n1 = fc_product(inc_nk, fc_divide(fc_gen(1, 0), inc_cos_value));
	FLOAT_COMPLEX n2 = fc_product(trs_nk, fc_divide(fc_gen(1, 0), trs_cos_value));

	return fc_product(fc_divide(fc_product(fc_gen(2, 0), n1), fc_sum(n1, n2)), fc_divide(inc_cos_value, trs_cos_value));
}



// 2by2 matrix only permitted, wave transfer matrix -> scattering matrix
// wvf2sct_S() is completely the same function with sct2wvf_M(). The difference is only function name.
int wvf2sct_S(void *fc_matrix_M_in, void *fc_matrix_S_out)
{
	FCMATRIX_22 *fc_M = (FCMATRIX_22 *)((int*)fc_matrix_M_in + 2);
	FCMATRIX_22 *fc_S = (FCMATRIX_22 *)((int*)fc_matrix_S_out + 2);
	FLOAT_COMPLEX d_1 = fc_divide(fc_gen(1, 0), fc_M->d);


	fc_S->a = fc_product(d_1,fc_sub(fc_product(fc_M->a, fc_M->d), fc_product(fc_M->b, fc_M->c)));
	fc_S->b = fc_product(d_1, fc_M->b);
	fc_S->c = fc_product(d_1, fc_sub(fc_gen(0, 0), fc_M->c));
	fc_S->d = fc_product(d_1, fc_gen(1, 0));
	
	return 1;
}

// 2by2 matrix only permitted, scattering matrix -> wave transfer matrix
// wvf2sct_S() is completely the same function with sct2wvf_M(). The difference is only function name.
int sct2wvf_M(void *fc_matrix_S_in, void *fc_matrix_M_out)
{
	FCMATRIX_22 *fc_S = (FCMATRIX_22 *)((int*)fc_matrix_S_in + 2);
	FCMATRIX_22 *fc_M = (FCMATRIX_22 *)((int*)fc_matrix_M_out + 2);
	FLOAT_COMPLEX d_1 = fc_divide(fc_gen(1, 0), fc_S->d);


	fc_M->a = fc_product(d_1, fc_sub(fc_product(fc_S->a, fc_S->d), fc_product(fc_S->b, fc_S->c)));
	fc_M->b = fc_product(d_1, fc_S->b);
	fc_M->c = fc_product(d_1, fc_sub(fc_gen(0, 0), fc_S->c));
	fc_M->d = fc_product(d_1, fc_gen(1, 0));

	return 1;
}

// 2by2 matrix only permitted, scattering matrix -> wave transfer matrix or wave transfer matrix -> scattering matrix
void SM_transform_22(FCMATRIX_22 *fc_matrix_in, FCMATRIX_22 *fc_matrix_out)
{
	FLOAT_COMPLEX d_1 = fc_divide(fc_gen(1, 0), fc_matrix_in->d);

	fc_matrix_out->a = fc_product(d_1, fc_sub(fc_product(fc_matrix_in->a, fc_matrix_in->d), fc_product(fc_matrix_in->b, fc_matrix_in->c)));
	fc_matrix_out->b = fc_product(d_1, fc_matrix_in->b);
	fc_matrix_out->c = fc_product(d_1, fc_sub(fc_gen(0, 0), fc_matrix_in->c));
	fc_matrix_out->d = fc_product(d_1, fc_gen(1, 0));
}





// wave propagation wave transfer matrix in homogeneous medium (unit a is equvalent to unit b)
int wv_propa_M(FLOAT_COMPLEX fc_nk, FLOAT_COMPLEX cosine_value, float thickness_unit_a, float wavelength_unit_b, void *fc_matrix_M_out)
{
	FCMATRIX_22 *ptr_fc_M = (FCMATRIX_22 *)((int*)fc_matrix_M_out + 2);
	// thin film interference theory : offaxis propagation phase variation = n * k0 * cos(theta) * d (cf : n * k0 * d / cos(theta) is wrong method)
	FLOAT_COMPLEX temp = fc_product(fc_gen((2 * Pi / wavelength_unit_b)*thickness_unit_a, 0), fc_product(fc_nk, cosine_value));
	temp = fc_product(fc_gen(0, 1), temp);

	ptr_fc_M->a = fc_exp(fc_sub(fc_gen(0, 0), temp));
	ptr_fc_M->b = fc_gen(0, 0);
	ptr_fc_M->c = fc_gen(0, 0);
	ptr_fc_M->d = fc_exp(temp);
	
	return 1;
}

// interface phenomena wave scattering matrix
int interface_M(R_AND_T *interface_info, void *fc_matrix_M_out)
{
	FCMATRIX_22 *fcm_ptr = fcm_loader_22(fc_matrix_M_out);
	fcm_ptr->a = interface_info->t_it;
	fcm_ptr->b = interface_info->r_ti;
	fcm_ptr->c = interface_info->r_it;
	fcm_ptr->d = interface_info->t_ti;

	sct2wvf_M(fc_matrix_M_out, fc_matrix_M_out);

	return 1;
}


// effective refractive index (guest_fraction 0 ~ 1) (approximation_type 1 Br, 2 MG, 3 LL) (nk define -> input and result value is n-ki)
int effective_nk(FLOAT_COMPLEX *host_nk, FLOAT_COMPLEX *guest_nk, float guest_fraction, int approximation_type, FLOAT_COMPLEX *result_nk)
{
	
	FLOAT_COMPLEX e_host;
	FLOAT_COMPLEX e_guest;
	FLOAT_COMPLEX z;
	FLOAT_COMPLEX temp;
	FLOAT_COMPLEX e_result;



	switch (approximation_type)
	{
	case 1: // Bruggeman
		e_host = fc_product(*host_nk, *host_nk);
		e_guest = fc_product(*guest_nk, *guest_nk);
		z = fc_sum(fc_product(fc_gen(3 * guest_fraction - 1, 0), e_guest), fc_product(fc_gen(3 * (1 - guest_fraction) - 1, 0), e_host));
		temp = fc_sqrt(fc_sum(fc_product(z, z), fc_product(fc_gen(8, 0), fc_product(e_host, e_guest))), 1);
		
		// This condition is because, for n-ki, e2 is always negative and the dielectric constant is on the third and forth quadrant.
		if (temp.im > 0) temp = fc_product(temp, fc_gen(-1, 0));
		
		e_result = fc_product(fc_gen(0.25, 0), fc_sum(z, temp));

		*result_nk = fc_sqrt(e_result, 1);

		// This condition is because the result nk has to be on the 4th quadrant.
		if (result_nk->re < 0) *result_nk = fc_product(*result_nk, fc_gen(-1, 0));

		// error k cutting
		if (fabsf(result_nk->im) < 0.001) result_nk->im = 0;
		
		return 1;


	case 2: // Maxwell-Garnett
		return 0;
		break;

	case 3: // Lorentz-Lorenz
		return 0;
		break;
	
	default: // Bruggeman
		e_host = fc_product(*host_nk, *host_nk);
		e_guest = fc_product(*guest_nk, *guest_nk);
		z = fc_sum(fc_product(fc_gen(3 * guest_fraction - 1, 0), e_guest), fc_product(fc_gen(3 * (1 - guest_fraction) - 1, 0), e_host));
		temp = fc_sqrt(fc_sum(fc_product(z, z), fc_product(fc_gen(8, 0), fc_product(e_host, e_guest))), 1);

		// This condition is because, for n-ki, e2 is always negative and the dielectric constant is on the third and forth quadrant.
		if (temp.im > 0) temp = fc_product(temp, fc_gen(-1, 0));

		e_result = fc_product(fc_gen(0.25, 0), fc_sum(z, temp));

		*result_nk = fc_sqrt(e_result, 1);

		// This condition is because the result nk has to be on the 4th quadrant.
		if (result_nk->re < 0) *result_nk = fc_product(*result_nk, fc_gen(-1, 0));

		// error k cutting
		if (fabsf(result_nk->im) < 0.001) result_nk->im = 0;

		return 1;
		break;
	}

	return 0;
}