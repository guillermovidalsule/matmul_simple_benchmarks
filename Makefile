# Compiler
CC := riscv64-unknown-elf-gcc

# Preprocessor
MATRIX_SIZE ?= 16
PRINT ?= 0
VECTOR ?= 0

ifeq ($(VECTOR), 1)
    ARCH_FLAGS := -march=rv64gcv -fno-vect-cost-model
else
    ARCH_FLAGS := -march=rv64gc
endif

# Flags
CFLAGS := -O3 -Wall -Wextra -std=c11 -DMATRIX_SIZE=$(MATRIX_SIZE)\
          -DPRINT=$(PRINT) $(ARCH_FLAGS) -mabi=lp64d
LDFLAGS :=
BUILD_DIR := build

SRC_COMMON := main.c matrix_utils.c
OBJ_COMMON := $(addprefix $(BUILD_DIR)/, $(SRC_COMMON:.c=.o))

SRC_NAIVE := matmul_naive.c
OBJ_NAIVE := $(addprefix $(BUILD_DIR)/, $(SRC_NAIVE:.c=.o))

SRC_TRANSPOSE := matmul_transpose.c
OBJ_TRANSPOSE := $(addprefix $(BUILD_DIR)/, $(SRC_TRANSPOSE:.c=.o))

SRC_TILING := matmul_tiling.c
OBJ_TILING := $(addprefix $(BUILD_DIR)/, $(SRC_TILING:.c=.o))

SRC_ALL := matmul_all.c
OBJ_ALL := $(addprefix $(BUILD_DIR)/, $(SRC_ALL:.c=.o))

TARGET_NAIVE     := matmul_naive
TARGET_TRANSPOSE := matmul_transpose
TARGET_TILING    := matmul_tiling
TARGET_ALL       := matmul_all

# Verbosity control
ifeq ($(V),1)
Q :=
else
Q := @
endif

all: $(TARGET_NAIVE) $(TARGET_TRANSPOSE) $(TARGET_TILING) $(TARGET_ALL)

$(TARGET_NAIVE): $(OBJ_COMMON) $(OBJ_NAIVE)
	@echo "Linking $@"
	$(Q)$(CC) $^ -o $@ $(LDFLAGS)

$(TARGET_TRANSPOSE): $(OBJ_COMMON) $(OBJ_TRANSPOSE)
	@echo "Linking $@"
	$(Q)$(CC) $^ -o $@ $(LDFLAGS)

$(TARGET_TILING): $(OBJ_COMMON) $(OBJ_TILING)
	@echo "Linking $@"
	$(Q)$(CC) $^ -o $@ $(LDFLAGS)

$(TARGET_ALL): $(OBJ_COMMON) $(OBJ_ALL)
	@echo "Linking $@"
	$(Q)$(CC) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<"
	$(Q)$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Include dependency files
-include $(wildcard $(BUILD_DIR)/*.d)

# Clean up
clean:
	@echo "Cleaning..."
	$(Q)rm -rf $(BUILD_DIR) $(TARGET_NAIVE) $(TARGET_TRANSPOSE) $(TARGET_TILING)\
		$(TARGET_ALL)

.PHONY: all clean
