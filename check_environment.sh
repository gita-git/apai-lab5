#!/bin/bash

# Environment Check Script for PULP SDK
# This script verifies if the PULP SDK is properly configured

echo "========================================="
echo "PULP SDK Environment Check"
echo "========================================="
echo ""

# Check if PULP_SDK_HOME is set
if [ -z "$PULP_SDK_HOME" ]; then
    echo "❌ PULP_SDK_HOME is not set"
    echo ""
    echo "This environment does NOT have the PULP SDK installed."
    echo ""
    echo "To run this project, you need:"
    echo "  1. APAI Docker container with PULP SDK, OR"
    echo "  2. Local machine with PULP SDK installed"
    echo ""
    echo "📝 See REPLIT_GUIDE.md for detailed instructions."
    echo ""
    echo "On Replit: This workspace is for CODE EDITING only."
    echo "You cannot compile or run this project here."
    echo ""
    exit 1
fi

# Check if RULES_DIR is set
if [ -z "$RULES_DIR" ]; then
    echo "❌ RULES_DIR is not set"
    echo ""
    echo "PULP SDK environment is incomplete."
    echo "Please source the PULP SDK setup script:"
    echo "  source setup-pulp-sdk.sh"
    echo ""
    exit 1
fi

# Check if pmsis_rules.mk exists
if [ ! -f "$RULES_DIR/pmsis_rules.mk" ]; then
    echo "❌ PMSIS rules not found at $RULES_DIR/pmsis_rules.mk"
    echo ""
    echo "PULP SDK installation appears incomplete."
    echo ""
    exit 1
fi

# Check for PULP SDK binaries
if ! command -v pulp-run &> /dev/null; then
    echo "❌ pulp-run command not found"
    echo ""
    echo "PULP SDK tools are not in PATH."
    echo "Please source: source setup-pulp-sdk.sh"
    echo ""
    exit 1
fi

# All checks passed
echo "✅ PULP_SDK_HOME: $PULP_SDK_HOME"
echo "✅ RULES_DIR: $RULES_DIR"
echo "✅ PMSIS rules: Found"
echo "✅ PULP tools: Available"
echo ""
echo "========================================="
echo "✅ Environment is properly configured!"
echo "========================================="
echo ""
echo "You can now run:"
echo "  source initialization.sh"
echo "  make clean all run"
echo ""
exit 0
