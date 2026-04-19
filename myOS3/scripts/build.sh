#!/bin/bash
set -e

echo "=== Building SurajOS ==="
echo

# Colors
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

echo "1. Cleaning previous build..."
cd kernel
make clean 2>/dev/null || true

echo "2. Building kernel..."
if make; then
    echo -e "${GREEN}✓ Kernel built successfully${NC}"
else
    echo -e "${RED}✗ Kernel build failed${NC}"
    exit 1
fi

echo "3. Creating ISO..."
if make $(ISO); then
    echo -e "${GREEN}✓ ISO created: surajOS.iso${NC}"
    
    echo
    echo "=== Build Complete ==="
    echo "ISO: surajOS.iso"
    echo "Size: $(du -h ../surajOS.iso | cut -f1)"
    echo
    echo "To run:"
    echo "  qemu-system-i386 -cdrom surajOS.iso -m 512M"
    echo "Or: cd kernel && make run"
else
    echo -e "${RED}✗ ISO creation failed${NC}"
    exit 1
fi