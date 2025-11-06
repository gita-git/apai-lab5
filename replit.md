# APAI-LAB05: Tiny Transformers on Replit

## Project Overview
This is an embedded C project implementing a tiny transformer model for PULP (Parallel Ultra-Low-Power) processors. The project was imported from GitHub for code viewing and editing purposes.

## Important Notice
⚠️ **This project requires the PULP SDK to compile and run, which is not available in the Replit environment.**

This Replit workspace is intended for:
- ✅ Code browsing and reading
- ✅ Code editing and development
- ✅ Understanding transformer architecture
- ✅ Learning about embedded ML systems
- ❌ NOT for building and running (requires PULP SDK)

## Quick Links
- 📘 **[REPLIT_GUIDE.md](REPLIT_GUIDE.md)** - Complete guide for using this project
- 🔍 **[CODE_OVERVIEW.md](CODE_OVERVIEW.md)** - Detailed code walkthrough
- 📄 **[README.md](README.md)** - Original project README

## Project Structure
- `main.c` - Entry point, configures PULP cluster
- `net.c` - Transformer forward pass and inference loop
- `MHSA.c` - Multi-head self-attention implementation
- `Tokenizer.c` - Text tokenization
- `Sampler.c` - Token sampling strategies
- `conf_and_weights_fp16.c` - Model weights (3.8MB, fp16)
- `Model/` - Pre-trained model weights and tokenizer
- `pulp-trainlib/` - PULP training library (submodule)

## Environment Check
The workflow runs `check_environment.sh` which verifies if PULP SDK is available.
- ✅ On PULP SDK environment: All checks pass
- ❌ On Replit: Shows clear message that SDK is not available

## How to Run This Project (Off-Platform)

### Requirements
- APAI Docker container with PULP SDK
- VirtualBox VM (for lab environment)
- OR: Local machine with PULP SDK installed

### Steps to Run
1. **Setup Environment**
   ```bash
   # In your APAI-Docker environment
   source setup-pulp-sdk.sh
   ```

2. **Clone and Initialize**
   ```bash
   git clone https://github.com/EEESlab/APAI25-LAB05-TinyTransformers
   cd APAI25-LAB05-TinyTransformers/
   git submodule update --init --recursive
   source initialization.sh
   ```

3. **Build and Run**
   ```bash
   make clean all run
   ```

## What This Project Does

This is a **text generation** model based on the Transformer architecture:
1. Takes a text prompt as input
2. Tokenizes the text into token IDs
3. Runs the transformer forward pass
4. Generates new tokens autoregressively
5. Decodes tokens back to text

**Model Size**: ~260K parameters (stories260K.bin)
**Architecture**: 5-layer transformer with multi-head attention
**Optimization**: fp16 precision, optimized for embedded systems

## Assignment Information
- **Deadline**: 07/11/2025 at 15:30
- **Tasks**: Complete TODOs in MHSA.c and net.c
- See `docs/assignment.docx` for details

## Recent Changes
- 2025-11-06: Imported to Replit from GitHub
- 2025-11-06: Initialized pulp-trainlib submodule
- 2025-11-06: Added comprehensive documentation:
  - REPLIT_GUIDE.md - Usage guide for Replit environment
  - CODE_OVERVIEW.md - Detailed code walkthrough
  - check_environment.sh - Environment verification script
- 2025-11-06: Configured environment-check workflow
- 2025-11-06: Updated .gitignore for C/PULP project

## Technical Details

### Architecture
- **Layers**: 5 transformer blocks
- **Dimensions**: 64
- **Attention heads**: 8 (query), 4 (key/value) - Grouped Query Attention
- **Hidden dim**: 172 (feed-forward network)
- **Vocabulary**: 32,000 tokens
- **Max sequence**: 256 tokens
- **Precision**: fp16 (16-bit floating point)

### Key Features
- Multi-head self-attention with KV caching
- Rotary Position Embeddings (RoPE)
- SwiGLU activation in FFN
- RMS normalization
- Top-p (nucleus) sampling
- Optimized for 8-core PULP cluster
- Memory-mapped weights in L2 memory
- DMA transfers between L1/L2 memory

## User Preferences
None specified yet.

## Notes for Developers
- This is a read-only project on Replit (for code viewing only)
- To actually compile and run, use the APAI Docker environment
- The environment-check workflow will always "fail" on Replit (this is expected)
- LSP diagnostics showing missing headers are expected (PULP SDK not installed)
