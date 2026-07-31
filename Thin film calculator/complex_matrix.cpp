#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include "complex_matrix.h"

#define Pi 3.141592653589793

//-------------------------------independent module-------------------------------------------

// mode function for float type
float COMPLEX_MATRIX_mode_float(float x, float mode)
{
	long long int c = x / mode;
	
	if (x > 0)
	{
		if (mode > 0)
		{
			return x - mode * c;
		}
		else
		{
			return mode + (x - mode * c);
		}
	}
	else
	{
		if (mode > 0)
		{
			return mode + (x - mode * c);
		}
		else
		{
			return x - mode * c;
		}
	}
}





//------------------------------BASIC OPERATION FOR COMPLEX NUMBER---------------------------

// make complex number a + bi
FLOAT_COMPLEX fc_gen(float re, float im)
{
	FLOAT_COMPLEX temp;
	temp.re = re;
	temp.im = im;

	return temp;
}

// add complex number x1 + x2
FLOAT_COMPLEX fc_sum(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2)
{
	FLOAT_COMPLEX temp;
	temp.re = x1.re + x2.re;
	temp.im = x1.im + x2.im;
	return temp;
}

// subtract complex number x1 - x2
FLOAT_COMPLEX fc_sub(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2)
{
	FLOAT_COMPLEX temp;
	temp.re = x1.re - x2.re;
	temp.im = x1.im - x2.im;
	return temp;
}


// product complex number = x1 * x2
FLOAT_COMPLEX fc_product(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2)
{
	FLOAT_COMPLEX temp;
	temp.re = (x1.re * x2.re - x1.im * x2.im);
	temp.im = (x1.im * x2.re + x1.re * x2.im);
	return temp;
}

// divide complex number = x1/x2
FLOAT_COMPLEX fc_divide(FLOAT_COMPLEX x1, FLOAT_COMPLEX x2)
{
	FLOAT_COMPLEX temp;
	temp.re = (x1.re * x2.re + x1.im * x2.im) / (x2.re * x2.re + x2.im * x2.im);
	temp.im = (x1.im * x2.re - x1.re * x2.im) / (x2.re * x2.re + x2.im * x2.im);
	return temp;
}

// determine modulus of complex number
float fc_modulus(FLOAT_COMPLEX x)
{
	return sqrtf(x.re * x.re + x.im * x.im);
}


// determine principal argument (angle range : -Pi ~ Pi), If modulus is zero, it will return 0.0f
float fc_principal_argument(FLOAT_COMPLEX x, float accuracy)
{
	float mod = fc_modulus(x);
	float area_radian_1 = 0, area_radian_2 = 0;
	int i; // loop counter
	x.re = x.re / mod; // cosine value
	x.im = x.im / mod; // sine value

	if (mod == 0)
	{
		return 0;
	}

	if (x.im >= 0) // 0 ~ Pi
	{
		for (i = 1;; i++)
		{
			area_radian_1 = area_radian_2;
			area_radian_2 = (x.im * powf(2, i - 1)) / 2;
			if ((2 * area_radian_2 - 2 * area_radian_1) < (accuracy / 2)) return 2 * area_radian_2;

			x.im = sqrtf((1 - x.re) / 2);
			x.re = sqrtf((1 + x.re) / 2);
		}
	}
	else // -Pi ~ 0
	{
		x.im = -x.im;

		for (i = 1;; i++)
		{
			area_radian_1 = area_radian_2;
			area_radian_2 = (x.im * powf(2, i - 1)) / 2;
			if ((2 * area_radian_2 - 2 * area_radian_1) < (accuracy / 2)) return -2 * area_radian_2;

			x.im = sqrtf((1 - x.re) / 2);
			x.re = sqrtf((1 + x.re) / 2);
		}
	}
}


// transform general angle into princpal range (-Pi < angle <= Pi)
float principal_range_radian(float angle)
{
	angle = COMPLEX_MATRIX_mode_float(angle, 2 * Pi);
	
	if (angle > Pi)
	{
		return angle - 2 * Pi;
	}
	else
	{
		return angle;
	}

}


// square root = sqrt(x), result_mode -> 1 : first and fourth quadrant, 2: second and third quadrant
FLOAT_COMPLEX fc_sqrt(FLOAT_COMPLEX x, int result_mode)
{
	float mod = sqrtf(fc_modulus(x));
	float arg1 = fc_principal_argument(x, 0.001) / 2;
	float arg2 = principal_range_radian(Pi + arg1);
	
	switch (result_mode)
	{
	case 1: // first and fourth quadrant
		if (cosf(arg1) < 0)
		{
			return fc_sum(fc_gen(mod * cosf(arg2), 0), fc_gen(0, mod * sinf(arg2)));
		}
		else
		{
			return fc_sum(fc_gen(mod * cosf(arg1), 0), fc_gen(0, mod * sinf(arg1)));
		}
		break;

	case 2: // second and third quadrant
		if (cosf(arg1) < 0)
		{
			return fc_sum(fc_gen(mod * cosf(arg1), 0), fc_gen(0, mod * sinf(arg1)));
		}
		else
		{
			return fc_sum(fc_gen(mod * cosf(arg2), 0), fc_gen(0, mod * sinf(arg2)));
		}
		break;

	default:
		return x;
		break;
	}
}

// exp(x)
FLOAT_COMPLEX fc_exp(FLOAT_COMPLEX x)
{
	FLOAT_COMPLEX temp;
	temp.re = expf(x.re) * cosf(x.im);
	temp.im = expf(x.re) * sinf(x.im);
	return temp;
}







//------------------------------MATRIX OPERATION FOR COMPLEX NUMBER---------------------------

// MATRIX FIELD GENERATION

// float complex number matrix generator
void *fc_matrix_generation(int rows_init, int columns_init)
{
	int i;
	void *ptr;

	ptr = (void *)malloc(2 * sizeof(int) + rows_init * columns_init * sizeof(FLOAT_COMPLEX));
	*((int *)ptr) = rows_init;
	*((int *)ptr + 1) = columns_init;

	//value initialization
	for (i = 1; i <= rows_init * columns_init * sizeof(FLOAT_COMPLEX); i++)
	{
		*((unsigned char*)((int *)ptr + 2) + (i - 1)) = 0;
	}

	return ptr;
}

// float complex number matrix value input
void fcm_value_input(void *fc_matrix, int rows, int columns, FLOAT_COMPLEX fc_value)
{
	int rows_init;
	int columns_init;
	FLOAT_COMPLEX *ptr;

	rows_init = *((int *)fc_matrix);
	columns_init = *((int *)fc_matrix + 1);

	ptr = (FLOAT_COMPLEX *)((int *)fc_matrix + 2);

	*(ptr + (columns_init * (rows - 1) + (columns - 1))) = fc_value;
}

// float complex number matrix loader
FLOAT_COMPLEX fcm_value_loader(void *fc_matrix, int rows, int columns)
{
	int rows_init;
	int colums_init;
	FLOAT_COMPLEX *ptr;

	rows_init = *((int *)fc_matrix);
	colums_init = *((int *)fc_matrix + 1);

	ptr = (FLOAT_COMPLEX *)((int *)fc_matrix + 2);

	return *(ptr + (colums_init * (rows - 1) + (columns - 1)));
}

// matrix loader 2by2
FCMATRIX_22 *fcm_loader_22(void *fc_matrix)
{
	return (FCMATRIX_22*)((int*)fc_matrix + 2);
}


// total rows load
int fcm_total_row_loader(void *fc_matrix)
{
	return *((int *)fc_matrix);
}

// total columns load
int fcm_total_column_loader(void *fc_matrix)
{
	return *((int *)fc_matrix + 1);
}

// determine the starting position of matrix data
FLOAT_COMPLEX *fcm_starting_ptr(void *fc_matrix)
{
	return (FLOAT_COMPLEX *)((int *)fc_matrix + 2);
}

// delete_matrix
void fc_matrix_delete(void *fc_matrix)
{
	free(fc_matrix);
}


// BASIC OPERATION

// float complex number matrix sum
void fcm_sum(void *fc_matrix1, void *fc_matrix2, void *fc_result, int rows_init, int columns_init)
{
	int i, data_length = rows_init * columns_init;
	FLOAT_COMPLEX *ptr1, *ptr2, *ptr_result;

	// fast summation (direct control memory without using data access function)
	ptr1 = fcm_starting_ptr(fc_matrix1);
	ptr2 = fcm_starting_ptr(fc_matrix2);
	ptr_result = fcm_starting_ptr(fc_result);

	for (i = 1; i <= data_length; i++)
	{
		*ptr_result = fc_sum(*ptr1 , *ptr2);

		ptr_result++;
		ptr1++;
		ptr2++;
	}
}

// float complex number matrix subtract
void fcm_sub(void *fc_matrix1, void *fc_matrix2, void *fc_result, int rows_init, int columns_init)
{
	int i, data_length = rows_init * columns_init;
	FLOAT_COMPLEX *ptr1, *ptr2, *ptr_result;

	// fast summation (direct control memory without using data access function)
	ptr1 = fcm_starting_ptr(fc_matrix1);
	ptr2 = fcm_starting_ptr(fc_matrix2);
	ptr_result = fcm_starting_ptr(fc_result);

	for (i = 1; i <= data_length; i++)
	{
		*ptr_result = fc_sub(*ptr1, *ptr2);

		ptr_result++;
		ptr1++;
		ptr2++;
	}
}




// float complex number matrix product
int fcm_product(void *fc_matrix1, void *fc_matrix2, void *fc_result)
{
	int row, col, k; // loop counter
	int m1_row, m1_col, m2_row, m2_col, mr_row, mr_col;
	FLOAT_COMPLEX *ptr1;
	FLOAT_COMPLEX *ptr2;
	FLOAT_COMPLEX *ptr_result = (FLOAT_COMPLEX *)((int *)fc_result + 2);

	m1_row = fcm_total_row_loader(fc_matrix1);
	m1_col = fcm_total_column_loader(fc_matrix1);
	m2_row = fcm_total_row_loader(fc_matrix2);
	m2_col = fcm_total_column_loader(fc_matrix2);
	mr_row = fcm_total_row_loader(fc_result);
	mr_col = fcm_total_column_loader(fc_result);

	if (m1_col != m2_row)
	{
		printf("fail to calculate matrix inner product\n");
		system("pause");
		return 0;
	}
	if ((m1_row != mr_row) || (m2_col != mr_col))
	{
		printf("not enough space to store the result data");
		system("pause");
		return 0;
	}

	for (row = 1; row <= m1_row; row++)
	{
		for (col = 1; col <= m2_col; col++)
		{
			ptr1 = (FLOAT_COMPLEX *)((int *)fc_matrix1 + 2) + (m1_col * (row - 1));
			ptr2 = (FLOAT_COMPLEX *)((int *)fc_matrix2 + 2) + (col - 1);

			for (k = 1; k <= m1_col; k++)
			{
				*ptr_result = fc_sum(*ptr_result, fc_product(*ptr1, *ptr2));
				ptr1 += 1;
				ptr2 += m2_col;
			}

			ptr_result += 1;

		}
	}

	return 1;
}


// float complex number matrix product (2by2 matrix)
FCMATRIX_22 fcm_product_22(FCMATRIX_22 *fc_matrix1, FCMATRIX_22 *fc_matrix2)
{
	FCMATRIX_22 fc_result;

	fc_result.a = fc_sum(fc_product(fc_matrix1->a, fc_matrix2->a), fc_product(fc_matrix1->b, fc_matrix2->c));
	fc_result.b = fc_sum(fc_product(fc_matrix1->a, fc_matrix2->b), fc_product(fc_matrix1->b, fc_matrix2->d));
	fc_result.c = fc_sum(fc_product(fc_matrix1->c, fc_matrix2->a), fc_product(fc_matrix1->d, fc_matrix2->c));
	fc_result.d = fc_sum(fc_product(fc_matrix1->c, fc_matrix2->b), fc_product(fc_matrix1->d, fc_matrix2->d));

	return fc_result;

}




