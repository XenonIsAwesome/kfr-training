#!/usr/bin/env bash
set -e

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VENV_DIR="${ROOT_DIR}/training/.venv"
cd "${ROOT_DIR}"


echo "=== Checking Python Virtual Environment ==="
if [ ! -d "${VENV_DIR}" ]; then
    echo "Creating new virtual environment..."
    python3 -m venv "${VENV_DIR}"
fi

echo "=== Activating Virtual Environment ==="
source "${VENV_DIR}/bin/activate"

echo "=== Installing Dependencies ==="
if [ -f "requirements.txt" ]; then
    pip install -r requirements.txt
else
    echo "Missing requirements.txt."
    exit 1
fi