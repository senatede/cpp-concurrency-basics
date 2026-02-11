# Assignment 1

# Variant 1

**PC Characteristics:**
• Device: MacBook Air M2
• Physical Cores: 8
• Logical Cores: 8

**Observations:** Parallel efficiency peaks around 8-32 threads. Higher counts (128) introduce overhead without performance gains.

**Algorithm:**
• **Multiplying a matrix by a vector**.
• Implementation: C++ `std::thread`.
• Data: Randomly generated matrices and vectors.

## **Results**

```bash
N=50
Time taken without using parallelization: 0.031584 miliseconds
Time taken with parallelization(4 threads): 0.197125 miliseconds
Time taken with parallelization(8 threads): 0.20125 miliseconds
Time taken with parallelization(16 threads): 0.50375 miliseconds
Time taken with parallelization(32 threads): 1.82354 miliseconds
Time taken with parallelization(64 threads): 2.33292 miliseconds
Time taken with parallelization(128 threads): 2.79367 miliseconds
```

![n50.png](images/n50.png)

---

```bash
N=100
Time taken without using parallelization: 0.121625 miliseconds
Time taken with parallelization(4 threads): 0.186584 miliseconds
Time taken with parallelization(8 threads): 0.155833 miliseconds
Time taken with parallelization(16 threads): 0.161166 miliseconds
Time taken with parallelization(32 threads): 0.510833 miliseconds
Time taken with parallelization(64 threads): 1.35875 miliseconds
Time taken with parallelization(128 threads): 1.42375 miliseconds
```

![n100.png](images/n100.png)

---

```bash
N=500
Time taken without using parallelization: 1.09071 miliseconds
Time taken with parallelization(4 threads): 0.5575 miliseconds
Time taken with parallelization(8 threads): 0.37775 miliseconds
Time taken with parallelization(16 threads): 0.410042 miliseconds
Time taken with parallelization(32 threads): 0.611833 miliseconds
Time taken with parallelization(64 threads): 1.12717 miliseconds
Time taken with parallelization(128 threads): 1.97933 miliseconds
```

![n500.png](images/n500.png)

---

```bash
N=1000
Time taken without using parallelization: 4.64575 miliseconds
Time taken with parallelization(4 threads): 1.69267 miliseconds
Time taken with parallelization(8 threads): 1.04758 miliseconds
Time taken with parallelization(16 threads): 1.16337 miliseconds
Time taken with parallelization(32 threads): 1.19942 miliseconds
Time taken with parallelization(64 threads): 1.39408 miliseconds
Time taken with parallelization(128 threads): 2.08921 miliseconds
```

![n1000.png](images/n1000.png)

---

```bash
N=10000
Time taken without using parallelization: 522.482 miliseconds
Time taken with parallelization(4 threads): 103.369 miliseconds
Time taken with parallelization(8 threads): 85.988 miliseconds
Time taken with parallelization(16 threads): 83.6484 miliseconds
Time taken with parallelization(32 threads): 78.707 miliseconds
Time taken with parallelization(64 threads): 78.6533 miliseconds
Time taken with parallelization(128 threads): 80.9438 miliseconds
```

![n10000.png](images/n10000.png)

## **Analysis of Graphs**

• **N=50 / N=100:** The sequential algorithm is faster. The overhead of creating threads is greater than the calculation time

• **N=500 / N=1000:** Parallelization becomes effective. The best performance is with 8 threads, matching the physical core count of the M2 processor.

• **N=10000:** Massive speedup. Performance plateaus after 8 threads. Increasing to 32, 64, or 128 threads offers negligible gain.