riscv64-unknown-elf-gcc -march=rv64gcv scalar_csr_spmv.c -o scalar_csr.out
spike --isa=RV64IMACV /opt/riscv/riscv-pk/build/pk scalar_csr.out > scalar_csr_output.txt
