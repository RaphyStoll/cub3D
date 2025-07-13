#!/bin/bash

echo "=== Test amélioré des miroirs ==="

# Créer une map de test simple pour les miroirs
cat > test_mirror_simple.cub << 'EOF'
NO ./assets/wolftex/xpm/greystone.xpm
SO ./assets/wolftex/xpm/greystone.xpm
WE ./assets/wolftex/xpm/greystone.xpm
EA ./assets/wolftex/xpm/greystone.xpm

C ./assets/wolftex/xpm/wood.xpm
F ./assets/wolftex/xpm/wood.xpm

111111111
1M0000001
100N00001
1M0000001
111111111
EOF

echo "Map de test créée : test_mirror_simple.cub"

# Test avec la nouvelle map
echo "Test avec la map simple..."
if ./cub3D test_mirror_simple.cub > /dev/null 2>&1; then
    echo "✓ Test simple réussi"
else
    echo "✗ Test simple échoué"
fi

# Test avec la map originale
echo "Test avec la map originale..."
if ./cub3D maps/good/miror.cub > /dev/null 2>&1; then
    echo "✓ Test original réussi"
else
    echo "✗ Test original échoué"
fi

echo ""
echo "=== Améliorations apportées ==="
echo "• Texture argentée pour les miroirs"
echo "• Gestion correcte du hit_type 'M'"
echo "• Arrêt des réflexions après MAX_REFLECTIONS"
echo "• Calcul correct des positions pour les rayons réfléchis"

echo ""
echo "=== Instructions ==="
echo "1. Lancez: ./cub3D test_mirror_simple.cub"
echo "2. Regardez les murs marqués 'M' - ils devraient être argentés"
echo "3. Testez les réflexions en vous approchant des miroirs"

# Nettoyage
rm -f test_mirror_simple.cub
