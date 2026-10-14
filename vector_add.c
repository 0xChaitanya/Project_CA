#include <stdio.h>
#include <riscv_vector.h>

int b[2] = {6, 9};

int main(){
	size_t vl = __riscv_vsetvl_e32m1(4); // vector of 10 elements
	int a = 6;
	int *c = &a;

	vint32m1_t vec_a = __riscv_vle32_v_i32m1(b, vl);
	vint32m1_t vec_b = __riscv_vadd(vec_a, 1, vl);

	__riscv_vse32_v_i32m1(c, vec_b, vl);

	for (int i = 0; i < 4; i++){
		printf("%x: %llu\n",c + i, *(c + i));
	}

}
