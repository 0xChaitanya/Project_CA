riscv64-unknown-elf-gcc -march=rv64gcv vector_csr_spmv.c -o vector_csr.out
spike --isa=RV64IMACV /opt/riscv/riscv-pk/build/pk vector_csr.out > vector_csr_output.txt
