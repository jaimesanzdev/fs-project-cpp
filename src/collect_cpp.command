#!/bin/bash

# Directorio donde está el script
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# Carpeta destino
DEST="$SCRIPT_DIR/FINAL_SCRIPTS"

# Crear carpeta si no existe
mkdir -p "$DEST"

echo "Buscando archivos .cs..."

find "$SCRIPT_DIR" -type f -name "*.h" | while read -r file; do
    
    # Evitar copiar archivos que ya estén en FINAL_SCRIPTS
    if [[ "$file" == "$DEST"* ]]; then
        continue
    fi

    filename=$(basename "$file")
    target="$DEST/$filename"

    # Si el archivo ya existe, añadir sufijo
    if [[ -e "$target" ]]; then
        base="${filename%.cs}"
        i=1
        while [[ -e "$DEST/${base}_$i.cs" ]]; do
            ((i++))
        done
        target="$DEST/${base}_$i.cs"
    fi

    cp "$file" "$target"
    echo "Copiado: $file -> $target"

done

echo "Proceso terminado."