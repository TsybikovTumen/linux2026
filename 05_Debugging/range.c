#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	int start = 0, stop, step = 1;
	long long i;

	if (argc == 1 || argc > 4) {
		printf("Usage: %s STOP or %s START STOP [STEP]\n", argv[0], argv[0]);
		return argc == 1 ? 0 : 1;
	}

	if (argc == 2) {
		stop = atoi(argv[1]);
	} else {
		start = atoi(argv[1]);
		stop = atoi(argv[2]);
	}
	if (argc == 4)
		step = atoi(argv[3]);
	if (step == 0)
		return 1;

	for (i = start; step > 0 ? i < stop : i > stop; i += step)
		printf("%lld\n", i);
	return 0;
}
