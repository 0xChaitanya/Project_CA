riscv64-unknown-elf-gcc -march=rv64gcv vector_add.c -o vector_add.out
spike --isa=RV64IMACV /opt/riscv/riscv-pk/build/pk vector_add.out
