#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int unlink(const char *path)
{
	const char *name = strrchr(path, '/');

	if (strstr(name ? name + 1 : path, "PROTECT"))
		return 0;
	return unlinkat(AT_FDCWD, path, 0);
}
