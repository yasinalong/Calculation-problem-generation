# 编译器
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Iinclude

# 源文件与目标文件
SRC_DIR := src
OBJ_DIR := build
TARGET := Myapp 

# 自动收集所有 .cpp 文件
SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# 目标规则
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

# 编译每个 .cpp 文件为 .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) -O2 $(CXXFLAGS) -c $< -o $@ 

# 创建 build 目录（若不存在）
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# 清理构建文件
clean:
	rm -rf $(OBJ_DIR) $(TARGET) Exercises.txt  Answers.txt Grade.txt

# 伪目标
.PHONY: all clean

# 默认执行目标
all: $(TARGET)
