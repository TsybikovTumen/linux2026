#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <rhash.h>
#ifdef USE_READLINE
#include <readline/readline.h>
#endif

static char *read_line(void)
{
#ifdef USE_READLINE
	if (isatty(STDIN_FILENO))
		return readline("> ");
#endif
	char *line = NULL;
	size_t size = 0;

	if (getline(&line, &size, stdin) < 0) {
		free(line);
		return NULL;
	}
	return line;
}

static void command(char *line)
{
	const char *sep = " \t\r\n";
	char *name = strtok(line, sep);
	char *arg = strtok(NULL, sep);
	unsigned char hash[64];
	char result[129];
	int id, format;

	if (!name)
		return;
	if (!arg) {
		fprintf(stderr, "Missing file or string\n");
		return;
	}
	if (!strcasecmp(name, "md5"))
		id = RHASH_MD5;
	else if (!strcasecmp(name, "sha1"))
		id = RHASH_SHA1;
	else if (!strcasecmp(name, "tth"))
		id = RHASH_TTH;
	else {
		fprintf(stderr, "Unknown algorithm: %s\n", name);
		return;
	}

	if (arg[0] == '"') {
		if (rhash_msg(id, arg + 1, strlen(arg + 1), hash) < 0) {
			fprintf(stderr, "Cannot hash string\n");
			return;
		}
	} else if (rhash_file(id, arg, hash) < 0) {
		perror(arg);
		return;
	}

	format = isupper((unsigned char)name[0]) ? RHPR_HEX : RHPR_BASE64;
	size_t len = rhash_print_bytes(result, hash, rhash_get_digest_size(id), format);
	result[len] = '\0';
	puts(result);
}

int main(void)
{
	char *line;

	rhash_library_init();
	while ((line = read_line())) {
		command(line);
		free(line);
	}
	return 0;
}
