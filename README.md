# 🖼️ micro-dct — Lightweight JPEG-Style Image Compression Engine

<p align="left">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C.svg?logo=c%2B%2B" alt="C++17" />
  <img src="https://img.shields.io/badge/Algorithm-2D%20DCT-FF6F00.svg" alt="DCT" />
  <img src="https://img.shields.io/badge/Pipeline-JPEG%20Style-blue.svg" alt="Pipeline" />
  <img src="https://img.shields.io/badge/Dependencies-Header--Only-lightgrey.svg" alt="Header Only" />
  <img src="https://img.shields.io/badge/License-MIT-green.svg" alt="License" />
</p>

A lightweight, standalone image compression engine implemented from scratch in **modern C++17**. It models the core lossy compression pipeline of the JPEG standard, utilizing the **2D Discrete Cosine Transform (DCT)**, frequency quantization, zig-zag reordering, and custom bitstream serialization to achieve high compression ratios while retaining perceptual visual fidelity.

---

## 🏛️ Compression Pipeline

```
Raw Image (BMP/PNG/JPG)
       │
       ▼
[1. 8x8 Block Splitting & Level Shifting (-128)]
       │
       ▼
[2. 2D Forward Discrete Cosine Transform (FDCT)]
       │
       ▼
[3. Quantization Matrix Scaling (Factor 0 - 15)]
       │
       ▼
[4. Zig-Zag Frequency Ordering]
       │
       ▼
[5. Run-Length & Bitstream Serialization] ──► .bin Compressed Output
       │
       ▼
[6. Bitstream Deserialization & Inverse Zig-Zag]
       │
       ▼
[7. Inverse Quantization & 2D IDCT Reconstruction]
       │
       ▼
Decompressed Image Output (BMP/PNG/JPG)
```

---

## 🔬 Mathematical & Algorithmic Core

### 1. 2D Forward Discrete Cosine Transform (FDCT)
Each color channel (R, G, B) of the image is partitioned into $8 \times 8$ pixel blocks. Pixels are centered around zero by subtracting 128, then mapped into the frequency domain:

$$F(u, v) = \frac{1}{4} C(u) C(v) \sum_{x=0}^{7} \sum_{y=0}^{7} f(x, y) \cos\left[\frac{(2x+1)u\pi}{16}\right] \cos\left[\frac{(2y+1)v\pi}{16}\right]$$

where $C(w) = \frac{1}{\sqrt{2}}$ for $w = 0$ and $C(w) = 1$ otherwise.

### 2. Quantization & Compression Factor
Lossy compression is achieved through coefficient quantization. Low-frequency coefficients (which carry most visible structural information) are quantized gently, while high-frequency details (less sensitive to the human eye) are aggressively truncated based on the user-selected factor $f \in [0, 15]$.

### 3. Zig-Zag Ordering & Entropy Encoding
Quantized coefficients are traversed in a diagonal zig-zag pattern, grouping long runs of zero-valued high-frequency coefficients together at the end of the block for optimal binary serialization.

---

## 📊 Visual Quality vs. Compression Factor

Comparison of image reconstruction at different compression factors ($f=0$, $f=8$, and $f=14$):

| Factor 0 (High Fidelity / Lower Compression) | Factor 8 (Balanced Quality & Size) | Factor 14 (Aggressive Compression) |
| :---: | :---: | :---: |
| ![Factor 0](docs/pokrajina_f0.png) | ![Factor 8](docs/pokrajina_f8.png) | ![Factor 14](docs/pokrajina_f14.png) |
| ![Factor 0 Fruits](docs/sadje_f0.png) | ![Factor 8 Fruits](docs/sadje_f8.png) | ![Factor 14 Fruits](docs/sadje_f14.png) |

---

## 📈 Benchmark Results

Benchmark metrics measured across standard test images (Pokrajina, Sadje, Mesto, Papiga, Zahod):

| Compression Ratio vs. Factor | Compression Speed (ms) | Decompression Speed (ms) |
| :---: | :---: | :---: |
| ![Ratio](docs/graf_razmerje.png) | ![Compression Time](docs/graf_cas_kompresije.png) | ![Decompression Time](docs/graf_cas_dekompresije.png) |

---

## 🚀 Quickstart & Build Instructions

### Prerequisites
- Any C++17 compliant compiler (`clang++`, `g++`, or MSVC)
- *Optional:* CMake 3.15+

### Build via Compiler directly (macOS / Linux):
```bash
# Clone the repository
git clone git@github.com:kinderjajckapresenecenja/micro-dct.git
cd micro-dct

# Compile with optimization
clang++ -std=c++17 -O3 -Iinclude src/main.cpp -o micro-dct

# Run the interactive menu
./micro-dct
```

### Build via CMake:
```bash
mkdir build && cd build
cmake ..
cmake --build .
./micro-dct
```

### Build on Windows (Visual Studio / MSVC):
```powershell
cl.exe /std:c++17 /O2 /Iinclude src\main.cpp /Fe:micro-dct.exe
.\micro-dct.exe
```

---

## 📁 Repository Structure

```
micro-dct/
├── CMakeLists.txt          # Modern CMake build configuration
├── .gitignore              # Build and artifact exclusions
├── README.md               # Documentation and technical report
├── src/
│   └── main.cpp            # Core FDCT/IDCT compression engine & CLI
├── include/
│   ├── stb_image.h         # Header-only image loader
│   └── stb_image_write.h   # Header-only image writer
├── images/                 # Sample benchmark images (BMP, PNG, JPG)
├── docs/                   # Visual comparisons and benchmark charts
└── output/                 # Destination for generated .bin and reconstructed images
```

---

## 👤 Author
- **Žiga Pešti** ([@kinderjajckapresenecenja](https://github.com/kinderjajckapresenecenja))  
  *Faculty of Electrical Engineering and Computer Science (FERI), University of Maribor*
