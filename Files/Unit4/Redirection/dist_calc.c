/*
 * This program reads the coordinates of points on the plane and outputs the
 * distance of each point from the origin. The input and output streams are
 * redirected to files named on the command line.
 *
 * Do not forget to link the math library (-lm).
 *
 * File: dist_calc.c
 * Author: Drue Coles
 */

#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void init(char *infile, char* outfile); // redirect stdin and stdout

int main(int argc, char *argv[]) {

	if (argc == 3) {
		init(argv[1], argv[2]);
	}

	int num_points;
	printf("Number of points: ");
	if (scanf("%d", &num_points) != 1) {
		printf("Error reading number of points\n");
		return 1;
	}

	printf("\nEnter %d points:\n", num_points);
	while (num_points-- > 0) {
		int x;
		int y;
		if (scanf("%d %d", &x, &y) != 2) {
			printf("Error reading coordinates\n");
			return 1;
		}

		float dist = sqrt(x * x + y * y);
		printf("Distance from the origin to (%d %d): %f\n", x, y, dist);
	}
	return 0;
}

void init(char *infile, char *outfile) {
	int in = open(infile, O_RDONLY, 0666);
	close(0); // close stdin
	int dup1 = dup(in);
	close(in);

	int out = open(outfile, O_CREAT | O_WRONLY | O_TRUNC, 0666);
	close(1); // close stdout
	int dup2 = dup(out);
	close(out);

	if (dup1 < 0 || dup2 < 0) {
		perror("Could not redirect input and output streams");
		exit(1);
	}
}
