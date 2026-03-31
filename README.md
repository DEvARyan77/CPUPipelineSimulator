# CPU Pipeline Simulator

A **C++ simulation of a classic 5-stage CPU instruction pipeline** with support for **data hazard detection** and **optional data forwarding**.

This project demonstrates how instructions flow through a processor pipeline and how **data dependencies introduce stalls** when forwarding is not available.

---

## Pipeline Architecture

The simulator models the standard 5-stage pipeline used in many RISC processors:

| Stage | Description        |
| ----- | ------------------ |
| IF    | Instruction Fetch  |
| ID    | Instruction Decode |
| EX    | Execute            |
| MEM   | Memory Access      |
| WB    | Write Back         |

Pipeline flow:

```
IF → ID → EX → MEM → WB
```

---

## Features

* 5-Stage CPU Pipeline Simulation
* Instruction dependency detection
* Pipeline stall handling
* Optional **data forwarding**
* Cycle-by-cycle execution table
* Simple command-line interface

---

## Example Instruction Format

```
ADD R1 R2 R3
SUB R4 R1 R5
MUL R6 R4 R7
```

Format:

```
OP DEST SRC1 SRC2
```

Example meaning:

```
ADD R1 R2 R3
R1 = R2 + R3
```

---

## Example Output

```
Pipeline Execution Table

Instruction      1   2   3   4   5   6   7
-----------------------------------------
ADD             IF  ID  EX MEM  WB
SUB             -   IF  ID  EX MEM  WB
MUL             -   -   IF  ID  EX MEM  WB
```

---

## Pipeline Modes

### 1️⃣ No Forwarding

The result becomes available only after **Write Back (WB)**.

This introduces **pipeline stalls** when instructions depend on previous results.

---

### 2️⃣ With Forwarding

Results are forwarded from the **Execute stage**, reducing stalls and improving throughput.

---

## Project Structure

```
CPUPipelineSimulator
│
├── src
│   main.cpp
│   pipeline.cpp
│
├── include
│   pipeline.h
│
└── README.md
```

---

## Compile

Using g++:

```
g++ src/main.cpp src/pipeline.cpp -o pipeline
```

---

## Run

```
pipeline
```

Example session:

```
Enter number of instructions: 3

ADD R1 R2 R3
SUB R4 R1 R5
MUL R6 R4 R7

Pipeline Mode
1. No Forwarding
2. With Forwarding
```

---

## Concepts Demonstrated

This simulator illustrates important concepts from **computer architecture**:

* Instruction pipelining
* Data hazards
* Pipeline stalls
* Data forwarding
* Instruction-level parallelism

---

## Future Improvements

Possible extensions:

* Control hazard simulation (branch instructions)
* Structural hazards
* Pipeline visualization graphs
* Branch prediction simulation
* Out-of-order execution model

---

## Author

Created as a learning project to understand **CPU pipeline execution and hazard handling**.

---
