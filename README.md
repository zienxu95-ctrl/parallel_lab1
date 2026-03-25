# 并行程序设计实验 Lab1

## 实验内容
本实验完成了两个问题的算法设计、实现与性能测试：

1. **矩阵每一列与给定向量的内积计算**
   - 平凡算法：逐列访问元素
   - 优化算法：基于 cache 友好的访存优化
   - 进一步优化：循环展开（unroll）

2. **n 个数求和**
   - 平凡算法：链式逐个累加
   - 优化算法：多路链式累加、循环展开、原地树形归约

## 已完成内容
- 基础要求全部完成
- 进阶要求完成：
  - 进阶1：循环展开（unroll）
  - 进阶2：进一步探索 cache / 超标量优化思路
  - 进阶3：测试不同优化等级、分析结果差异
  - 进阶5：使用 Godbolt 分析编译器生成的汇编代码

## 文件说明
- `matrix_dot.cpp`：问题一实现
- `sum_n.cpp`：问题二实现
- `results/`：运行结果截图、性能测试截图、Godbolt 分析截图
- `notes.txt`：实验记录或补充说明

## 实验环境
- 操作系统：Windows
- 编译器：GCC 10.3.0 (TDM-GCC)
- 开发环境：VS Code

## 编译方式

### Windows (g++)
```bash
g++ -O0 matrix_dot.cpp -o matrix_dot_O0.exe
g++ -O1 matrix_dot.cpp -o matrix_dot_O1.exe
g++ -O2 matrix_dot.cpp -o matrix_dot_O2.exe
g++ -O3 matrix_dot.cpp -o matrix_dot_O3.exe

g++ -O0 sum_n.cpp -o sum_n_O0.exe
g++ -O1 sum_n.cpp -o sum_n_O1.exe
g++ -O2 sum_n.cpp -o sum_n_O2.exe
g++ -O3 sum_n.cpp -o sum_n_O3.exe

问题一：矩阵每列与向量内积
.\matrix_dot_O0.exe
.\matrix_dot_O1.exe
.\matrix_dot_O2.exe
.\matrix_dot_O3.exe
问题二：n 个数求和
.\sum_n_O0.exe
.\sum_n_O1.exe
.\sum_n_O2.exe
.\sum_n_O3.exe


---

# 2）`results/README.md`

```md
# results 说明

本文件夹用于存放实验过程中生成的结果截图与分析材料，主要包括以下内容：

## 1. 运行结果截图
用于保存 `-O0 / -O1 / -O2 / -O3` 下的运行结果截图，例如：
- `matrix_dot_O0.png`
- `matrix_dot_O1.png`
- `matrix_dot_O2.png`
- `matrix_dot_O3.png`
- `sum_n_O0.png`
- `sum_n_O1.png`
- `sum_n_O2.png`
- `sum_n_O3.png`

## 2. Godbolt 汇编分析截图
用于保存 Compiler Explorer 中生成的汇编对比截图，例如：

### 问题一
matrix_dot_naive_godbolt_O0.png
matrix_dot_naive_godbolt_O3.png
matrix_dot_cache_godbolt_O3.png
### 问题二
sum_naive_godbolt_O0.png
sum_naive_godbolt_O3.png
sum_unroll_godbolt_O3.png