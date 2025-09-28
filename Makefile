# Makefile for UTF8/GBK conversion utility
# 编译器设置
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

# 目标文件
TARGET = uglib
OBJS = main.o utf82gbk.o cc936.o

# 默认目标
all: $(TARGET)

# 链接目标文件生成可执行文件
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# 编译main.c
main.o: main.c utf82gbk.h
	$(CC) $(CFLAGS) -c main.c

# 编译utf82gbk.c
utf82gbk.o: utf82gbk.c utf82gbk.h cc936.h
	$(CC) $(CFLAGS) -c utf82gbk.c

# 编译cc936.c
cc936.o: cc936.c cc936.h
	$(CC) $(CFLAGS) -c cc936.c

# 清理编译生成的文件
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

# 清理所有生成的文件（包括备份文件）
distclean: clean
	rm -f *~ *.bak

# 安装（可选）
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# 卸载（可选）
uninstall:
	rm -f /usr/local/bin/$(TARGET)

# 重新编译
rebuild: clean all

# 显示帮助信息
help:
	@echo "Available targets:"
	@echo "  all       - Build the program (default)"
	@echo "  clean     - Remove object files and executable"
	@echo "  distclean - Remove all generated files"
	@echo "  install   - Install to /usr/local/bin"
	@echo "  uninstall - Remove from /usr/local/bin"
	@echo "  rebuild   - Clean and build"
	@echo "  help      - Show this help message"

# 声明伪目标
.PHONY: all clean distclean install uninstall rebuild help