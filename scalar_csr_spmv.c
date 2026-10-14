#include <stdio.h>

#define NUM_ROWS 12
#define NON_ZERO 37

int values[NON_ZERO] = {4, -1,  2, -1,  4, -1, -1,  4, -1,  3, -1,  4, -1, -1,  4, -1,  2, 2, -1,  4, -1, -1,  4, -1, 3, -1,  4, -1, -1, 4, -1, 2, -1, 4, -1, -1, 4};
int col_idx[NON_ZERO] = {0, 1, 5, 0, 1, 2, 1, 2, 3, 8, 2, 3, 4, 3, 4, 5, 10, 0, 4, 5, 6, 6, 7, 8, 2, 7, 8, 9, 8, 9, 10, 4, 9, 10, 11, 10, 11};
int row_ptr[NON_ZERO + 1] = {0, 3, 6, 10, 13, 17, 21, 21, 24, 28, 31, 35, 37};
int x[NUM_ROWS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
int y[NUM_ROWS];

int main(){
	int idx = 0;

	int j = 0;
	int k = 1;

	for (int i = 0; i < NUM_ROWS; i++){
		while (j < row_ptr[k]){
			y[i] += values[j] * x[col_idx[j]];
			j++;
		}
		
		j = row_ptr[k];
		k++;		
	}

	for (int i = 0; i < NUM_ROWS; i++){
		printf("%d\n", y[i]);
	}

	return 0;
}
