CC  = gcc
MPI_INC = C:/Program Files (x86)/Microsoft SDKs/MPI/Include
MPI_LIB = C:/Program Files (x86)/Microsoft SDKs/MPI/Lib/x86
MPI_BIN = C:/Program Files/Microsoft MPI/Bin

CFLAGS      = -Wall -O2 -Iinclude
OMP_FLAGS   = $(CFLAGS) -fopenmp
MPI_FLAGS   = $(CFLAGS) -I"$(MPI_INC)" -L"$(MPI_LIB)" -lmsmpi

SRC_DIR  = src
SEQ_DIR  = $(SRC_DIR)/sequential
OMP_DIR  = $(SRC_DIR)/openmp
MPI_DIR  = $(SRC_DIR)/mpi

SEQ_EXEC = seq_merge_sort
OMP_EXEC = omp_merge_sort
MPI_EXEC = mpi_merge_sort

all: $(SEQ_EXEC) $(OMP_EXEC) $(MPI_EXEC)

$(SEQ_EXEC):
	$(CC) $(CFLAGS) -o $(SEQ_EXEC) $(SEQ_DIR)/merge_sort.c

$(OMP_EXEC):
	$(CC) $(OMP_FLAGS) -o $(OMP_EXEC) $(OMP_DIR)/merge_sort_omp.c

$(MPI_EXEC):
	$(CC) $(MPI_FLAGS) -o $(MPI_EXEC) $(MPI_DIR)/merge_sort_mpi.c

run_seq: $(SEQ_EXEC)
	./$(SEQ_EXEC)

run_omp: $(OMP_EXEC)
	./$(OMP_EXEC)

run_mpi2: $(MPI_EXEC)
	"$(MPI_BIN)/mpiexec" -n 2 ./$(MPI_EXEC)

run_mpi4: $(MPI_EXEC)
	"$(MPI_BIN)/mpiexec" -n 4 ./$(MPI_EXEC)

run_mpi8: $(MPI_EXEC)
	"$(MPI_BIN)/mpiexec" -n 8 ./$(MPI_EXEC)

clean:
	rm -f $(SEQ_EXEC).exe $(OMP_EXEC).exe $(MPI_EXEC).exe \
	      $(SEQ_EXEC)    $(OMP_EXEC)    $(MPI_EXEC)

.PHONY: all clean run_seq run_omp run_mpi2 run_mpi4 run_mpi8