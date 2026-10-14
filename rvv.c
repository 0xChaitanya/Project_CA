#include <stdio.h>
#include <riscv_vector.h>

int main(){
	printf("%d\n", __riscv_vsetvl_e8mf8(10));
}
