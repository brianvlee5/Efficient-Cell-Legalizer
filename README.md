# Efficient Cell Legalizer

![Language](https://img.shields.io/badge/Language-C%2B%2B11-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux-lightgrey.svg)
![EDA](https://img.shields.io/badge/Area-Physical%20Design-orange.svg)

> A high-performance standard cell legalizer developed for the physical design flow. It minimizes total displacement while handling multi-row cells and complex placement constraints.

## 📖 Introduction
This project implements a **row-based legalization algorithm** designed to resolve cell overlaps in a placed circuit. Unlike naive approaches, this engine employs a **Gap-based data structure** and **localized shifting heuristics** to find the optimal position for each cell, ensuring minimal disruption to the global placement.

It supports:
* Standard cells of varying widths.
* **Multi-row cells** (cells spanning across multiple circuit rows).
* Dynamic gap management for efficient insertion.

---

## ✨ Key Features
* **Minimal Displacement Optimization**: Uses a cost function to select the best candidate position, reducing cell displacement.
* **Robust Multi-Row Handling**: Correctly aligns tall cells to row boundaries and checks for multi-row blockages.
* **Local Refinement**: Automatically shifts neighbors left/right to squeeze in cells, effectively handling high-density regions.

---

## 📊 Performance
Performance comparisons against a baseline random-insertion heuristic on standard benchmarks.

| Benchmark | Design Size (Cells) | Inserted Cells | Utilization (%) | Avg. Disp. (Baseline) | Avg. Disp. (Ours) | Improvement | Runtime (s) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **testcase1_16900** | 108k | 1,781 | 59.0% | 8.74e8 | **2.49e8** | 🔻 **71.4%** | 5.48s |
| **testcase2_100** | 153k | 2,948 | 34.4% | 1.54e9 | **2.00e8** | 🔻 **87.0%** | 9.79s |
| **testcase1_ALL0_5000** | 108k | 3,420 | 59.0% | 2.59e9 | **1.52e9** | 🔻 **41.3%** | 36.8s |

>**Analysis of Test Case 3 (Merged Cells):** Case 3 exhibits a higher runtime (36.8s) compared to standard cases. This is expected as it involves legalizing larger and more merged cells.

---

## 🛠️ Build & Usage

### Prerequisites
* **C++ Compiler**: GCC 4.8+ or Clang 3.3+ (Must support C++11 standard)
* **Build System**: GNU Make
* **OS**: Linux / Unix-like environment recommended

### Compilation
To build the project, simply navigate to the root directory containing the `Makefile` and run:

```bash
# Clean previous builds and compile
make clean
make
```
### Running the Legalizer
The program requires specific input files (constraints and optimization targets) and output paths for the results.

### Usage Syntax
```Bash
./Legalizer <input_lg> <input_opt> <output_lg> <output_draw_1> <output_draw_2>
```
### Example
Here is an example command to run `testcase1`:

```Bash
# Ensure you have the 'benchmarks' and 'output' directories created
./Legalizer benchmarks/testcase1_16900.lg \
            benchmarks/testcase1_16900.opt \
            output/testcase1_16900_post.lg \
            output/testcase1_16900.drawlg \
            output/testcase1_16900_2.drawlg
```
* Arguments Explanation:

  * input.lg: The initial placement and cell constraints.

  * input.opt: Optimization requests (which cells to merge and where to place etc.).

  * output_post.lg: The final legalized placement result.

  * .drawlg: Visualization files for debugging or plotting (first for original /second for optimized).

---

## 📂 Architecture

The project is structured to separate core logic from data representation:
* `main.cpp`: Main legalization flow (initial place, enumerate placement candidate etc.)
* `src/function.cpp`: functions used in the legalization flow (cell place, shifting, window-based refinement).
 
* `src/container.cpp`: Manages row segments and implements the Gap finding logic.
 
* `include/container.h`: Data structure defining cell geometry and constraints.
 
---

## 🔗 References & Acknowledgement

### 📄 Algorithm
The core legalization algorithm in this project is implemented based on the methodology proposed in the following paper:

* **W.-K. Chow, C.-W. Pui, and E. F. Y. Young**, "Legalization algorithm for multiple-row height standard cell design," in *2016 53rd ACM/EDAC/IEEE Design Automation Conference (DAC)*, Austin, TX, USA, 2016, pp. 1-6.
  * [IEEE Xplore Link](https://doi.org/10.1145/2897937.2898038)

### 💾 Benchmarks
The test cases and design constraints used in this project were provided by the **Pysical Design Automation (PDA)** course team at **National Yang Ming Chiao Tung University (NYCU)**.

---

## ⚠️ License & Academic Integrity

This project is released for **educational and portfolio purposes only**.

* **Copyright**: The implementation code is © 2026 Bo-An Li. All rights reserved.
* **Course Material**: The benchmark files and problem formulation belong to the course administration.
* **Warning**: If you are a student currently taking this course, **do not copy or plagiarize this code**. Academic dishonesty may lead to severe consequences.