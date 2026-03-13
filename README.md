# MapReduce Framework (Single Machine Simulation)

This project implements a **basic MapReduce framework** to simulate **parallel data processing on a single machine**. The implementation demonstrates how large datasets can be processed efficiently using the **Map → Shuffle → Reduce programming model** while applying core **Operating System concepts such as concurrency and synchronization**.

The project was developed as part of coursework at **National University of Computer and Emerging Sciences (FAST-NUCES)**.

---

# Project Overview

MapReduce is a widely used programming model for **processing large-scale datasets in parallel**. It is commonly used in distributed systems such as **Hadoop** and **Spark**.

This project recreates the core workflow of the MapReduce model by implementing three main phases:

1. **Map Phase**
2. **Shuffle Phase**
3. **Reduce Phase**

Although the framework runs on a **single machine**, it simulates **parallel computation** using concurrency techniques.

---

# How MapReduce Works

### 1. Map Phase
The input dataset is divided into smaller chunks.  
Each chunk is processed **in parallel**, generating **intermediate key-value pairs**.

Example:

```
Input Data:
hello world hello

Map Output:
(hello,1)
(world,1)
(hello,1)
```

---

### 2. Shuffle Phase
Intermediate key-value pairs are **grouped by their keys**.

Example:

```
Shuffle Output:
hello → [1,1]
world → [1]
```

---

### 3. Reduce Phase
The reducer processes grouped values and computes the **final aggregated result**.

Example:

```
Reduce Output:
hello → 2
world → 1
```

---

# Key Features

- Implementation of the **MapReduce programming model**
- Parallel processing using **concurrency**
- Data grouping through **Shuffle phase**
- Aggregation through **Reduce phase**
- Simulation of **large dataset processing**
- Demonstrates core **Operating System concepts**

---

# Technologies Used

- C / C++ / Python (depending on your implementation)
- Multithreading / Concurrency
- Synchronization techniques
- Operating System concepts

---

# Project Structure

```
MapReduce-Framework
│
├── mapreduce.py / mapreduce.cpp
├── input_data.txt
├── README.md
```

- `mapreduce.*` → Main implementation of MapReduce framework  
- `input_data.txt` → Example dataset  
- `README.md` → Project documentation  

---

# How to Run

### Clone the repository

```bash
git clone https://github.com/your-username/mapreduce-framework.git
cd mapreduce-framework
```

### Run the program

Example (Python):

```bash
python mapreduce.py
```

Example (C++):

```bash
g++ mapreduce.cpp -o mapreduce
./mapreduce
```

---

# Learning Outcomes

This project helped strengthen understanding of:

- Parallel computing
- Concurrency and synchronization
- Data processing pipelines
- Distributed computing concepts
- MapReduce programming model

---

# Challenges Faced

- Implementing **parallel map tasks**
- Managing **synchronization between threads**
- Efficiently grouping intermediate key-value pairs
- Handling large datasets without performance bottlenecks

---

# Applications

The MapReduce model is widely used in:

- Big data processing
- Search engines
- Log analysis
- Data analytics
- Distributed computing systems

Technologies like **Apache Hadoop** and **Apache Spark** are based on similar concepts.

---

# Author

Developed as part of coursework at:

**National University of Computer and Emerging Sciences (FAST-NUCES)**

---

# Skills Demonstrated

- Parallel Computing
- Concurrency
- Operating Systems
- Data Processing
- MapReduce Programming Model
