#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <libintl.h>

#define _(s) gettext(s)

int main(void)
{
	int left = 1, right = 100;
	char *answer = NULL;
	size_t size = 0;

	setlocale(LC_ALL, "");
	bindtextdomain("guess", LOCALEDIR);
	textdomain("guess");

	const char *yes = _("Yes");
	const char *no = _("No");
	puts(_("Think of a number from 1 to 100."));
	while (left < right) {
		int mid = (left + right) / 2;
		printf(_("Is your number greater than %d? (%s/%s) "), mid, yes, no);
		fflush(stdout);
		if (getline(&answer, &size, stdin) == -1) {
			fprintf(stderr, _("Input ended unexpectedly.\n"));
			free(answer);
			return 1;
		}
		answer[strcspn(answer, "\n")] = '\0';
		if (strcmp(answer, yes) == 0)
			left = mid + 1;
		else if (strcmp(answer, no) == 0)
			right = mid;
		else
			fprintf(stderr, _("Please answer %s or %s.\n"), yes, no);
	}
	printf(_("Your number is %d.\n"), left);
	free(answer);
	return 0;
}
