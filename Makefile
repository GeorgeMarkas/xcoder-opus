SRC_DIR   := src/main/c/src
INC_DIR   := src/main/c/include
BUILD_DIR := build

TARGET := $(BUILD_DIR)/libxcoder-opus.so

JAVA_HOME ?= $(shell dirname $$(dirname $$(readlink -f $$(which javac))))

SRC := $(wildcard $(SRC_DIR)/*.c)
INC := $(addprefix -I, $(INC_DIR) $(JAVA_HOME)/include $(JAVA_HOME)/include/linux)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC))

CC      := gcc
CFLAGS  := -std=c99 -Wall -Wextra -Werror -pedantic -O2 -fPIC
LDFLAGS := -shared
LDLIBS  := -lavformat -lavcodec -lavutil -lswresample

all: $(TARGET)

.PHONY: all clean

$(OBJ): $(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $^ $(INC) -o $@

$(TARGET): $(OBJ)
	mkdir -p $(@D)
	$(CC) $^ $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -rf $(BUILD_DIR)