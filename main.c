#include <stdio.h>
#include <stdlib.h>
#define ARGSCOUNT 3

void make_invertable_matrix(double** matrix, int n, int* is_invertable)
{
	for (int i = 0; i < n; i++)
	{
		if (matrix[i][i] == 0)
		{
			int swap_row = -1;
			for (int j = i + 1; j < n; j++)
			{
				if (matrix[j][i] != 0)
				{
					swap_row = j;
					break;
				}
			}
			if (swap_row == -1)
			{
				*is_invertable = 0;
				return;
			}

			double* temp = matrix[i];
			matrix[i] = matrix[swap_row];
			matrix[swap_row] = temp;
		}

		double lead = matrix[i][i];
		for (int j = 0; j < 2 * n; j++)
		{
			matrix[i][j] /= lead;
		}

		for (int j = 0; j < n; j++)
		{
			if (j != i)
			{
				double factor = matrix[j][i];
				for (int k = 0; k < 2 * n; k++)
				{
					matrix[j][k] -= factor * matrix[i][k];
				}
			}
		}
	}
	*is_invertable = 1;
}

void clear_matrix(double** matrix, int size)
{
	for (int i = 0; i < size; ++i)
	{
		free(matrix[i]);
	}
	free(matrix);
}

double** copy_matrix_from_file(FILE* input_stream, FILE* output_stream, int R, int C)
{
	double** matrix = malloc(R * sizeof(double*));

	if (matrix == NULL)
	{
		fprintf(stderr, "Memory allocation failed\n");
		fclose(input_stream);
		fclose(output_stream);
		return NULL;
	}

	for (int i = 0; i < R; ++i)
	{
		matrix[i] = malloc(2 * C * sizeof(double));
		if (matrix[i] == NULL)
		{
			fprintf(stderr, "Memory allocation failed\n");
			fclose(input_stream);
			fclose(output_stream);
			clear_matrix(matrix, i);
			return NULL;
		}
	}

	for (int i = 0; i < R; ++i)
	{
		for (int j = 0; j < C; ++j)
		{
			if (fscanf(input_stream, "%lf", &matrix[i][j]) != 1)
			{
				fprintf(stderr, "Input file contains not enough matrix numbers\n");
				fclose(input_stream);
				fclose(output_stream);
				clear_matrix(matrix, R);
				return NULL;
			}
		}
		for (int j = C; j < 2 * C; ++j)
		{
			if (j - C == i)
			{
				matrix[i][j] = 1.0;
			}
			else
			{
				matrix[i][j] = 0.0;
			}
		}
	}
	fclose(input_stream);
	return matrix;
}

void paste_matrix_to_file(FILE* output_stream, double** matrix, int R, int C)
{
	fprintf(output_stream, "%i %i\n", R, C);

	for (int i = 0; i < R; ++i)
	{
		for (int j = C; j < 2 * C; ++j)
		{
			fprintf(output_stream, "%g ", matrix[i][j]);
		}
		fprintf(output_stream, "\n");
	}
}

int main(int argc, char** argv)
{
	if (argc != ARGSCOUNT)
	{
		fprintf(stderr, "Invalid amount of console arguments\n");
		return 1;
	}

	FILE* input_stream = fopen(argv[1], "r");
	if (input_stream == NULL)
	{
		fprintf(stderr, "Error during opening the input file\n");
		return 1;
	}

	FILE* output_stream = fopen(argv[2], "w");
	if (output_stream == NULL)
	{
		fprintf(stderr, "Error during opening the output file\n");
		fclose(input_stream);
		return 1;
	}

	int R, C;

	if (fscanf(input_stream, "%i%i", &R, &C) != 2)
	{
		fprintf(stderr, "Input file contains not enough arguments\n");
		fclose(input_stream);
		fclose(output_stream);
		return 1;
	}

	if (R != C)
	{
		fprintf(output_stream, "no_solution\n");
		fclose(output_stream);
		return 0;
	}

	double** matrix = copy_matrix_from_file(input_stream, output_stream, R, C);
	if (matrix == NULL)
	{
		return 1;
	}

	int is_invertable;
	make_invertable_matrix(matrix, R, &is_invertable);

	if (is_invertable == 0)
	{
		fprintf(output_stream, "no_solution\n");
	}
	else
	{
		paste_matrix_to_file(output_stream, matrix, R, C);
	}

	fclose(output_stream);
	clear_matrix(matrix, R);

	return 0;
}
