#!/bin/bash
# Produces a formatted report from ls -l output
# Shows: regular files, directories, symbolic links with counts and total size
# Usage: bash sh09_ls_report.sh

dirs=0
links=0
files=0
total_size=0

echo "=== File Listing Report ==="
echo ""

while IFS= read -r line; do
    type="${line:0:1}"
    case "$type" in
        d)
            name=$(echo "$line" | awk '{print $NF}')
            echo "DIR  ${name}/"
            dirs=$((dirs + 1))
            ;;
        l)
            name=$(echo "$line" | awk '{print $9}')
            echo "LINK ${name}@"
            links=$((links + 1))
            ;;
        -)
            name=$(echo "$line" | awk '{print $NF}')
            size=$(echo "$line" | awk '{print $5}')
            echo "     $name"
            files=$((files + 1))
            total_size=$((total_size + size))
            ;;
    esac
done < <(ls -l | tail -n +2)

echo ""
echo "=== Summary ==="
echo "Directories    : $dirs"
echo "Symbolic links : $links"
echo "Regular files  : $files"
echo "Total size     : $total_size bytes"
