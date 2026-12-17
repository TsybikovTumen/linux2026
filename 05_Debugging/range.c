#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int start, stop, step;
	/* The last increment can cross INT_MAX or INT_MIN. */
	long long current;
} range;

static int number(const char *arg)
{
	char *end;
	long value;

	errno = 0;
	value = strtol(arg, &end, 10);
	if (errno == ERANGE || end == arg || *end != '\0' ||
	    value < INT_MIN || value > INT_MAX) {
		fprintf(stderr, "Invalid integer: %s\n", arg);
		exit(EXIT_FAILURE);
	}
	return (int)value;
}

static void argparse(int argc, char *argv[], int *start, int *stop, int *step)
{
	if (argc == 1 || argc > 4) {
		fprintf(argc == 1 ? stdout : stderr,
			"Usage: %s STOP\n"
			"       %s START STOP [STEP]\n"
			"Print integers up to but excluding STOP. Defaults: START=0, STEP=1.\n",
			argv[0], argv[0]);
		exit(argc == 1 ? EXIT_SUCCESS : EXIT_FAILURE);
	}

	*start = argc == 2 ? 0 : number(argv[1]);
	*stop = number(argv[argc == 2 ? 1 : 2]);
	*step = argc == 4 ? number(argv[3]) : 1;
	if (*step == 0) {
		fprintf(stderr, "STEP must not be zero\n");
		exit(EXIT_FAILURE);
	}
}

static void range_init(range *r)
{
	r->current = r->start;
}

static int range_run(const range *r)
{
	return r->step > 0 ? r->current < r->stop : r->current > r->stop;
}

static void range_next(range *r)
{
	r->current += r->step;
}

static int range_get(const range *r)
{
	return (int)r->current;
}

int main(int argc, char *argv[])
{
	range I;

	argparse(argc, argv, &I.start, &I.stop, &I.step);
	for (range_init(&I); range_run(&I); range_next(&I))
		printf("%d\n", range_get(&I));
	return 0;
}
