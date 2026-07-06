# SPDX-FileCopyrightText: 2026 Itcor (TheItcor)
# SPDX-License-Identifier: BSD-3-Clause

CC     = musl-gcc
CFLAGS = -std=c17 -static -Iinclude
TARGET = edpie

SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@$(CC) $^ -o $@

src/%.o: src/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	@./$(TARGET)

.PHONY: all clean run
