# Using This Project on Replit

## ⚠️ Important Notice

This is a **PULP SDK embedded systems project** that requires specialized hardware simulation tools. It **cannot run directly on Replit**.

## What You Can Do on Replit

### ✅ Code Viewing and Editing
- Browse all source files
- Study the transformer implementation
- Make code modifications
- Learn about embedded ML architectures

### ✅ Understanding the Code
The project implements a tiny transformer for text generation:
- **Multi-Head Self-Attention** (`MHSA.c`) - Core attention mechanism
- **Feed-Forward Network** (`net.c`) - Neural network layers
- **Tokenization** (`Tokenizer.c`) - Text to tokens conversion
- **Sampling** (`Sampler.c`) - Token generation strategies

### ❌ What Won't Work on Replit
- Compiling the code (requires PULP SDK headers)
- Running the executable (requires PULP simulator/hardware)
- Using `make clean all run` (needs SDK build system)

## How to Actually Run This Project

### Option 1: APAI Docker Environment (Recommended)
This is the official environment for the course:

1. Open your APAI Docker container in VSCode
2. Clone the repository:
   ```bash
   git clone https://github.com/EEESlab/APAI25-LAB05-TinyTransformers
   cd APAI25-LAB05-TinyTransformers/
   ```
3. Setup the environment:
   ```bash
   source setup-pulp-sdk.sh
   source initialization.sh
   ```
4. Build and run:
   ```bash
   make clean all run
   ```

### Option 2: Local Machine with PULP SDK
If you have PULP SDK installed locally:

1. Ensure PULP SDK is properly installed and sourced
2. Clone this repository
3. Initialize submodules: `git submodule update --init --recursive`
4. Run the initialization script: `source initialization.sh`
5. Build and run: `make clean all run`

## Environment Check

To verify if you're in the correct environment, check for:
```bash
# Should return a path if PULP SDK is installed
echo $PULP_SDK_HOME

# Should show PULP SDK rules if available
ls $RULES_DIR/pmsis_rules.mk
```

If these fail, you're not in a PULP SDK environment (like Replit).

## Assignment Information

- **Assignment**: See `docs/assignment.docx`
- **Slides**: See `docs/slides.pdf`
- **Deadline**: 07/11/2025 at 15:30
- **Submission**: Upload to Virtuale as `LAB#_APAI_yourname.pdf`

## Need Help?

1. **Code Questions**: Use Replit to explore and understand the code
2. **Build Issues**: Must use APAI Docker environment
3. **Runtime Errors**: Debug in the PULP SDK environment

## Tips for Working on Replit

1. **Read the Code**: Understand the transformer architecture
2. **Modify Locally**: Make changes here, then test in Docker
3. **Version Control**: Use Replit's git integration to track changes
4. **Collaborate**: Share your Replit for code review

Remember: Replit is for **editing**, PULP SDK environment is for **running**!
