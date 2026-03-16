# Linux Kernel Module & ProcFS Examples

This repository contains a collection of basic **Linux Kernel Modules (LKM)** designed for learning purposes.  
It demonstrates how to **write, compile, load, and interact with kernel modules**, specifically focusing on **ProcFS (Process File System)** to establish communication between **Kernel Space and User Space**.

---

# 📂 Repository Structure

```text
.
├── first_driver/          # Basic Hello World Kernel Module
│   ├── ldd.c              # Source code
│   └── Makefile
│
├── loadable_module/       # ProcFS driver (creates /proc/Kr_driver)
│   ├── ldd.c
│   └── Makefile
│
├── kernel2_user/          # Kernel → User communication example
│   ├── ldd.c
│   ├── user_app.py
│   └── Makefile
│
└── README.md
```

---

# ⚠️ Prerequisites

Before running these examples, ensure your system has the following installed:

- Linux OS (Ubuntu / Debian / Fedora recommended)
- Kernel Headers (Must match your running kernel)
- Build Essentials (`make`, `gcc`)
- Python 3 (For user-space application)

### Installation (Ubuntu / Debian)

```bash
sudo apt update
sudo apt install build-essential linux-headers-$(uname -r) python3
```

---

# 🛡️ Security Warning

Kernel modules run with **highest privileges (Ring 0)**.

A bug can cause:

- **Kernel panic**
- **System crash**
- **Memory corruption**

⚠️ Recommendations:

- Do NOT run on production systems
- Prefer using a **Virtual Machine**
- Always use `sudo` with `insmod` and `rmmod`

---

# 🚀 Usage Instructions

Each folder represents a **progressive step in kernel module development**.

Navigate into the specific directory before running commands.

⚠️ Important:  
The provided Makefile expects the source file to be named **`ldd.c`**

---

# 1️⃣ First Driver (first_driver)

### Description

A simple **Hello World Kernel Module**.

It prints a message to the **kernel log** when:

- Module is loaded
- Module is removed

---

### Step 1 — Navigate to directory

```bash
cd first_driver
```

### Step 2 — Compile module

```bash
make
```

### Step 3 — Insert module

```bash
sudo insmod ldd.ko
```

### Step 4 — Check kernel log

```bash
sudo dmesg | tail
```

Expected Output:

```
Hello, World! from Kernel (Hi from Kr_akhilesh)
```

### Step 5 — Remove module

```bash
sudo rmmod ldd.ko
```

### Step 6 — Verify removal

```bash
sudo dmesg | tail
```

Expected Output:

```
Bye!!!
```

---

# 2️⃣ Loadable Module (loadable_module)

### Description

Creates a custom entry in:

```
/proc/Kr_driver
```

Reading the file **triggers the kernel read function** but returns **empty output**.

---

### Step 1 — Navigate

```bash
cd loadable_module
```

### Step 2 — Compile

```bash
make
```

### Step 3 — Load module

```bash
sudo insmod ldd.ko
```

### Step 4 — Verify ProcFS entry

```bash
ls /proc | grep Kr_driver
```

Expected:

```
Kr_driver
```

### Step 5 — Read proc entry

```bash
cat /proc/Kr_driver
```

Expected Output:

```
(empty)
```

But kernel log will show the read operation.

### Step 6 — Check logs

```bash
sudo dmesg | tail
```

### Step 7 — Cleanup

```bash
sudo rmmod ldd.ko
make clean
```

---

# 3️⃣ Kernel to User (kernel2_user)

### Description

The kernel module sends a message:

```
Ack!
```

to user-space when `/proc/Kr_driver` is read.

Includes a **Python application** to demonstrate communication.

---

### Step 1 — Navigate

```bash
cd kernel2_user
```

### Step 2 — Compile

```bash
make
```

### Step 3 — Insert module

```bash
sudo insmod ldd.ko
```

### Step 4 — Verify proc entry

```bash
ls /proc | grep Kr_driver
```

---

## Method A — Read using Terminal

```bash
cat /proc/Kr_driver
```

Expected Output:

```
Ack!
```

---

## Method B — Read using Python App

```bash
python3 user_app.py
```

Expected Output:

```
Ack!
```

---

### Check Kernel Logs

```bash
sudo dmesg | tail
```

---

### Cleanup

```bash
sudo rmmod ldd.ko
make clean
```

---

# 📋 Command Reference Cheat Sheet

| Action | Command | Description |
|------|------|------|
| Compile | `make` | Builds kernel module |
| Load | `sudo insmod ldd.ko` | Inserts module into kernel |
| Unload | `sudo rmmod ldd.ko` | Removes module |
| Logs | `sudo dmesg` | Shows kernel messages |
| Logs (tail) | `sudo dmesg \| tail` | Shows latest logs |
| List Proc | `ls /proc` | Lists proc filesystem |
| Read Proc | `cat /proc/Kr_driver` | Reads data from kernel |
| Clean | `make clean` | Removes compiled files |
| Run App | `python3 user_app.py` | Runs Python user app |

---

# 🐛 Troubleshooting

## 1️⃣ Missing kernel headers

Error:

```
make: *** /lib/modules/.../build: No such file or directory
```

Solution:

```bash
sudo apt install linux-headers-$(uname -r)
```

---

## 2️⃣ Secure Boot Error

Error:

```
insmod: ERROR: could not insert module: Key was rejected by service
```

Cause:

Secure Boot enabled.

Solutions:

- Disable Secure Boot in BIOS
- Sign kernel module (advanced)

---

## 3️⃣ Proc file not found

Error:

```
cat: /proc/Kr_driver: No such file
```

Solution:

Ensure module is loaded:

```bash
lsmod | grep ldd
```

If not:

```bash
sudo insmod ldd.ko
```

---

## 4️⃣ Kernel version mismatch

Ensure kernel headers match:

```bash
uname -r
```

---

# 📄 License

```
GPL (General Public License)
```

Author: **Akhilesh**

---

# 🤝 Contributing

Feel free to:

- Fork the repository
- Modify the driver
- Experiment with ProcFS
- Add new kernel modules

⚠️ Always test kernel code in a **safe environment (VM recommended)**.
