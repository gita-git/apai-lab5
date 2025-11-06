# Code Overview - Tiny Transformers

This document provides a high-level overview of the codebase for easy navigation and understanding.

## 📁 Project Structure

```
.
├── main.c              # Entry point - cluster configuration
├── net.c               # Forward pass & inference loop
├── net.h               # Network structures and configs
├── net_utils.c         # Weight mapping & checkpoint loading
├── MHSA.c              # Multi-head self-attention
├── Tokenizer.c         # Text tokenization
├── Sampler.c           # Token sampling (argmax, top-p)
├── conf_and_weights_fp16.c  # Model weights & config (3.8MB)
├── Model/
│   ├── stories260K.bin # Pre-trained model (1.1MB)
│   └── tokenizer.bin   # Vocabulary (6KB)
└── pulp-trainlib/      # PULP training library
```

## 🔍 Key Files Explained

### `main.c` - Entry Point
- Configures PULP cluster (8 cores)
- Initializes cluster device and task
- Calls `net_step()` to run inference

### `net.c` - Transformer Core
- **`forward()`** - Single transformer forward pass
  - Token embedding lookup
  - RMS normalization
  - Multi-head attention
  - Feed-forward network (SwiGLU activation)
  - Residual connections
  
- **`net_step()`** - Main inference loop
  - Builds transformer, tokenizer, sampler
  - Autoregressive text generation
  - **TODO**: Students complete the generation loop

### `MHSA.c` - Multi-Head Self-Attention
- Query, Key, Value projections
- Rotary Position Embeddings (RoPE)
- KV caching for efficiency
- Attention score computation
- Grouped query attention (GQA)

### `Tokenizer.c` - Text Processing
- **`encode()`** - Text → token IDs
- **`decode()`** - Token IDs → text
- BPE (Byte Pair Encoding) tokenization
- Vocabulary: 32,000 tokens

### `Sampler.c` - Token Generation
- **`sample_argmax()`** - Greedy (pick highest probability)
- **`sample_mult()`** - Random sampling
- **`sample_topp()`** - Top-p (nucleus) sampling

### `net_utils.c` - Utilities
- Memory-mapped weight loading
- Checkpoint reading from binary files
- Weight pointer setup for transformer

## 🧠 Model Architecture

```
Transformer Configuration:
- Dimensions: 64
- Layers: 5
- Attention heads: 8
- KV heads: 4 (grouped query attention)
- Hidden dim: 172 (FFN)
- Vocab size: 32,000
- Max sequence: 256 tokens
```

## 💾 Memory Layout

### L1 Memory (Fast, Small - 128KB)
- Temporary buffers for computation
- Per-core scratch space
- Activation buffers

### L2 Memory (Slower, Large - 64MB)
- Model weights (token embeddings, attention weights, FFN weights)
- KV cache (stores past key/value pairs)
- Input/output buffers

## 🎯 Key Concepts

### 1. Multi-Head Attention
```c
// Splits input into multiple heads
// Each head learns different relationships
// Heads are concatenated and projected
```

### 2. Rotary Position Embeddings (RoPE)
```c
// Encodes position info by rotating query/key vectors
// Better than absolute position embeddings
// Enables length extrapolation
```

### 3. KV Caching
```c
// Stores previous keys and values
// Avoids recomputing for past tokens
// Critical for fast autoregressive generation
```

### 4. SwiGLU Activation
```c
// Gated Linear Unit with Swish activation
// Better than ReLU for transformers
// w1(x) * swish(w3(x))
```

## 🔧 Optimization Techniques

1. **fp16 Precision**: 16-bit floats save memory and compute
2. **Parallel Matmul**: Multi-core matrix multiplication
3. **DMA Transfers**: Asynchronous memory transfers between L1/L2
4. **SIMD Operations**: Vector instructions for speedup

## 📝 Assignment Tasks

The code has TODOs marked for students:

### Task 1: Multi-Head Attention (MHSA.c)
- Implement attention score computation
- Apply softmax normalization
- Aggregate values with attention weights

### Task 2: Autoregressive Generation (net.c)
- Complete the token generation loop
- Call forward pass for each token
- Sample next token from logits
- Print generated text

## 🚀 Execution Flow

```
main.c
  └─> Configures cluster
      └─> net_step()
          ├─> build_transformer()
          ├─> build_tokenizer()
          ├─> build_sampler()
          └─> Generation loop:
              ├─> forward() - Get logits
              ├─> sample() - Pick next token
              └─> decode() - Token → text
```

## 📚 Useful References

- **RMSNorm**: Root Mean Square normalization (simpler than LayerNorm)
- **GQA**: Grouped Query Attention (KV heads < Q heads)
- **BPE**: Byte Pair Encoding (subword tokenization)
- **Top-p Sampling**: Nucleus sampling for diverse text

## 🔍 How to Explore

1. **Start with `main.c`** - See how the system initializes
2. **Read `net.c`** - Understand the transformer architecture
3. **Study `MHSA.c`** - Core attention mechanism
4. **Check `Tokenizer.c`** - Text processing
5. **Explore `Sampler.c`** - Generation strategies

Happy learning! 🎓
