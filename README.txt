# Linear Ordering Problem (LOP) – Heuristic Optimization

## Compilation

Make sure you are on Linux or MacOS.

Compile the project using:

```bash
make
```

This will generate the executable:

```bash
./lop
```

---

## Usage

### 1. Single Instance

#### Local Search

```bash
./lop -i <instance> -s random|cw -n transpose|exchange|insert -p first|best
```

Example:

```bash
./lop -i instances/N-be75eec_150 -s random -n exchange -p first
```

---

#### Variable Neighborhood Descent (VND)

```bash
./lop -i <instance> -s cw -a vnd1|vnd2
```

Example:

```bash
./lop -i instances/N-be75eec_150 -s cw -a vnd1
```

---

### 2. Batch Mode (All Instances)

#### Exercise 1.1 – Local Search (12 algorithms)

```bash
./lop --batch
```

Runs all combinations of:

* start: random, cw
* neighborhood: transpose, exchange, insert
* pivot: first, best

---

#### Exercise 1.2 – Local Search + VND

```bash
./lop --batch --include_vnd
```

Runs:

* 12 Local Search algorithms
* 2 VND algorithms

---

## Output

The program generates:

* `raw.csv` → raw results for all runs
* terminal summary → average deviation and total time per algorithm

---

## Statistical Analysis with R

The statistical analysis is performed using the provided script:

```bash
analysis.r
```

---

### Requirements

Make sure R is installed:

```bash
R
```

---

### Generate the data

Before running the analysis, generate the raw data:

```bash
./lop --batch --include_vnd
```

This creates:

```bash
raw.csv
```

---

### Run the analysis

From the project directory, execute:

```bash
Rscript analysis.r
```

---

### What the script computes

#### Exercise 1.1 (Local Search – 12 algorithms)

* average deviation
* total computation time
* pairwise Wilcoxon tests

Outputs:

```bash
summary_ls.csv
wilcoxon_ls.csv
```

---

#### Exercise 1.2 (VND)

* average deviation
* total computation time
* Wilcoxon test between VND1 and VND2

Outputs:

```bash
summary_vnd.csv
wilcoxon_vnd.csv
```

---

### Output files

The script generates:

* `summary_ls.csv`
* `wilcoxon_ls.csv`
* `summary_vnd.csv`
* `wilcoxon_vnd.csv`

---

### Notes

* Statistical tests are **paired** (same instances)
* Results are based on **deviation values**
* Algorithm identifier format:

```bash
start|algo|neighborhood|pivot
```

Example:

```bash
cw|LS|exchange|first
```

---

