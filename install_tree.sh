#!/bin/bash

set -e

echo "📦 Téléchargement de tree depuis GitHub..."
mkdir -p ~/build && cd ~/build
git clone https://github.com/Old-Man-Programmer/tree.git tree-src
cd tree-src

echo "🔧 Compilation..."
make

echo "📁 Installation locale dans ~/.local/bin"
mkdir -p ~/.local/bin
cp tree ~/.local/bin/

if ! echo "$PATH" | grep -q "$HOME/.local/bin"; then
	echo 'export PATH="$HOME/.local/bin:$PATH"' >>~/.bashrc
	echo 'export PATH="$HOME/.local/bin:$PATH"' >>~/.zshrc
	echo "🧠 Ajout de ~/.local/bin au PATH (zsh & bash). Relance ton shell si besoin."
fi

echo "✅ Installation terminée !"
~/.local/bin/tree --version
