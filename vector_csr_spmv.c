#include <stdio.h>
#include <riscv_vector.h>

#define NUM_ROWS 12
#define NON_ZERO 37

int values[NON_ZERO] = {4, -1, 2, -1, 4, -1, -1, 4, -1, 3, -1, 4, -1, -1, 4, -1, 2, 2, -1, 4, -1, -1, 4, -1, 3, -1, 4, -1, -1, 4, -1, 2, -1, 4, -1, -1, 4};
int col_idx[NON_ZERO] = {0, 1, 5, 0, 1, 2, 1, 2, 3, 8, 2, 3, 4, 3, 4, 5, 10, 0, 4, 5, 6, 6, 7, 8, 2, 7, 8, 9, 8, 9, 10, 4, 9, 10, 11, 10, 11};
int row_ptr[NON_ZERO + 1] = {0, 3, 6, 10, 13, 17, 21, 21, 24, 28, 31, 35, 37};
int x[NUM_ROWS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
int y[NUM_ROWS];
int a[12];

int main(){
	size_t vl = __riscv_vsetvl_e32m4(NUM_ROWS);

	int i = 0;
	//for (int i = 0; i < NUM_ROWS; i++){
		// size_t non_zero_elem = __riscv_vsetvl_e32m4(row_ptr[i + 1] - row_ptr[i]);
		// vint32m4_t vec_values = __riscv_vle32_v_i32m4(values + row_ptr[i], non_zero_elem);
		// vint32m4_t vec_col_idx = __riscv_vle32_v_i32m4(col_idx + row_ptr[i], non_zero_elem);

		// uint32_t bits = 0;
		// for (int j = row_ptr[i]; j < row_ptr[i + 1]; j++) bits |= (1 << col_idx[j]);

		// vbool8_t mask =  __riscv_vlm_v_b8((const uint8_t *)&bits, vl);
		// vint32m4_t vec_x = __riscv_vle32_v_i32m4_m(mask, x, vl);

		// vint32m4_t sum = __riscv_vredsum_vs_i32m4_i32m1(vec_values, vec_x, vl);
	//}

	for (int i = 0; i < NUM_ROWS; i++){
		size_t non_zero_elem = __riscv_vsetvl_e32m4(row_ptr[i + 1] - row_ptr[i]);
		vint32m4_t vec_values = __riscv_vle32_v_i32m4(values + row_ptr[i], non_zero_elem);
		vint32m4_t vec_col_idx = __riscv_vle32_v_i32m4(col_idx + row_ptr[i], non_zero_elem);

		// uint32_t bits = 0;
		// for (int j = row_ptr[i]; j < row_ptr[i + 1]; j++) bits |= (1 << col_idx[j]);

		// vbool8_t mask =  __riscv_vlm_v_b8((const uint8_t *)&bits, vl);
		vuint32m4_t offs = __riscv_vsll_vx_u32m4(__riscv_vreinterpret_v_i32m4_u32m4(vec_col_idx), 2, non_zero_elem);
		vint32m4_t vec_x = __riscv_vluxei32_v_i32m4(x, offs, non_zero_elem);

		vint32m4_t prod = __riscv_vmul_vv_i32m4(vec_values, vec_x, non_zero_elem);
		vint32m1_t zero = __riscv_vmv_s_x_i32m1(0, 1);                              
		vint32m1_t sum = __riscv_vredsum_vs_i32m4_i32m1(prod, zero, non_zero_elem);  
		y[i] = __riscv_vmv_x_s_i32m1_i32(sum); 

	}

	// __riscv_vse32_v_i32m4(a, vec_x, vl);

	for (int i = 0; i < NUM_ROWS; i++){
		// printf("%d\n", *(a + i));
		printf("%d\n", y[i]);
	}
}
