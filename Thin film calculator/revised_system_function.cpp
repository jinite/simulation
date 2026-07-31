#include <stdlib.h>
#include <conio.h>
#include <stdio.h>

// revised for release mode
int revised_getche(void)
{
	char result;
	while (1)
	{
		result = _getch();
		if (result == 0)
		{
			continue;
		}
		else
		{
			printf("%c", result);
			return result;
		}
	}
}