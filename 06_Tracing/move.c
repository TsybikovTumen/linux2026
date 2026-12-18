#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static int copy(int in, int out)
{
	char buf[4096];
	ssize_t n;

	while ((n = read(in, buf, sizeof(buf))) > 0) {
		ssize_t pos = 0;
		while (pos < n) {
			ssize_t written = write(out, buf + pos, n - pos);
			if (written <= 0) {
				if (written == 0)
					errno = EIO;
				perror("write");
				return 5;
			}
			pos += written;
		}
	}
	if (n < 0) {
		perror("read");
		return 4;
	}
	return 0;
}

int main(int argc, char *argv[])
{
	int in, out, error, cleanup = 0;
	struct stat src, dst;

	if (argc != 3) {
		fprintf(stderr, "Usage: move infile outfile\n");
		return 1;
	}
	in = open(argv[1], O_RDONLY);
	if (in < 0) {
		perror(argv[1]);
		return 2;
	}
	if (fstat(in, &src) < 0) {
		perror("fstat input");
		close(in);
		return 9;
	}
	if (!S_ISREG(src.st_mode)) {
		fprintf(stderr, "Input is not a regular file\n");
		close(in);
		return 15;
	}

	out = open(argv[2], O_WRONLY | O_CREAT | O_EXCL, 0666);
	if (out >= 0)
		cleanup = 1;
	else if (errno == EEXIST)
		out = open(argv[2], O_WRONLY | O_NOFOLLOW);
	if (out < 0) {
		perror(argv[2]);
		close(in);
		return 3;
	}

	/* Check both files before truncating the destination. */
	if (fstat(out, &dst) < 0) {
		perror("fstat output");
		error = 10;
	} else if (src.st_dev == dst.st_dev && src.st_ino == dst.st_ino) {
		fprintf(stderr, "Input and output are the same file\n");
		error = 11;
	} else if (!S_ISREG(dst.st_mode)) {
		fprintf(stderr, "Output is not a regular file\n");
		error = 12;
	} else if (ftruncate(out, 0) < 0) {
		perror("ftruncate");
		error = 13;
	} else {
		cleanup = 1;
		error = copy(in, out);
	}

	if (close(out) < 0 && !error) {
		perror("close output");
		error = 6;
	}
	if (close(in) < 0 && !error) {
		perror("close input");
		error = 7;
	}
	if (!error && unlink(argv[1]) < 0) {
		perror(argv[1]);
		error = 8;
	}
	if (error && cleanup && unlink(argv[2]) < 0) {
		perror(argv[2]);
		return 14;
	}
	return error;
}
