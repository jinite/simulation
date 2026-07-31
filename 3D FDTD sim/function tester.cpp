
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <errno.h>

#include "setting and io.h"
#include "grid operation.h"
#include "material and csv file operation.h"
#include "function tester.h"


void testfnt1(float *ma)
{
	*(ma+1) = 3.0;
}

void testfnt2(void)
{
	printf("testfnt2");
}



// input the function which you want to test
void funciton_tester(void)
{

}