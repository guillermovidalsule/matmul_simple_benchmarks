# Port & Polish - Matrix Multiplication Benchmarks

## Introduction

This repository is my implementation for the RISC-V mentorship [_Port & Polish_](https://mentorship.lfx.linuxfoundation.org/project/c01749ca-32b1-4c35-9e5b-e687fc8a8f4a). Its aim is to provide a collection of benchmarks around the matrix multiplication operation. These are listed and described below.

- **Naive** : non-optimized matrix multiplication.
- **Transpose** : transpose the second matrix prior to the operation in order to avoid the cache misses when handling columns.
- **Tiling** : use tiles in order to do the computation. It reduces column and row misses, but it is most useful with _very_ large matrix sizes.
- **All** : combine transpose with tiling in order to achieve maximum efficiency.

The tiling strategy is definitely more efficient than the naive implementation, but depending on the matrix size it can be significantly slower than just doing the transpose. This, of course, is not the case for extremely large matrix sizes.

## Compile

Use the _Makefile_ in order to generate the binaries, it includes the following custom options:

- MATRIX\_SIZE : Defines the row-size of the squared matrix.
- VECTOR : Compile with the Vector extension. False (0) by default.
- PRINT : Print the different matrices. False (0) by default.

Note that when using VECTOR it will try to produce vector operations regardless of the performance compared to scalar.

The available compilation names are: *matmul_naive*, *matmul_transpose*, *matmul_tiling*, and *matmul_all*

## Usage

There is no need to pass any arguments. You can use it on your RISC-V platform or preferred simulator. I verified it with the LicheePi4A and Spike.

```
./matmul_naive
./matmul_transpose
./matmul_tiling
./matmul_all
```

The program will print execution time for the matrix multiplication operation.

## Caveats

1. The `-fno-vect-cost-model` is used to force vector instructions regardless of performance. The purpose of the VECTOR option is to have vector instructions.
2. The loops of *matmul_naive* and *matmul_transpose* are flattened. I did it in order to help the GCC compiler perform auto-vectorisation.
3. Note that the GCC compiler is not the best at auto-vectorisation. Using LLVM will probably produce better results.
4. The block size for tiling can also be adjusted in the C file, although I did not provide a compiler option.
5. I did not use any RISC-V performance counters for monitoring, I believe the purpose of this exercise was to make the code portable across platforms.
6. I also refrained from using Vector intrinsics as it would over-complicate the solution. The problem statement made it seem like it should be solved in a simple yet effective way. Note that there is a matmul example provided in the official intrinsics documentation.
