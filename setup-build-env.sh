#!/bin/bash
set -e  # IMPORTANT: fail fast if anything breaks

echo "Updating packages..."
apt-get update

echo "Installing system dependencies..."
apt-get install -y \
  python3 \
  python3-pip \
  python3-venv \
  curl \
  git \
  ca-certificates

echo "Creating Python virtual environment (fix PEP 668)..."
python3 -m venv .venv
source .venv/bin/activate

pip install --upgrade pip

echo "Installing Arduino CLI..."
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh
mv bin/arduino-cli /usr/local/bin/

echo "Setting PlatformIO path (if used)..."
export PATH=$PATH:/root/.platformio/penv/bin

echo "Done setup"